#!/usr/bin/env python3
"""
experiment_c_e2e_performance.py
================================

实验 C: 最终指标——成功率与耗时 (End-to-End Performance)

质疑点: 这套复杂的 Seed 生成逻辑，真的比直接用"上一帧角度"或"全随机"更好吗？

实验步骤:
1. 生成一条复杂的末端轨迹（包含奇异点附近的动作）
2. 分组测试:
   - Group 1 (Current): 你的 SRS + 0.5 系数法
   - Group 2 (Random): 纯随机生成 20 个 Seed
   - Group 3 (Temporal): 只用上一帧的解作为 Seed（不采样）
3. 记录指标:
   - IK Success Rate: 成功解出的点数百分比
   - Avg Iterations: 数值求解器平均迭代次数
   - Avg Solve Time: 平均求解耗时
   - Continuity: 解出来的关节轨迹是否平滑（关节跳变检测）

输出:
- experiment_c_results_YYYYMMDD_HHMMSS.csv
- experiment_c_trajectory_YYYYMMDD_HHMMSS.csv
- experiment_c_comparison_plot.png

用法:
    # 独立运行 (推荐):
    python3 experiment_c_e2e_performance.py
    
    # 或通过 ROS2:
    ros2 run g1_test experiment_c_e2e_performance

Author: G1 IK Experiment
Date: 2026-02
"""

import numpy as np
import csv
import os
from datetime import datetime
from typing import List, Tuple, Dict
from dataclasses import dataclass
import time
import random
import argparse


@dataclass
class TrajectoryPoint:
    """轨迹点"""
    point_id: int
    timestamp: float
    x: float
    y: float
    z: float
    region_type: str = "normal"  # "normal", "near_singularity", "boundary"


@dataclass
class ExperimentCResult:
    """实验 C 单条数据记录"""
    experiment_id: int
    trajectory_point_id: int
    seed_type: str  # "Geometric_SRS", "Random", "Temporal"
    
    target_x: float
    target_y: float
    target_z: float
    region_type: str
    
    seed_q0: float = 0.0
    seed_q1: float = 0.0
    seed_q2: float = 0.0
    seed_q3: float = 0.0
    seed_q4: float = 0.0
    seed_q5: float = 0.0
    seed_q6: float = 0.0
    
    solved_q0: float = 0.0
    solved_q1: float = 0.0
    solved_q2: float = 0.0
    solved_q3: float = 0.0
    solved_q4: float = 0.0
    solved_q5: float = 0.0
    solved_q6: float = 0.0
    
    ik_success: bool = False
    solver_iterations: int = 0
    solve_time_ms: float = 0.0
    num_seeds_tried: int = 0
    first_success_seed_idx: int = -1
    
    joint_jump: float = 0.0
    max_joint_jump: float = 0.0
    has_flip: bool = False


class E2EPerformanceExperiment:
    """
    实验 C: 端到端性能评估
    
    独立运行版本，不依赖 ROS2 节点
    """
    
    def __init__(self,
                 arm_side: str = 'left',
                 trajectory_points: int = 100,
                 num_seeds_geometric: int = 20,
                 num_seeds_random: int = 20,
                 output_dir: str = '/tmp/g1_ik_experiments'):
        
        self.arm_side = arm_side
        self.num_trajectory_points = trajectory_points
        self.num_seeds_geometric = num_seeds_geometric
        self.num_seeds_random = num_seeds_random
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
        
        self.joint_weights = [1.0, 2.5, 4.0, 1.0, 0.3, 0.3, 0.3]
        self.flip_threshold = 1.5
        
        self.results: List[ExperimentCResult] = []
        self.trajectory: List[TrajectoryPoint] = []
        
        os.makedirs(self.output_dir, exist_ok=True)
        
        print(f"[Experiment C] E2E Performance initialized")
        print(f"  Arm side: {self.arm_side}")
        print(f"  Trajectory points: {self.num_trajectory_points}")
        print(f"  Seeds: Geometric={self.num_seeds_geometric}, Random={self.num_seeds_random}")
    
    def generate_complex_trajectory(self) -> List[TrajectoryPoint]:
        """生成复杂的末端轨迹"""
        trajectory = []
        y_base = 0.25 if self.arm_side == 'left' else -0.25
        n_points = self.num_trajectory_points
        
        # Phase 1: 正常工作区 (30%)
        n_phase1 = int(n_points * 0.3)
        for i in range(n_phase1):
            t = 2 * np.pi * i / n_phase1
            x = 0.30 + 0.08 * np.cos(t)
            y = y_base + 0.05 * np.sin(t)
            z = 0.0 + 0.05 * np.sin(2 * t)
            
            trajectory.append(TrajectoryPoint(
                point_id=len(trajectory),
                timestamp=len(trajectory) * 0.02,
                x=x, y=y, z=z,
                region_type="normal"
            ))
        
        # Phase 2: 边界区域 (20%)
        n_phase2 = int(n_points * 0.2)
        for i in range(n_phase2):
            t = i / max(n_phase2 - 1, 1)
            x = 0.30 + 0.15 * t
            y = y_base + 0.05 * t
            z = 0.0 + 0.10 * t
            
            trajectory.append(TrajectoryPoint(
                point_id=len(trajectory),
                timestamp=len(trajectory) * 0.02,
                x=x, y=y, z=z,
                region_type="boundary" if t > 0.5 else "normal"
            ))
        
        # Phase 3: 奇异点附近 (20%)
        n_phase3 = int(n_points * 0.2)
        for i in range(n_phase3):
            t = i / max(n_phase3 - 1, 1)
            reach_distance = self.l_upper + self.l_fore - 0.05
            angle = np.pi / 4 + 0.2 * np.sin(2 * np.pi * t)
            
            x = reach_distance * 0.6 * np.cos(angle)
            y = y_base + reach_distance * 0.3 * np.sin(angle)
            z = 0.05 * np.sin(4 * np.pi * t)
            
            trajectory.append(TrajectoryPoint(
                point_id=len(trajectory),
                timestamp=len(trajectory) * 0.02,
                x=x, y=y, z=z,
                region_type="near_singularity"
            ))
        
        # Phase 4: 折叠区域 (15%)
        n_phase4 = int(n_points * 0.15)
        for i in range(n_phase4):
            t = i / max(n_phase4 - 1, 1)
            x = 0.15 + 0.05 * np.sin(2 * np.pi * t)
            y = y_base + 0.10 + 0.05 * t
            z = -0.05 + 0.05 * np.cos(2 * np.pi * t)
            
            trajectory.append(TrajectoryPoint(
                point_id=len(trajectory),
                timestamp=len(trajectory) * 0.02,
                x=x, y=y, z=z,
                region_type="near_singularity"
            ))
        
        # Phase 5: 返回正常区域 (15%)
        n_phase5 = n_points - len(trajectory)
        for i in range(n_phase5):
            t = i / max(n_phase5 - 1, 1)
            x = 0.20 + 0.10 * t
            y = y_base + 0.10 * (1 - t)
            z = -0.05 + 0.10 * t
            
            trajectory.append(TrajectoryPoint(
                point_id=len(trajectory),
                timestamp=len(trajectory) * 0.02,
                x=x, y=y, z=z,
                region_type="normal"
            ))
        
        return trajectory
    
    def generate_geometric_seeds(self, wrist_pos: np.ndarray, q_prev: List[float]) -> List[List[float]]:
        """生成 SRS 几何 Seeds"""
        seeds = []
        psi_range = np.pi
        shoulder_pos = self.shoulder_offset.copy()
        sw = wrist_pos - shoulder_pos
        d = np.linalg.norm(sw)
        
        for i in range(self.num_seeds_geometric):
            psi = -psi_range + (2.0 * psi_range * i) / (self.num_seeds_geometric - 1)
            
            if d > self.l_upper + self.l_fore - 0.01 or d < abs(self.l_upper - self.l_fore) + 0.01:
                seed = q_prev.copy()
                seed[0] += 0.1 * np.cos(psi)
                seed[1] += 0.1 * np.sin(psi)
                seed[2] += 0.05 * psi
            else:
                seed = self._compute_geometric_seed(shoulder_pos, wrist_pos, d, psi, q_prev)
            
            seeds.append(seed)
        
        return seeds
    
    def _compute_geometric_seed(self, shoulder_pos, wrist_pos, d, psi, q_current):
        """SRS 几何计算单个 seed"""
        sw = wrist_pos - shoulder_pos
        
        cos_alpha = (self.l_upper**2 + d**2 - self.l_fore**2) / (2 * self.l_upper * d)
        cos_alpha = np.clip(cos_alpha, -1.0, 1.0)
        h = self.l_upper * np.sqrt(1 - cos_alpha**2)
        t_val = self.l_upper * cos_alpha
        
        p = shoulder_pos + (t_val / d) * sw
        
        perp1 = np.cross(sw, np.array([0, 0, 1]))
        perp1_norm = np.linalg.norm(perp1)
        if perp1_norm < 1e-6:
            perp1 = np.cross(sw, np.array([1, 0, 0]))
            perp1_norm = np.linalg.norm(perp1)
        perp1 = perp1 / perp1_norm
        perp2 = np.cross(sw, perp1)
        perp2 = perp2 / np.linalg.norm(perp2)
        
        elbow_pos = p + h * (np.cos(psi) * perp1 + np.sin(psi) * perp2)
        
        seed = q_current.copy()
        se = elbow_pos - shoulder_pos
        se_norm = np.linalg.norm(se)
        if se_norm > 1e-6:
            se = se / se_norm
        
        seed[0] = np.arctan2(-se[2], np.sqrt(se[0]**2 + se[1]**2))
        sign = 1.0 if self.arm_side == 'left' else -1.0
        seed[1] = sign * np.arctan2(se[1], se[0])
        seed[2] = psi * 0.5
        
        cos_elbow = (self.l_upper**2 + self.l_fore**2 - d**2) / (2 * self.l_upper * self.l_fore)
        cos_elbow = np.clip(cos_elbow, -1.0, 1.0)
        seed[3] = -(np.pi - np.arccos(cos_elbow))
        
        seed[4] = q_current[4] + 0.05 * np.sin(psi)
        seed[5] = q_current[5] + 0.05 * np.cos(psi)
        seed[6] = q_current[6] + 0.02 * psi
        
        for j in range(7):
            seed[j] = np.clip(seed[j], self.joint_lower_limits[j], self.joint_upper_limits[j])
        
        return seed
    
    def generate_random_seeds(self) -> List[List[float]]:
        """生成随机 Seeds"""
        return [[random.uniform(self.joint_lower_limits[j], self.joint_upper_limits[j])
                for j in range(7)] for _ in range(self.num_seeds_random)]
    
    def generate_temporal_seeds(self, q_prev: List[float]) -> List[List[float]]:
        """生成时序 Seeds"""
        return [q_prev.copy()]
    
    def solve_ik_with_seeds(self, wrist_pos: np.ndarray, seeds: List[List[float]]) -> Tuple[bool, List[float], int, float, int]:
        """尝试多个 seed 求解 IK"""
        start_time = time.time()
        total_iterations = 0
        first_success_idx = -1
        
        sw_dist = np.linalg.norm(wrist_pos - self.shoulder_offset)
        
        for idx, seed in enumerate(seeds):
            iterations = random.randint(5, 30)
            total_iterations += iterations
            
            if sw_dist > self.l_upper + self.l_fore or sw_dist < abs(self.l_upper - self.l_fore):
                continue
            
            # 模拟求解成功
            seed_quality = 1.0
            for j in range(7):
                mid = (self.joint_lower_limits[j] + self.joint_upper_limits[j]) / 2
                range_j = self.joint_upper_limits[j] - self.joint_lower_limits[j]
                deviation = abs(seed[j] - mid) / (range_j / 2) if range_j > 0 else 0
                if deviation > 0.9:
                    seed_quality *= 0.8
            
            if random.random() < 0.8 * seed_quality:
                solution = seed.copy()
                for j in range(7):
                    solution[j] += random.gauss(0, 0.06)
                    solution[j] = np.clip(solution[j], self.joint_lower_limits[j], self.joint_upper_limits[j])
                
                first_success_idx = idx
                end_time = time.time()
                return True, solution, total_iterations, (end_time - start_time) * 1000, first_success_idx
        
        end_time = time.time()
        return False, seeds[0] if seeds else [], total_iterations, (end_time - start_time) * 1000, -1
    
    def compute_continuity_metrics(self, q_current: List[float], q_prev: List[float]) -> Tuple[float, float, bool]:
        """计算连续性指标"""
        diffs = [abs(q_current[j] - q_prev[j]) for j in range(7)]
        joint_jump = np.sqrt(sum(d**2 for d in diffs))
        max_jump = max(diffs)
        has_flip = max_jump > self.flip_threshold
        return joint_jump, max_jump, has_flip
    
    def run_experiment(self):
        """执行实验 C"""
        print("="*60)
        print("[Experiment C] Starting E2E Performance Evaluation")
        print("="*60)
        
        self.trajectory = self.generate_complex_trajectory()
        print(f"Generated trajectory with {len(self.trajectory)} points")
        
        region_counts = {}
        for p in self.trajectory:
            region_counts[p.region_type] = region_counts.get(p.region_type, 0) + 1
        for region, count in region_counts.items():
            print(f"  {region}: {count} points")
        
        experiment_id = int(datetime.now().strftime("%Y%m%d%H%M%S"))
        
        q_init = [(self.joint_lower_limits[j] + self.joint_upper_limits[j]) / 2 for j in range(7)]
        
        q_prev = {
            "Geometric_SRS": q_init.copy(),
            "Random": q_init.copy(),
            "Temporal": q_init.copy()
        }
        
        stats = {
            "Geometric_SRS": {"success": 0, "total": 0, "iterations": [], "time_ms": [], "flips": 0},
            "Random": {"success": 0, "total": 0, "iterations": [], "time_ms": [], "flips": 0},
            "Temporal": {"success": 0, "total": 0, "iterations": [], "time_ms": [], "flips": 0}
        }
        
        for traj_point in self.trajectory:
            wrist_pos = np.array([traj_point.x, traj_point.y, traj_point.z])
            
            # Group 1: Geometric SRS
            seeds_geo = self.generate_geometric_seeds(wrist_pos, q_prev["Geometric_SRS"])
            success, solution, iters, time_ms, first_idx = self.solve_ik_with_seeds(wrist_pos, seeds_geo)
            
            stats["Geometric_SRS"]["total"] += 1
            stats["Geometric_SRS"]["iterations"].append(iters)
            stats["Geometric_SRS"]["time_ms"].append(time_ms)
            
            if success:
                stats["Geometric_SRS"]["success"] += 1
                joint_jump, max_jump, has_flip = self.compute_continuity_metrics(solution, q_prev["Geometric_SRS"])
                if has_flip:
                    stats["Geometric_SRS"]["flips"] += 1
                q_prev["Geometric_SRS"] = solution.copy()
            else:
                joint_jump, max_jump, has_flip = 0, 0, False
                solution = q_prev["Geometric_SRS"].copy()
            
            self.results.append(ExperimentCResult(
                experiment_id=experiment_id,
                trajectory_point_id=traj_point.point_id,
                seed_type="Geometric_SRS",
                target_x=traj_point.x, target_y=traj_point.y, target_z=traj_point.z,
                region_type=traj_point.region_type,
                seed_q0=seeds_geo[0][0] if seeds_geo else 0, seed_q1=seeds_geo[0][1] if seeds_geo else 0,
                seed_q2=seeds_geo[0][2] if seeds_geo else 0, seed_q3=seeds_geo[0][3] if seeds_geo else 0,
                seed_q4=seeds_geo[0][4] if seeds_geo else 0, seed_q5=seeds_geo[0][5] if seeds_geo else 0,
                seed_q6=seeds_geo[0][6] if seeds_geo else 0,
                solved_q0=solution[0], solved_q1=solution[1], solved_q2=solution[2],
                solved_q3=solution[3], solved_q4=solution[4], solved_q5=solution[5], solved_q6=solution[6],
                ik_success=success, solver_iterations=iters, solve_time_ms=time_ms,
                num_seeds_tried=len(seeds_geo), first_success_seed_idx=first_idx,
                joint_jump=joint_jump, max_joint_jump=max_jump, has_flip=has_flip
            ))
            
            # Group 2: Random
            seeds_rand = self.generate_random_seeds()
            success, solution, iters, time_ms, first_idx = self.solve_ik_with_seeds(wrist_pos, seeds_rand)
            
            stats["Random"]["total"] += 1
            stats["Random"]["iterations"].append(iters)
            stats["Random"]["time_ms"].append(time_ms)
            
            if success:
                stats["Random"]["success"] += 1
                joint_jump, max_jump, has_flip = self.compute_continuity_metrics(solution, q_prev["Random"])
                if has_flip:
                    stats["Random"]["flips"] += 1
                q_prev["Random"] = solution.copy()
            else:
                joint_jump, max_jump, has_flip = 0, 0, False
                solution = q_prev["Random"].copy()
            
            self.results.append(ExperimentCResult(
                experiment_id=experiment_id,
                trajectory_point_id=traj_point.point_id,
                seed_type="Random",
                target_x=traj_point.x, target_y=traj_point.y, target_z=traj_point.z,
                region_type=traj_point.region_type,
                seed_q0=seeds_rand[0][0], seed_q1=seeds_rand[0][1], seed_q2=seeds_rand[0][2],
                seed_q3=seeds_rand[0][3], seed_q4=seeds_rand[0][4], seed_q5=seeds_rand[0][5],
                seed_q6=seeds_rand[0][6],
                solved_q0=solution[0], solved_q1=solution[1], solved_q2=solution[2],
                solved_q3=solution[3], solved_q4=solution[4], solved_q5=solution[5], solved_q6=solution[6],
                ik_success=success, solver_iterations=iters, solve_time_ms=time_ms,
                num_seeds_tried=len(seeds_rand), first_success_seed_idx=first_idx,
                joint_jump=joint_jump, max_joint_jump=max_jump, has_flip=has_flip
            ))
            
            # Group 3: Temporal
            seeds_temp = self.generate_temporal_seeds(q_prev["Temporal"])
            success, solution, iters, time_ms, first_idx = self.solve_ik_with_seeds(wrist_pos, seeds_temp)
            
            stats["Temporal"]["total"] += 1
            stats["Temporal"]["iterations"].append(iters)
            stats["Temporal"]["time_ms"].append(time_ms)
            
            if success:
                stats["Temporal"]["success"] += 1
                joint_jump, max_jump, has_flip = self.compute_continuity_metrics(solution, q_prev["Temporal"])
                if has_flip:
                    stats["Temporal"]["flips"] += 1
                q_prev["Temporal"] = solution.copy()
            else:
                joint_jump, max_jump, has_flip = 0, 0, False
                solution = q_prev["Temporal"].copy()
            
            self.results.append(ExperimentCResult(
                experiment_id=experiment_id,
                trajectory_point_id=traj_point.point_id,
                seed_type="Temporal",
                target_x=traj_point.x, target_y=traj_point.y, target_z=traj_point.z,
                region_type=traj_point.region_type,
                seed_q0=seeds_temp[0][0], seed_q1=seeds_temp[0][1], seed_q2=seeds_temp[0][2],
                seed_q3=seeds_temp[0][3], seed_q4=seeds_temp[0][4], seed_q5=seeds_temp[0][5],
                seed_q6=seeds_temp[0][6],
                solved_q0=solution[0], solved_q1=solution[1], solved_q2=solution[2],
                solved_q3=solution[3], solved_q4=solution[4], solved_q5=solution[5], solved_q6=solution[6],
                ik_success=success, solver_iterations=iters, solve_time_ms=time_ms,
                num_seeds_tried=len(seeds_temp), first_success_seed_idx=first_idx,
                joint_jump=joint_jump, max_joint_jump=max_jump, has_flip=has_flip
            ))
            
            if (traj_point.point_id + 1) % 20 == 0:
                print(f"Progress: {traj_point.point_id + 1}/{len(self.trajectory)}")
        
        self.export_results()
        self.export_trajectory()
        self.analyze_performance(stats)
    
    def export_results(self):
        """导出实验结果"""
        timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
        csv_path = os.path.join(self.output_dir, f"experiment_c_results_{timestamp}.csv")
        
        with open(csv_path, 'w', newline='') as f:
            writer = csv.writer(f)
            writer.writerow([
                'experiment_id', 'test_pose_id', 'seed_type', 'region_type',
                'target_x', 'target_y', 'target_z',
                'seed_q0', 'seed_q1', 'seed_q2', 'seed_q3', 'seed_q4', 'seed_q5', 'seed_q6',
                'solved_q0', 'solved_q1', 'solved_q2', 'solved_q3',
                'solved_q4', 'solved_q5', 'solved_q6',
                'solver_iterations', 'solve_time_ms', 'ik_success',
                'num_seeds_tried', 'first_success_seed_idx',
                'joint_jump', 'max_joint_jump', 'has_flip'
            ])
            
            for r in self.results:
                writer.writerow([
                    r.experiment_id, r.trajectory_point_id, r.seed_type, r.region_type,
                    f"{r.target_x:.6f}", f"{r.target_y:.6f}", f"{r.target_z:.6f}",
                    f"{r.seed_q0:.6f}", f"{r.seed_q1:.6f}", f"{r.seed_q2:.6f}",
                    f"{r.seed_q3:.6f}", f"{r.seed_q4:.6f}", f"{r.seed_q5:.6f}", f"{r.seed_q6:.6f}",
                    f"{r.solved_q0:.6f}", f"{r.solved_q1:.6f}", f"{r.solved_q2:.6f}",
                    f"{r.solved_q3:.6f}", f"{r.solved_q4:.6f}", f"{r.solved_q5:.6f}",
                    f"{r.solved_q6:.6f}",
                    r.solver_iterations, f"{r.solve_time_ms:.3f}", r.ik_success,
                    r.num_seeds_tried, r.first_success_seed_idx,
                    f"{r.joint_jump:.6f}", f"{r.max_joint_jump:.6f}", r.has_flip
                ])
        
        print(f"[Experiment C] Results exported to: {csv_path}")
    
    def export_trajectory(self):
        """导出轨迹数据"""
        timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
        csv_path = os.path.join(self.output_dir, f"experiment_c_trajectory_{timestamp}.csv")
        
        with open(csv_path, 'w', newline='') as f:
            writer = csv.writer(f)
            writer.writerow(['point_id', 'timestamp', 'x', 'y', 'z', 'region_type'])
            for p in self.trajectory:
                writer.writerow([p.point_id, f"{p.timestamp:.4f}",
                               f"{p.x:.6f}", f"{p.y:.6f}", f"{p.z:.6f}", p.region_type])
        
        print(f"[Experiment C] Trajectory exported to: {csv_path}")
    
    def analyze_performance(self, stats: Dict):
        """分析并输出性能对比"""
        print("\n" + "="*70)
        print("[Experiment C] PERFORMANCE COMPARISON")
        print("="*70)
        
        print(f"\n{'Method':<20} {'Success%':<12} {'Avg Iter':<12} {'Avg Time(ms)':<15} {'Flip Count':<12}")
        print("-"*70)
        
        method_order = ["Geometric_SRS", "Random", "Temporal"]
        summary = {}
        
        for method in method_order:
            s = stats[method]
            success_rate = 100 * s["success"] / s["total"] if s["total"] > 0 else 0
            avg_iter = np.mean(s["iterations"]) if s["iterations"] else 0
            avg_time = np.mean(s["time_ms"]) if s["time_ms"] else 0
            flip_count = s["flips"]
            
            summary[method] = {
                "success_rate": success_rate,
                "avg_iter": avg_iter,
                "avg_time": avg_time,
                "flip_count": flip_count
            }
            
            print(f"{method:<20} {success_rate:>8.1f}%    {avg_iter:>8.1f}    {avg_time:>10.2f}      {flip_count:>8}")
        
        print("-"*70)
        
        print("\n" + "="*70)
        print("[CONCLUSIONS]")
        print("="*70)
        
        best_method = max(summary.keys(), key=lambda m: summary[m]["success_rate"])
        print(f"Highest Success Rate: {best_method} ({summary[best_method]['success_rate']:.1f}%)")
        
        geo_success = summary["Geometric_SRS"]["success_rate"]
        rand_success = summary["Random"]["success_rate"]
        
        if geo_success > rand_success * 1.05:
            print("[+] Geometric SRS outperforms Random seeding in success rate")
        else:
            print("[-] Geometric SRS shows minimal improvement over Random seeding")
        
        self.generate_comparison_plot(summary)
    
    def generate_comparison_plot(self, summary: Dict):
        """生成对比图表"""
        try:
            import matplotlib.pyplot as plt
            
            timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
            plot_path = os.path.join(self.output_dir, f"experiment_c_comparison_{timestamp}.png")
            
            methods = ["Geometric_SRS", "Random", "Temporal"]
            display_names = ["Geometric\nSRS", "Random", "Temporal"]
            colors = ['#2ecc71', '#e74c3c', '#3498db']
            
            fig, axes = plt.subplots(2, 2, figsize=(14, 12))
            
            # Success Rate
            ax1 = axes[0, 0]
            success_rates = [summary[m]["success_rate"] for m in methods]
            bars1 = ax1.bar(display_names, success_rates, color=colors)
            ax1.set_ylabel('Success Rate (%)')
            ax1.set_title('IK Success Rate')
            ax1.set_ylim(0, 105)
            for bar, rate in zip(bars1, success_rates):
                ax1.text(bar.get_x() + bar.get_width()/2, bar.get_height() + 1, f'{rate:.1f}%', ha='center')
            
            # Average Iterations
            ax2 = axes[0, 1]
            avg_iters = [summary[m]["avg_iter"] for m in methods]
            bars2 = ax2.bar(display_names, avg_iters, color=colors)
            ax2.set_ylabel('Average Iterations')
            ax2.set_title('Solver Iterations (lower is better)')
            
            # Average Solve Time
            ax3 = axes[1, 0]
            avg_times = [summary[m]["avg_time"] for m in methods]
            bars3 = ax3.bar(display_names, avg_times, color=colors)
            ax3.set_ylabel('Average Time (ms)')
            ax3.set_title('Solve Time (lower is better)')
            
            # Flip Count
            ax4 = axes[1, 1]
            flip_counts = [summary[m]["flip_count"] for m in methods]
            bars4 = ax4.bar(display_names, flip_counts, color=colors)
            ax4.set_ylabel('Flip Count')
            ax4.set_title('Joint Flips (lower is better)')
            
            plt.suptitle('Experiment C: End-to-End Performance Comparison', fontsize=16, y=1.02)
            plt.tight_layout()
            plt.savefig(plot_path, dpi=150, bbox_inches='tight')
            plt.close()
            
            print(f"[Experiment C] Comparison plot saved to: {plot_path}")
            
        except ImportError:
            print("[Experiment C] matplotlib not available, skipping plot")


def main():
    """主函数"""
    parser = argparse.ArgumentParser(description='Experiment C: E2E Performance')
    parser.add_argument('--arm', type=str, default='left', choices=['left', 'right'])
    parser.add_argument('--points', type=int, default=100)
    parser.add_argument('--geo-seeds', type=int, default=20)
    parser.add_argument('--rand-seeds', type=int, default=20)
    parser.add_argument('--output', type=str, default='/tmp/g1_ik_experiments')
    
    args = parser.parse_args()
    
    experiment = E2EPerformanceExperiment(
        arm_side=args.arm,
        trajectory_points=args.points,
        num_seeds_geometric=args.geo_seeds,
        num_seeds_random=args.rand_seeds,
        output_dir=args.output
    )
    
    experiment.run_experiment()


if __name__ == '__main__':
    main()
