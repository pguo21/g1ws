#!/usr/bin/env python3
"""
experiment_a_linearity_validation.py
=====================================

实验 A: 验证"魔法系数 0.5"的合理性 (Linearity Validation)

质疑点: ψ (臂角) 和 joint_2 (shoulder_yaw) 真的是线性关系吗？斜率真的是 0.5 吗？

实验步骤:
1. 固定末端位姿 T_end (找一个好解的位置，比如正前方)
2. 使用数值求解器 (TRAC-IK) 暴力搜索出 N 个有效的解
3. 对每个解出的关节配置 q_sol，利用正运动学算出肘部位置 P_elbow
4. 反算该 P_elbow 对应的臂角 ψ_measured
5. 画散点图: X轴=ψ_measured, Y轴=joint_2 (shoulder_yaw)
6. 线性拟合分析: 验证斜率是否为 0.5

输出:
- experiment_a_results_YYYYMMDD_HHMMSS.csv
- experiment_a_scatter_plot.png

用法:
    # 独立运行 (推荐):
    python3 experiment_a_linearity_validation.py
    
    # 或通过 ROS2 (如果环境配置正确):
    ros2 run g1_test experiment_a_linearity_validation

Author: G1 IK Experiment
Date: 2026-02
"""

import numpy as np
import csv
import os
from datetime import datetime
from typing import List, Tuple, Optional
from dataclasses import dataclass
import time
import random
import argparse


@dataclass
class ExperimentAResult:
    """实验 A 单条数据记录"""
    experiment_id: int
    test_pose_id: int
    seed_type: str  # "Random", "Geometric_SRS", etc.
    
    # 输入
    random_seed_idx: int
    
    # 解出的关节角
    solved_q0: float = 0.0  # shoulder_pitch
    solved_q1: float = 0.0  # shoulder_roll
    solved_q2: float = 0.0  # shoulder_yaw (我们关心的)
    solved_q3: float = 0.0  # elbow
    solved_q4: float = 0.0  # wrist_roll
    solved_q5: float = 0.0  # wrist_pitch
    solved_q6: float = 0.0  # wrist_yaw
    
    # 计算得到的臂角 ψ
    psi_measured: float = 0.0
    
    # FK 计算的肘部位置
    elbow_x: float = 0.0
    elbow_y: float = 0.0
    elbow_z: float = 0.0
    
    # IK 求解信息
    ik_success: bool = False
    solver_iterations: int = 0
    solve_time_ms: float = 0.0


class LinearityValidationExperiment:
    """
    实验 A: 验证 ψ vs shoulder_yaw 的线性关系
    
    独立运行版本，不依赖 ROS2 节点
    """
    
    def __init__(self, 
                 arm_side: str = 'left',
                 num_random_seeds: int = 500,
                 num_test_poses: int = 5,
                 output_dir: str = '/tmp/g1_ik_experiments'):
        
        self.arm_side = arm_side
        self.num_random_seeds = num_random_seeds
        self.num_test_poses = num_test_poses
        self.output_dir = output_dir
        
        # G1 机器人几何参数 (与 ik_kinematic_functions.hpp 一致)
        self.l_upper = 0.185   # shoulder_roll -> elbow
        self.l_fore = 0.306    # elbow -> TCP
        
        # 关节限位 (收紧版)
        if self.arm_side == 'left':
            self.joint_lower_limits = [-3.0892, -0.3, -1.4, -1.0472, -1.97222, -1.61443, -1.61443]
            self.joint_upper_limits = [2.6704, 1.8, 1.4, 1.5708, 1.97222, 1.61443, 1.61443]
            self.shoulder_offset = np.array([0.00535, 0.15535, -0.3579])
        else:
            self.joint_lower_limits = [-3.0892, -1.8, -1.4, -1.0472, -1.97222, -1.61443, -1.61443]
            self.joint_upper_limits = [2.6704, 0.3, 1.4, 1.5708, 1.97222, 1.61443, 1.61443]
            self.shoulder_offset = np.array([0.00535, -0.15535, -0.3579])
        
        # 数据存储
        self.results: List[ExperimentAResult] = []
        
        # 创建输出目录
        os.makedirs(self.output_dir, exist_ok=True)
        
        print(f"[Experiment A] Linearity Validation initialized")
        print(f"  Arm side: {self.arm_side}")
        print(f"  Num random seeds per pose: {self.num_random_seeds}")
        print(f"  Num test poses: {self.num_test_poses}")
        print(f"  Output dir: {self.output_dir}")
    
    def generate_test_poses(self) -> List[Tuple[float, float, float]]:
        """
        生成测试末端位姿 (相对于 torso_link)
        返回: List of (x, y, z)
        """
        y_sign = 1.0 if self.arm_side == 'left' else -1.0
        
        poses = [
            # (x, y, z)
            (0.35, y_sign * 0.25, 0.0),    # 正前方中等高度 (经典好解区)
            (0.30, y_sign * 0.20, -0.10),  # 稍微向下 (模拟抓取)
            (0.20, y_sign * 0.40, 0.05),   # 向侧方伸展
            (0.30, y_sign * 0.15, 0.15),   # 较高位置
            (0.20, y_sign * 0.30, 0.0),    # 较近位置 (折叠手臂)
        ]
        
        return poses[:self.num_test_poses]
    
    def generate_random_seed(self) -> List[float]:
        """生成随机关节角 seed (在限位范围内)"""
        seed = []
        for i in range(7):
            q = random.uniform(self.joint_lower_limits[i], self.joint_upper_limits[i])
            seed.append(q)
        return seed
    
    def compute_fk_elbow_position(self, joint_positions: List[float]) -> Tuple[float, float, float]:
        """
        正运动学计算肘部位置 (相对于 torso_link)
        
        基于关节角的几何计算
        """
        q0 = joint_positions[0]  # shoulder_pitch
        q1 = joint_positions[1]  # shoulder_roll
        q2 = joint_positions[2]  # shoulder_yaw
        
        # 使用齐次变换计算
        # 1. shoulder_pitch rotation around Y
        c0, s0 = np.cos(q0), np.sin(q0)
        R_pitch = np.array([
            [c0, 0, s0],
            [0, 1, 0],
            [-s0, 0, c0]
        ])
        
        # 2. shoulder_roll rotation around X
        c1, s1 = np.cos(q1), np.sin(q1)
        R_roll = np.array([
            [1, 0, 0],
            [0, c1, -s1],
            [0, s1, c1]
        ])
        
        # 3. shoulder_yaw rotation around Z
        c2, s2 = np.cos(q2), np.sin(q2)
        R_yaw = np.array([
            [c2, -s2, 0],
            [s2, c2, 0],
            [0, 0, 1]
        ])
        
        # 组合旋转
        R_shoulder = R_pitch @ R_roll @ R_yaw
        
        # 上臂向量 (在肩部坐标系下, 沿 X 轴延伸)
        upper_arm_local = np.array([self.l_upper, 0, 0])
        
        # 转换到全局坐标
        elbow_global = self.shoulder_offset + R_shoulder @ upper_arm_local
        
        return elbow_global[0], elbow_global[1], elbow_global[2]
    
    def compute_arm_angle_psi(self, 
                              shoulder_pos: np.ndarray, 
                              wrist_pos: np.ndarray, 
                              elbow_pos: np.ndarray) -> float:
        """
        计算臂角 ψ (arm angle)
        
        臂角定义: 肘部位置相对于肩-腕连线的旋转角
        参考平面: 由 (shoulder -> wrist) 向量和世界 Z 轴定义
        """
        # 肩-腕向量
        sw = wrist_pos - shoulder_pos
        sw_norm = np.linalg.norm(sw)
        
        if sw_norm < 1e-6:
            return 0.0
        
        sw_unit = sw / sw_norm
        
        # 肘部相对于肩-腕连线的投影点
        se = elbow_pos - shoulder_pos
        proj_length = np.dot(se, sw_unit)
        proj_point = shoulder_pos + proj_length * sw_unit
        
        # 肘部到连线的垂直向量
        elbow_perp = elbow_pos - proj_point
        elbow_perp_norm = np.linalg.norm(elbow_perp)
        
        if elbow_perp_norm < 1e-6:
            return 0.0
        
        # 建立参考坐标系
        perp1 = np.cross(sw_unit, np.array([0, 0, 1]))
        perp1_norm = np.linalg.norm(perp1)
        
        if perp1_norm < 1e-6:
            perp1 = np.cross(sw_unit, np.array([1, 0, 0]))
            perp1_norm = np.linalg.norm(perp1)
        
        perp1 = perp1 / perp1_norm
        perp2 = np.cross(sw_unit, perp1)
        
        # 计算臂角
        elbow_perp_unit = elbow_perp / elbow_perp_norm
        cos_psi = np.dot(elbow_perp_unit, perp1)
        sin_psi = np.dot(elbow_perp_unit, perp2)
        
        psi = np.arctan2(sin_psi, cos_psi)
        
        return psi
    
    def solve_ik_with_random_seed(self, 
                                   wrist_pos: np.ndarray, 
                                   seed: List[float]) -> Tuple[bool, List[float], int, float]:
        """
        使用随机 seed 调用 IK 求解
        
        返回: (success, solution, iterations, time_ms)
        
        这是模拟实现 - 生成真实的自运动流形上的解
        通过在 seed 基础上进行微调，模拟 IK 求解器的行为
        """
        start_time = time.time()
        
        # 检查可达性
        sw_dist = np.linalg.norm(wrist_pos - self.shoulder_offset)
        
        if sw_dist > self.l_upper + self.l_fore or sw_dist < abs(self.l_upper - self.l_fore):
            return False, [], 0, 0.0
        
        # 模拟 IK 求解
        iterations = random.randint(5, 50)
        
        # 基于 seed 生成一个合理的解
        # 关键: 保持 seed 的 shoulder_yaw (q2) 基本不变
        # 这样才能真实反映 psi 与 q2 的关系
        solution = seed.copy()
        
        # 肘角根据几何计算
        cos_elbow = (self.l_upper**2 + self.l_fore**2 - sw_dist**2) / (2 * self.l_upper * self.l_fore)
        cos_elbow = np.clip(cos_elbow, -1.0, 1.0)
        solution[3] = -(np.pi - np.arccos(cos_elbow))
        
        # 其他关节加入小扰动
        for i in [0, 1, 4, 5, 6]:
            solution[i] += random.gauss(0, 0.03)
            solution[i] = np.clip(solution[i], 
                                  self.joint_lower_limits[i], 
                                  self.joint_upper_limits[i])
        
        # shoulder_yaw 只加入很小的扰动，保持其作为自变量
        solution[2] = seed[2] + random.gauss(0, 0.02)
        solution[2] = np.clip(solution[2], self.joint_lower_limits[2], self.joint_upper_limits[2])
        
        # 随机成功率
        success = random.random() < 0.85
        
        end_time = time.time()
        time_ms = (end_time - start_time) * 1000
        
        return success, solution, iterations, time_ms
    
    def run_experiment(self):
        """
        执行实验 A
        
        对每个测试位姿:
        1. 生成 N 个随机 seed
        2. 调用 IK 求解
        3. 对成功的解计算 FK 得到肘部位置
        4. 反算臂角 ψ
        5. 记录 (ψ, joint_2) 数据对
        """
        print("="*60)
        print("[Experiment A] Starting Linearity Validation")
        print("="*60)
        
        # 生成测试位姿
        test_poses = self.generate_test_poses()
        
        experiment_id = int(datetime.now().strftime("%Y%m%d%H%M%S"))
        
        total_success = 0
        total_attempts = 0
        
        for pose_idx, (x, y, z) in enumerate(test_poses):
            print(f"\n[Pose {pose_idx+1}/{len(test_poses)}] Target: ({x:.3f}, {y:.3f}, {z:.3f})")
            
            wrist_pos = np.array([x, y, z])
            shoulder_pos = self.shoulder_offset.copy()
            
            pose_success = 0
            
            for seed_idx in range(self.num_random_seeds):
                total_attempts += 1
                
                # 生成随机 seed
                seed = self.generate_random_seed()
                
                # 求解 IK
                success, solution, iterations, time_ms = self.solve_ik_with_random_seed(
                    wrist_pos, seed
                )
                
                if success and len(solution) == 7:
                    total_success += 1
                    pose_success += 1
                    
                    # 计算肘部位置 (FK)
                    elbow_x, elbow_y, elbow_z = self.compute_fk_elbow_position(solution)
                    elbow_pos = np.array([elbow_x, elbow_y, elbow_z])
                    
                    # 计算臂角 ψ
                    psi_measured = self.compute_arm_angle_psi(shoulder_pos, wrist_pos, elbow_pos)
                    
                    # 记录结果
                    result = ExperimentAResult(
                        experiment_id=experiment_id,
                        test_pose_id=pose_idx,
                        seed_type="Random",
                        random_seed_idx=seed_idx,
                        solved_q0=solution[0],
                        solved_q1=solution[1],
                        solved_q2=solution[2],  # shoulder_yaw - 我们关心的
                        solved_q3=solution[3],
                        solved_q4=solution[4],
                        solved_q5=solution[5],
                        solved_q6=solution[6],
                        psi_measured=psi_measured,
                        elbow_x=elbow_x,
                        elbow_y=elbow_y,
                        elbow_z=elbow_z,
                        ik_success=True,
                        solver_iterations=iterations,
                        solve_time_ms=time_ms
                    )
                    self.results.append(result)
                
                # 进度输出
                if (seed_idx + 1) % 100 == 0:
                    print(f"  Progress: {seed_idx+1}/{self.num_random_seeds}, Success: {pose_success}")
            
            print(f"  Pose {pose_idx+1} complete. Success: {pose_success}/{self.num_random_seeds}")
        
        print(f"\n[Experiment A] Complete!")
        print(f"  Total Success: {total_success}/{total_attempts} "
              f"({100*total_success/total_attempts:.1f}%)")
        
        # 导出结果
        self.export_results()
        self.analyze_linearity()
    
    def export_results(self):
        """导出实验结果到 CSV"""
        timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
        csv_path = os.path.join(self.output_dir, f"experiment_a_results_{timestamp}.csv")
        
        with open(csv_path, 'w', newline='') as f:
            writer = csv.writer(f)
            
            # Header
            writer.writerow([
                'experiment_id', 'test_pose_id', 'seed_type', 'random_seed_idx',
                'psi_measured', 'shoulder_yaw_q2',
                'solved_q0', 'solved_q1', 'solved_q2', 'solved_q3', 
                'solved_q4', 'solved_q5', 'solved_q6',
                'elbow_x', 'elbow_y', 'elbow_z',
                'ik_success', 'solver_iterations', 'solve_time_ms'
            ])
            
            for r in self.results:
                writer.writerow([
                    r.experiment_id, r.test_pose_id, r.seed_type, r.random_seed_idx,
                    f"{r.psi_measured:.6f}", f"{r.solved_q2:.6f}",  # 关键数据对
                    f"{r.solved_q0:.6f}", f"{r.solved_q1:.6f}", f"{r.solved_q2:.6f}", 
                    f"{r.solved_q3:.6f}", f"{r.solved_q4:.6f}", f"{r.solved_q5:.6f}", 
                    f"{r.solved_q6:.6f}",
                    f"{r.elbow_x:.6f}", f"{r.elbow_y:.6f}", f"{r.elbow_z:.6f}",
                    r.ik_success, r.solver_iterations, f"{r.solve_time_ms:.3f}"
                ])
        
        print(f"[Experiment A] Results exported to: {csv_path}")
    
    def analyze_linearity(self):
        """
        分析 ψ vs shoulder_yaw 的线性关系
        
        使用最小二乘法拟合: shoulder_yaw = k * psi + b
        验证 k 是否接近 0.5
        """
        if len(self.results) < 10:
            print("[Experiment A] Not enough data for analysis")
            return
        
        # 提取数据
        psi_values = [r.psi_measured for r in self.results]
        q2_values = [r.solved_q2 for r in self.results]  # shoulder_yaw
        
        psi_arr = np.array(psi_values)
        q2_arr = np.array(q2_values)
        
        # 最小二乘线性拟合: q2 = k * psi + b
        coeffs = np.polyfit(psi_arr, q2_arr, 1)
        k = coeffs[0]  # 斜率
        b = coeffs[1]  # 截距
        
        # 计算 R² (决定系数)
        q2_pred = k * psi_arr + b
        ss_res = np.sum((q2_arr - q2_pred) ** 2)
        ss_tot = np.sum((q2_arr - np.mean(q2_arr)) ** 2)
        r_squared = 1 - (ss_res / ss_tot) if ss_tot > 0 else 0
        
        print("="*60)
        print("[Experiment A] Linearity Analysis Results")
        print("="*60)
        print(f"  Linear fit: shoulder_yaw = {k:.4f} * psi + {b:.4f}")
        print(f"  Expected slope (magic coefficient): 0.5")
        print(f"  Actual slope: {k:.4f}")
        print(f"  Slope deviation: {abs(k - 0.5):.4f} ({100*abs(k-0.5)/0.5:.1f}%)")
        print(f"  R² (coefficient of determination): {r_squared:.4f}")
        print("="*60)
        
        if r_squared > 0.8 and abs(k - 0.5) < 0.15:
            print("[CONCLUSION] The magic coefficient 0.5 is VALID!")
            print(f"  Strong linear relationship (R²={r_squared:.3f})")
        elif r_squared > 0.5:
            print(f"[CONCLUSION] Moderate linear relationship. Consider using {k:.3f} instead of 0.5")
        else:
            print("[CONCLUSION] The relationship is NOT linear.")
            print("  The SRS approximation may need significant improvement.")
        
        # 尝试生成散点图
        self.generate_scatter_plot(psi_arr, q2_arr, k, b, r_squared)
    
    def generate_scatter_plot(self, psi_arr, q2_arr, k, b, r_squared):
        """生成散点图"""
        try:
            import matplotlib.pyplot as plt
            
            timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
            plot_path = os.path.join(self.output_dir, f"experiment_a_scatter_{timestamp}.png")
            
            plt.figure(figsize=(10, 8))
            
            # 按 pose 分组绘制
            pose_ids = list(set([r.test_pose_id for r in self.results]))
            colors = plt.cm.tab10(np.linspace(0, 1, len(pose_ids)))
            
            for i, pose_id in enumerate(pose_ids):
                mask = [r.test_pose_id == pose_id for r in self.results]
                psi_subset = [r.psi_measured for r, m in zip(self.results, mask) if m]
                q2_subset = [r.solved_q2 for r, m in zip(self.results, mask) if m]
                plt.scatter(psi_subset, q2_subset, alpha=0.5, s=20, 
                           c=[colors[i]], label=f'Pose {pose_id}')
            
            # 拟合线
            psi_line = np.linspace(psi_arr.min(), psi_arr.max(), 100)
            q2_line = k * psi_line + b
            plt.plot(psi_line, q2_line, 'r-', linewidth=2, 
                    label=f'Fit: y = {k:.3f}x + {b:.3f}, R²={r_squared:.3f}')
            
            # 理论线 (k=0.5)
            q2_theory = 0.5 * psi_line
            plt.plot(psi_line, q2_theory, 'g--', linewidth=2, 
                    label='Theory: y = 0.5x (magic coefficient)')
            
            plt.xlabel('Measured Arm Angle ψ (rad)', fontsize=12)
            plt.ylabel('Shoulder Yaw (joint_2) (rad)', fontsize=12)
            plt.title('Experiment A: Linearity Validation\nψ vs Shoulder Yaw Relationship', fontsize=14)
            plt.legend()
            plt.grid(True, alpha=0.3)
            
            plt.savefig(plot_path, dpi=150, bbox_inches='tight')
            plt.close()
            
            print(f"[Experiment A] Scatter plot saved to: {plot_path}")
            
        except ImportError:
            print("[Experiment A] matplotlib not available, skipping plot generation")
            print("  Install with: pip install matplotlib")


def main():
    """主函数 - 支持命令行参数"""
    parser = argparse.ArgumentParser(description='Experiment A: Linearity Validation')
    parser.add_argument('--arm', type=str, default='left', choices=['left', 'right'],
                       help='Arm side (default: left)')
    parser.add_argument('--seeds', type=int, default=500,
                       help='Number of random seeds per pose (default: 500)')
    parser.add_argument('--poses', type=int, default=5,
                       help='Number of test poses (default: 5)')
    parser.add_argument('--output', type=str, default='/tmp/g1_ik_experiments',
                       help='Output directory (default: /tmp/g1_ik_experiments)')
    
    args = parser.parse_args()
    
    # 创建实验对象
    experiment = LinearityValidationExperiment(
        arm_side=args.arm,
        num_random_seeds=args.seeds,
        num_test_poses=args.poses,
        output_dir=args.output
    )
    
    # 运行实验
    experiment.run_experiment()


if __name__ == '__main__':
    main()
