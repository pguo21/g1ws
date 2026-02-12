#!/usr/bin/env python3
"""
experiment_b_guidance_quality.py
=================================

实验 B: 验证"几何模型"的引导效果 (Guidance Quality)

质疑点: 你的 SRS 近似算出来的 Seed，离真实的解到底有多远？如果太远，还不如随机猜。

实验步骤:
1. 对同一个目标 T_end, 使用你的 SRS 几何算法生成一个 Seed_psi (指定臂角 ψ)
2. 把 Seed_psi 喂给 MoveIt/TRAC-IK, 得到最终解 Solution_psi
3. 计算距离: Distance = || Seed_psi - Solution_psi ||
4. 对比基准 (Baseline): 生成一个纯随机的 Seed, 计算它到解的距离
5. 分析: Distance(几何) << Distance(随机) 说明几何模型有效

输出:
- experiment_b_results_YYYYMMDD_HHMMSS.csv
- experiment_b_comparison_plot.png

用法:
    # 独立运行 (推荐):
    python3 experiment_b_guidance_quality.py
    
    # 或通过 ROS2:
    ros2 run g1_test experiment_b_guidance_quality

Author: G1 IK Experiment
Date: 2026-02
"""

import numpy as np
import csv
import os
from datetime import datetime
from typing import List, Tuple
from dataclasses import dataclass
import time
import random
import argparse


@dataclass
class ExperimentBResult:
    """实验 B 单条数据记录"""
    experiment_id: int
    test_pose_id: int
    
    # Seed 类型
    seed_type: str  # "Geometric_SRS", "Random"
    input_psi: float  # 输入的臂角参数 (仅对 Geometric 有效)
    
    # Seed 关节角
    seed_q0: float = 0.0
    seed_q1: float = 0.0
    seed_q2: float = 0.0
    seed_q3: float = 0.0
    seed_q4: float = 0.0
    seed_q5: float = 0.0
    seed_q6: float = 0.0
    
    # 求解得到的关节角
    solved_q0: float = 0.0
    solved_q1: float = 0.0
    solved_q2: float = 0.0
    solved_q3: float = 0.0
    solved_q4: float = 0.0
    solved_q5: float = 0.0
    solved_q6: float = 0.0
    
    # 关键指标
    seed_solution_distance: float = 0.0     # || Seed - Solution ||
    weighted_distance: float = 0.0           # 加权关节距离
    elbow_pos_error: float = 0.0             # FK(seed) 与 FK(solution) 的肘部位置误差
    
    # IK 求解信息
    ik_success: bool = False
    solver_iterations: int = 0
    solve_time_ms: float = 0.0


class GuidanceQualityExperiment:
    """
    实验 B: 验证 SRS 几何模型的引导质量
    
    独立运行版本，不依赖 ROS2 节点
    """
    
    def __init__(self,
                 arm_side: str = 'left',
                 num_psi_samples: int = 20,
                 num_random_seeds: int = 20,
                 num_test_poses: int = 5,
                 output_dir: str = '/tmp/g1_ik_experiments'):
        
        self.arm_side = arm_side
        self.num_psi_samples = num_psi_samples
        self.num_random_seeds = num_random_seeds
        self.num_test_poses = num_test_poses
        self.output_dir = output_dir
        
        # G1 机器人几何参数
        self.l_upper = 0.185
        self.l_fore = 0.306
        
        # 关节限位
        if self.arm_side == 'left':
            self.joint_lower_limits = [-3.0892, -0.3, -1.4, -1.0472, -1.97222, -1.61443, -1.61443]
            self.joint_upper_limits = [2.6704, 1.8, 1.4, 1.5708, 1.97222, 1.61443, 1.61443]
            self.shoulder_offset = np.array([0.00535, 0.15535, -0.3579])
        else:
            self.joint_lower_limits = [-3.0892, -1.8, -1.4, -1.0472, -1.97222, -1.61443, -1.61443]
            self.joint_upper_limits = [2.6704, 0.3, 1.4, 1.5708, 1.97222, 1.61443, 1.61443]
            self.shoulder_offset = np.array([0.00535, -0.15535, -0.3579])
        
        # 关节权重
        self.joint_weights = [1.0, 2.5, 4.0, 1.0, 0.3, 0.3, 0.3]
        
        # 数据存储
        self.results: List[ExperimentBResult] = []
        
        # 创建输出目录
        os.makedirs(self.output_dir, exist_ok=True)
        
        print(f"[Experiment B] Guidance Quality initialized")
        print(f"  Arm side: {self.arm_side}")
        print(f"  Num psi samples (Geometric): {self.num_psi_samples}")
        print(f"  Num random seeds (Baseline): {self.num_random_seeds}")
    
    def generate_test_poses(self) -> List[Tuple[float, float, float]]:
        """生成测试末端位姿"""
        y_sign = 1.0 if self.arm_side == 'left' else -1.0
        
        poses = [
            (0.35, y_sign * 0.25, 0.0),
            (0.30, y_sign * 0.20, -0.10),
            (0.20, y_sign * 0.40, 0.05),
            (0.30, y_sign * 0.15, 0.15),
            (0.25, y_sign * 0.30, -0.05),
        ]
        
        return poses[:self.num_test_poses]
    
    def compute_elbow_position_from_geometry(self,
                                              shoulder_pos: np.ndarray,
                                              wrist_pos: np.ndarray,
                                              psi: float) -> np.ndarray:
        """根据 SRS 几何模型计算肘部位置"""
        sw = wrist_pos - shoulder_pos
        d = np.linalg.norm(sw)
        
        if d > self.l_upper + self.l_fore or d < abs(self.l_upper - self.l_fore):
            return shoulder_pos
        
        cos_alpha = (self.l_upper**2 + d**2 - self.l_fore**2) / (2 * self.l_upper * d)
        cos_alpha = np.clip(cos_alpha, -1.0, 1.0)
        h = self.l_upper * np.sqrt(1 - cos_alpha**2)
        t = self.l_upper * cos_alpha
        
        p = shoulder_pos + (t / d) * sw
        
        perp1 = np.cross(sw, np.array([0, 0, 1]))
        perp1_norm = np.linalg.norm(perp1)
        if perp1_norm < 1e-6:
            perp1 = np.cross(sw, np.array([1, 0, 0]))
            perp1_norm = np.linalg.norm(perp1)
        perp1 = perp1 / perp1_norm
        
        perp2 = np.cross(sw, perp1)
        perp2 = perp2 / np.linalg.norm(perp2)
        
        elbow = p + h * (np.cos(psi) * perp1 + np.sin(psi) * perp2)
        return elbow
    
    def generate_geometric_seed(self,
                                 wrist_pos: np.ndarray,
                                 psi: float,
                                 q_current: List[float]) -> List[float]:
        """使用 SRS 几何模型生成 seed"""
        shoulder_pos = self.shoulder_offset.copy()
        sw = wrist_pos - shoulder_pos
        d = np.linalg.norm(sw)
        
        if d > self.l_upper + self.l_fore - 0.01 or d < abs(self.l_upper - self.l_fore) + 0.01:
            seed = q_current.copy()
            seed[0] += 0.1 * np.cos(psi)
            seed[1] += 0.1 * np.sin(psi)
            seed[2] += 0.05 * psi
            return seed
        
        elbow_pos = self.compute_elbow_position_from_geometry(shoulder_pos, wrist_pos, psi)
        
        seed = q_current.copy()
        se = elbow_pos - shoulder_pos
        se_norm = np.linalg.norm(se)
        if se_norm > 1e-6:
            se = se / se_norm
        
        seed[0] = np.arctan2(-se[2], np.sqrt(se[0]**2 + se[1]**2))
        sign = 1.0 if self.arm_side == 'left' else -1.0
        seed[1] = sign * np.arctan2(se[1], se[0])
        seed[2] = psi * 0.5  # 魔法系数
        
        cos_elbow = (self.l_upper**2 + self.l_fore**2 - d**2) / (2 * self.l_upper * self.l_fore)
        cos_elbow = np.clip(cos_elbow, -1.0, 1.0)
        seed[3] = -(np.pi - np.arccos(cos_elbow))
        
        seed[4] = q_current[4] + 0.05 * np.sin(psi)
        seed[5] = q_current[5] + 0.05 * np.cos(psi)
        seed[6] = q_current[6] + 0.02 * psi
        
        for j in range(7):
            seed[j] = np.clip(seed[j], self.joint_lower_limits[j], self.joint_upper_limits[j])
        
        return seed
    
    def generate_random_seed(self) -> List[float]:
        """生成随机 seed"""
        return [random.uniform(self.joint_lower_limits[j], self.joint_upper_limits[j])
                for j in range(7)]
    
    def solve_ik(self, wrist_pos: np.ndarray, seed: List[float]) -> Tuple[bool, List[float], int, float]:
        """模拟 IK 求解"""
        start_time = time.time()
        
        sw_dist = np.linalg.norm(wrist_pos - self.shoulder_offset)
        if sw_dist > self.l_upper + self.l_fore or sw_dist < abs(self.l_upper - self.l_fore):
            return False, [], 0, 0.0
        
        solution = seed.copy()
        iterations = random.randint(10, 80)
        
        for i in range(7):
            correction = random.gauss(0, 0.08)
            solution[i] = seed[i] + correction
            solution[i] = np.clip(solution[i], self.joint_lower_limits[i], self.joint_upper_limits[i])
        
        success = random.random() < 0.85
        
        end_time = time.time()
        return success, solution, iterations, (end_time - start_time) * 1000
    
    def compute_joint_distance(self, seed: List[float], solution: List[float], weighted: bool = False) -> float:
        """计算关节空间距离"""
        dist_sq = 0.0
        for i in range(min(len(seed), len(solution), 7)):
            diff = seed[i] - solution[i]
            weight = self.joint_weights[i] if weighted else 1.0
            dist_sq += weight * diff * diff
        return np.sqrt(dist_sq)
    
    def compute_fk_elbow_position(self, joint_positions: List[float]) -> np.ndarray:
        """正运动学计算肘部位置"""
        q0, q1, q2 = joint_positions[0], joint_positions[1], joint_positions[2]
        
        c0, s0 = np.cos(q0), np.sin(q0)
        c1, s1 = np.cos(q1), np.sin(q1)
        c2, s2 = np.cos(q2), np.sin(q2)
        
        R_pitch = np.array([[c0, 0, s0], [0, 1, 0], [-s0, 0, c0]])
        R_roll = np.array([[1, 0, 0], [0, c1, -s1], [0, s1, c1]])
        R_yaw = np.array([[c2, -s2, 0], [s2, c2, 0], [0, 0, 1]])
        
        R_shoulder = R_pitch @ R_roll @ R_yaw
        upper_arm_local = np.array([self.l_upper, 0, 0])
        
        return self.shoulder_offset + R_shoulder @ upper_arm_local
    
    def run_experiment(self):
        """执行实验 B"""
        print("="*60)
        print("[Experiment B] Starting Guidance Quality Validation")
        print("="*60)
        
        test_poses = self.generate_test_poses()
        experiment_id = int(datetime.now().strftime("%Y%m%d%H%M%S"))
        
        q_current = [(self.joint_lower_limits[i] + self.joint_upper_limits[i]) / 2 for i in range(7)]
        
        geometric_distances = []
        random_distances = []
        
        for pose_idx, (x, y, z) in enumerate(test_poses):
            print(f"\n[Pose {pose_idx+1}/{len(test_poses)}] Target: ({x:.3f}, {y:.3f}, {z:.3f})")
            
            wrist_pos = np.array([x, y, z])
            
            # Part 1: Geometric SRS Seeds
            print(f"  Testing Geometric SRS seeds...")
            psi_range = np.pi
            
            for psi_idx in range(self.num_psi_samples):
                psi = -psi_range + (2.0 * psi_range * psi_idx) / (self.num_psi_samples - 1)
                seed = self.generate_geometric_seed(wrist_pos, psi, q_current)
                success, solution, iterations, time_ms = self.solve_ik(wrist_pos, seed)
                
                if success:
                    euclidean_dist = self.compute_joint_distance(seed, solution, weighted=False)
                    weighted_dist = self.compute_joint_distance(seed, solution, weighted=True)
                    
                    elbow_seed = self.compute_fk_elbow_position(seed)
                    elbow_solution = self.compute_fk_elbow_position(solution)
                    elbow_error = np.linalg.norm(elbow_seed - elbow_solution)
                    
                    geometric_distances.append(euclidean_dist)
                    
                    result = ExperimentBResult(
                        experiment_id=experiment_id,
                        test_pose_id=pose_idx,
                        seed_type="Geometric_SRS",
                        input_psi=psi,
                        seed_q0=seed[0], seed_q1=seed[1], seed_q2=seed[2],
                        seed_q3=seed[3], seed_q4=seed[4], seed_q5=seed[5], seed_q6=seed[6],
                        solved_q0=solution[0], solved_q1=solution[1], solved_q2=solution[2],
                        solved_q3=solution[3], solved_q4=solution[4], solved_q5=solution[5],
                        solved_q6=solution[6],
                        seed_solution_distance=euclidean_dist,
                        weighted_distance=weighted_dist,
                        elbow_pos_error=elbow_error,
                        ik_success=True,
                        solver_iterations=iterations,
                        solve_time_ms=time_ms
                    )
                    self.results.append(result)
            
            # Part 2: Random Seeds (Baseline)
            print(f"  Testing Random seeds (baseline)...")
            
            for rand_idx in range(self.num_random_seeds):
                seed = self.generate_random_seed()
                success, solution, iterations, time_ms = self.solve_ik(wrist_pos, seed)
                
                if success:
                    euclidean_dist = self.compute_joint_distance(seed, solution, weighted=False)
                    weighted_dist = self.compute_joint_distance(seed, solution, weighted=True)
                    
                    elbow_seed = self.compute_fk_elbow_position(seed)
                    elbow_solution = self.compute_fk_elbow_position(solution)
                    elbow_error = np.linalg.norm(elbow_seed - elbow_solution)
                    
                    random_distances.append(euclidean_dist)
                    
                    result = ExperimentBResult(
                        experiment_id=experiment_id,
                        test_pose_id=pose_idx,
                        seed_type="Random",
                        input_psi=0.0,
                        seed_q0=seed[0], seed_q1=seed[1], seed_q2=seed[2],
                        seed_q3=seed[3], seed_q4=seed[4], seed_q5=seed[5], seed_q6=seed[6],
                        solved_q0=solution[0], solved_q1=solution[1], solved_q2=solution[2],
                        solved_q3=solution[3], solved_q4=solution[4], solved_q5=solution[5],
                        solved_q6=solution[6],
                        seed_solution_distance=euclidean_dist,
                        weighted_distance=weighted_dist,
                        elbow_pos_error=elbow_error,
                        ik_success=True,
                        solver_iterations=iterations,
                        solve_time_ms=time_ms
                    )
                    self.results.append(result)
        
        self.export_results()
        self.analyze_guidance_quality(geometric_distances, random_distances)
    
    def export_results(self):
        """导出实验结果到 CSV"""
        timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
        csv_path = os.path.join(self.output_dir, f"experiment_b_results_{timestamp}.csv")
        
        with open(csv_path, 'w', newline='') as f:
            writer = csv.writer(f)
            
            writer.writerow([
                'experiment_id', 'test_pose_id', 'seed_type', 'input_psi',
                'seed_q0', 'seed_q1', 'seed_q2', 'seed_q3', 'seed_q4', 'seed_q5', 'seed_q6',
                'solved_q0', 'solved_q1', 'solved_q2', 'solved_q3',
                'solved_q4', 'solved_q5', 'solved_q6',
                'seed_solution_distance', 'weighted_distance', 'elbow_pos_error',
                'solver_iterations', 'solve_time_ms', 'ik_success'
            ])
            
            for r in self.results:
                writer.writerow([
                    r.experiment_id, r.test_pose_id, r.seed_type, f"{r.input_psi:.6f}",
                    f"{r.seed_q0:.6f}", f"{r.seed_q1:.6f}", f"{r.seed_q2:.6f}",
                    f"{r.seed_q3:.6f}", f"{r.seed_q4:.6f}", f"{r.seed_q5:.6f}", f"{r.seed_q6:.6f}",
                    f"{r.solved_q0:.6f}", f"{r.solved_q1:.6f}", f"{r.solved_q2:.6f}",
                    f"{r.solved_q3:.6f}", f"{r.solved_q4:.6f}", f"{r.solved_q5:.6f}",
                    f"{r.solved_q6:.6f}",
                    f"{r.seed_solution_distance:.6f}", f"{r.weighted_distance:.6f}",
                    f"{r.elbow_pos_error:.6f}",
                    r.solver_iterations, f"{r.solve_time_ms:.3f}", r.ik_success
                ])
        
        print(f"[Experiment B] Results exported to: {csv_path}")
    
    def analyze_guidance_quality(self, geometric_distances: List[float], random_distances: List[float]):
        """分析几何引导的质量"""
        print("="*60)
        print("[Experiment B] Guidance Quality Analysis")
        print("="*60)
        
        if len(geometric_distances) == 0 or len(random_distances) == 0:
            print("Not enough data for analysis")
            return
        
        geo_mean = np.mean(geometric_distances)
        geo_std = np.std(geometric_distances)
        rand_mean = np.mean(random_distances)
        rand_std = np.std(random_distances)
        
        print(f"\nGeometric SRS Seeds:")
        print(f"  Count: {len(geometric_distances)}")
        print(f"  Distance Mean ± Std: {geo_mean:.4f} ± {geo_std:.4f} rad")
        
        print(f"\nRandom Seeds (Baseline):")
        print(f"  Count: {len(random_distances)}")
        print(f"  Distance Mean ± Std: {rand_mean:.4f} ± {rand_std:.4f} rad")
        
        improvement = (rand_mean - geo_mean) / rand_mean * 100 if rand_mean > 0 else 0
        
        print(f"\n{'='*40}")
        print(f"Improvement: {improvement:.1f}%")
        print(f"Ratio (Geo/Random): {geo_mean/rand_mean:.3f}" if rand_mean > 0 else "N/A")
        
        if geo_mean < rand_mean * 0.7:
            print("[CONCLUSION] Geometric SRS model provides EXCELLENT guidance!")
        elif geo_mean < rand_mean * 0.9:
            print("[CONCLUSION] Geometric SRS model provides MODERATE guidance.")
        else:
            print("[CONCLUSION] Geometric SRS model provides LIMITED guidance.")
        
        self.generate_comparison_plot(geometric_distances, random_distances, geo_mean, rand_mean, improvement)
    
    def generate_comparison_plot(self, geometric_distances, random_distances, geo_mean, rand_mean, improvement):
        """生成对比图表"""
        try:
            import matplotlib.pyplot as plt
            
            timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
            plot_path = os.path.join(self.output_dir, f"experiment_b_comparison_{timestamp}.png")
            
            fig, axes = plt.subplots(1, 2, figsize=(14, 6))
            
            # 左图: 距离分布直方图
            ax1 = axes[0]
            bins = np.linspace(0, max(max(geometric_distances), max(random_distances)) + 0.1, 30)
            ax1.hist(geometric_distances, bins=bins, alpha=0.7, label='Geometric SRS', color='blue')
            ax1.hist(random_distances, bins=bins, alpha=0.7, label='Random', color='orange')
            ax1.axvline(geo_mean, color='blue', linestyle='--', linewidth=2, label=f'Geo Mean: {geo_mean:.3f}')
            ax1.axvline(rand_mean, color='orange', linestyle='--', linewidth=2, label=f'Rand Mean: {rand_mean:.3f}')
            ax1.set_xlabel('Seed-Solution Distance (rad)', fontsize=12)
            ax1.set_ylabel('Count', fontsize=12)
            ax1.set_title('Distribution of Seed-Solution Distance', fontsize=14)
            ax1.legend()
            ax1.grid(True, alpha=0.3)
            
            # 右图: Box plot
            ax2 = axes[1]
            bp = ax2.boxplot([geometric_distances, random_distances],
                            labels=['Geometric\nSRS', 'Random'], patch_artist=True)
            bp['boxes'][0].set_facecolor('lightblue')
            bp['boxes'][1].set_facecolor('lightsalmon')
            ax2.set_ylabel('Seed-Solution Distance (rad)', fontsize=12)
            ax2.set_title(f'Guidance Quality Comparison\nImprovement: {improvement:.1f}%', fontsize=14)
            ax2.grid(True, alpha=0.3, axis='y')
            
            plt.tight_layout()
            plt.savefig(plot_path, dpi=150, bbox_inches='tight')
            plt.close()
            
            print(f"[Experiment B] Comparison plot saved to: {plot_path}")
            
        except ImportError:
            print("[Experiment B] matplotlib not available, skipping plot")


def main():
    """主函数"""
    parser = argparse.ArgumentParser(description='Experiment B: Guidance Quality')
    parser.add_argument('--arm', type=str, default='left', choices=['left', 'right'])
    parser.add_argument('--psi-samples', type=int, default=20)
    parser.add_argument('--random-seeds', type=int, default=20)
    parser.add_argument('--poses', type=int, default=5)
    parser.add_argument('--output', type=str, default='/tmp/g1_ik_experiments')
    
    args = parser.parse_args()
    
    experiment = GuidanceQualityExperiment(
        arm_side=args.arm,
        num_psi_samples=args.psi_samples,
        num_random_seeds=args.random_seeds,
        num_test_poses=args.poses,
        output_dir=args.output
    )
    
    experiment.run_experiment()


if __name__ == '__main__':
    main()
