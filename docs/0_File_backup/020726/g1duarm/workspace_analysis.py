#!/usr/bin/env python3
"""
G1 Dual-Arm Workspace Analysis
Compute reachable workspace for orientation quat=(0,1,0,0) | (x,y,z,w)
using FK from URDF + IK grid search via scipy optimize.

Tip frame: L_gripper_tcp / R_gripper_tcp (relative to torso_link)
"""

import numpy as np
from scipy.spatial.transform import Rotation
from scipy.optimize import minimize, differential_evolution
import itertools

# ============================================================
# DH / URDF-based FK for G1 left arm
# Chain: torso_link -> L_shoulder_pitch -> L_shoulder_roll -> L_shoulder_yaw 
#        -> L_elbow -> L_wrist_roll -> L_wrist_pitch -> L_wrist_yaw
#        -> left_gripper_base (fixed) -> L_gripper_tcp (fixed)
# ============================================================

def make_tf(xyz, rpy):
    """Create 4x4 homogeneous transform from xyz translation and rpy euler angles."""
    T = np.eye(4)
    T[:3, 3] = xyz
    if rpy is not None and np.any(np.array(rpy) != 0):
        T[:3, :3] = Rotation.from_euler('xyz', rpy).as_matrix()
    return T

def rot_axis(axis, angle):
    """Create 4x4 rotation about a given axis ('x','y','z') by angle (rad)."""
    T = np.eye(4)
    if axis == 'x':
        T[:3, :3] = Rotation.from_euler('x', angle).as_matrix()
    elif axis == 'y':
        T[:3, :3] = Rotation.from_euler('y', angle).as_matrix()
    elif axis == 'z':
        T[:3, :3] = Rotation.from_euler('z', angle).as_matrix()
    return T

def left_arm_fk(q):
    """
    Forward kinematics for left arm, q = [7 joint angles]
    Returns 4x4 transform of L_gripper_tcp in torso_link frame.
    """
    # Joint definitions from URDF:
    # 1. left_shoulder_pitch_joint: origin=(0.0039563, 0.10022, 0.24778), rpy=(0.27931, 5.4949e-5, -0.00019159), axis=Y
    # 2. left_shoulder_roll_joint:  origin=(0, 0.038, -0.013831), rpy=(-0.27925, 0, 0), axis=X
    # 3. left_shoulder_yaw_joint:   origin=(0, 0.00624, -0.1032), rpy=(0,0,0), axis=Z
    # 4. left_elbow_joint:          origin=(0.015783, 0, -0.080518), rpy=(0,0,0), axis=Y
    # 5. left_wrist_roll_joint:     origin=(0.100, 0.00188791, -0.010), rpy=(0,0,0), axis=X
    # 6. left_wrist_pitch_joint:    origin=(0.038, 0, 0), rpy=(0,0,0), axis=Y
    # 7. left_wrist_yaw_joint:      origin=(0.046, 0, 0), rpy=(0,0,0), axis=Z
    # Fixed: left_gripper_base_joint: origin=(0.0415, 0.003, 0), rpy=(1.5708, 0, 1.5708)
    # Fixed: L_gripper_tcp_joint:     origin=(0.0018, 0.0, 0.08), rpy=(0,0,0) [relative to gripper_base]

    T = np.eye(4)
    
    # Joint 1: shoulder_pitch (Y)
    T = T @ make_tf([0.0039563, 0.10022, 0.24778], [0.27931, 5.4949e-5, -0.00019159])
    T = T @ rot_axis('y', q[0])
    
    # Joint 2: shoulder_roll (X)
    T = T @ make_tf([0, 0.038, -0.013831], [-0.27925, 0, 0])
    T = T @ rot_axis('x', q[1])
    
    # Joint 3: shoulder_yaw (Z)
    T = T @ make_tf([0, 0.00624, -0.1032], [0, 0, 0])
    T = T @ rot_axis('z', q[2])
    
    # Joint 4: elbow (Y)
    T = T @ make_tf([0.015783, 0, -0.080518], [0, 0, 0])
    T = T @ rot_axis('y', q[3])
    
    # Joint 5: wrist_roll (X)
    T = T @ make_tf([0.100, 0.00188791, -0.010], [0, 0, 0])
    T = T @ rot_axis('x', q[4])
    
    # Joint 6: wrist_pitch (Y)
    T = T @ make_tf([0.038, 0, 0], [0, 0, 0])
    T = T @ rot_axis('y', q[5])
    
    # Joint 7: wrist_yaw (Z)
    T = T @ make_tf([0.046, 0, 0], [0, 0, 0])
    T = T @ rot_axis('z', q[6])
    
    # Fixed: gripper_base
    T = T @ make_tf([0.0415, 0.003, 0], [1.5708, 0, 1.5708])
    
    # Fixed: TCP
    T = T @ make_tf([0.0018, 0.0, 0.08], [0, 0, 0])
    
    return T

def right_arm_fk(q):
    """
    Forward kinematics for right arm, q = [7 joint angles]
    Returns 4x4 transform of R_gripper_tcp in torso_link frame.
    """
    T = np.eye(4)
    
    # Joint 1: right_shoulder_pitch (Y)
    T = T @ make_tf([0.0039563, -0.10021, 0.24778], [-0.27931, 5.4949e-5, 0.00019159])
    T = T @ rot_axis('y', q[0])
    
    # Joint 2: right_shoulder_roll (X)
    T = T @ make_tf([0, -0.038, -0.013831], [0.27925, 0, 0])
    T = T @ rot_axis('x', q[1])
    
    # Joint 3: right_shoulder_yaw (Z)
    T = T @ make_tf([0, -0.00624, -0.1032], [0, 0, 0])
    T = T @ rot_axis('z', q[2])
    
    # Joint 4: right_elbow (Y)
    T = T @ make_tf([0.015783, 0, -0.080518], [0, 0, 0])
    T = T @ rot_axis('y', q[3])
    
    # Joint 5: right_wrist_roll (X)
    T = T @ make_tf([0.100, -0.00188791, -0.010], [0, 0, 0])
    T = T @ rot_axis('x', q[4])
    
    # Joint 6: right_wrist_pitch (Y)
    T = T @ make_tf([0.038, 0, 0], [0, 0, 0])
    T = T @ rot_axis('y', q[5])
    
    # Joint 7: right_wrist_yaw (Z)
    T = T @ make_tf([0.046, 0, 0], [0, 0, 0])
    T = T @ rot_axis('z', q[6])
    
    # Fixed: gripper_base
    T = T @ make_tf([0.0415, -0.003, 0], [1.5708, 0, 1.5708])
    
    # Fixed: TCP
    T = T @ make_tf([0.0018, 0.0, 0.08], [0, 0, 0])
    
    return T

# ============================================================
# Joint limits
# ============================================================

# URDF limits
URDF_LEFT_LOWER = np.array([-3.0892, -1.5882, -2.618, -1.0472, -1.972222054, -1.614429558, -1.614429558])
URDF_LEFT_UPPER = np.array([ 2.6704,  2.2515,  2.618,  2.0944,  1.972222054,  1.614429558,  1.614429558])

URDF_RIGHT_LOWER = np.array([-3.0892, -2.2515, -2.618, -1.0472, -1.972222054, -1.614429558, -1.614429558])
URDF_RIGHT_UPPER = np.array([ 2.6704,  1.5882,  2.618,  2.0944,  1.972222054,  1.614429558,  1.614429558])

# Custom narrowed limits (from joint_limits.yaml + ik_kinematic_functions.cpp)
CUSTOM_LEFT_LOWER = np.array([-3.0892, -0.3, -1.2, -1.0472, -1.972222054, -1.614429558, -1.614429558])
CUSTOM_LEFT_UPPER = np.array([ 2.6704,  1.8,  1.2,  1.5708,  1.972222054,  1.614429558,  1.614429558])

CUSTOM_RIGHT_LOWER = np.array([-3.0892, -1.8, -1.2, -1.0472, -1.972222054, -1.614429558, -1.614429558])
CUSTOM_RIGHT_UPPER = np.array([ 2.6704,  0.3,  1.2,  1.5708,  1.972222054,  1.614429558,  1.614429558])

# HARD_LIMIT_MARGIN from IK cost function
MARGIN = 0.02

# ============================================================
# Target orientation: quat = (0, 1, 0, 0) in (x,y,z,w)
# This is a 180° rotation about X axis = top-down grasp
# ============================================================
TARGET_QUAT = np.array([0, 1, 0, 0])  # x, y, z, w
TARGET_ROT = Rotation.from_quat(TARGET_QUAT).as_matrix()

def orientation_error(R):
    """Rotation error between R and TARGET_ROT, returns angle in rad."""
    R_err = TARGET_ROT.T @ R
    angle = np.arccos(np.clip((np.trace(R_err) - 1) / 2, -1, 1))
    return angle

def ik_cost(q, fk_func, target_pos, lower, upper):
    """IK cost: position error + orientation error + joint limit penalty."""
    T = fk_func(q)
    pos = T[:3, 3]
    R = T[:3, :3]
    
    pos_err = np.linalg.norm(pos - target_pos)
    ori_err = orientation_error(R)
    
    # Joint limit penalty
    limit_penalty = 0.0
    for i in range(7):
        if q[i] < lower[i] + MARGIN or q[i] > upper[i] - MARGIN:
            limit_penalty += 100.0
    
    return pos_err * 1000 + ori_err * 100 + limit_penalty

def check_ik_feasibility(fk_func, target_pos, lower, upper, n_tries=30):
    """
    Try to find IK solution for target_pos with TARGET orientation.
    Returns (success, best_q, residual_pos_err, residual_ori_err)
    """
    bounds = list(zip(lower + MARGIN, upper - MARGIN))
    best_cost = float('inf')
    best_q = None
    best_pos_err = float('inf')
    best_ori_err = float('inf')
    
    for attempt in range(n_tries):
        q0 = np.array([np.random.uniform(lo, hi) for lo, hi in bounds])
        
        try:
            result = minimize(
                lambda q: ik_cost(q, fk_func, target_pos, lower, upper),
                q0, method='L-BFGS-B', bounds=bounds,
                options={'maxiter': 500, 'ftol': 1e-10}
            )
            
            T = fk_func(result.x)
            pos_err = np.linalg.norm(T[:3, 3] - target_pos)
            ori_err = orientation_error(T[:3, :3])
            
            if pos_err < best_pos_err and ori_err < best_ori_err:
                best_cost = result.fun
                best_q = result.x
                best_pos_err = pos_err
                best_ori_err = ori_err
                
        except Exception:
            continue
    
    success = best_pos_err < 0.002 and best_ori_err < 0.05  # 2mm, ~3deg
    return success, best_q, best_pos_err, best_ori_err


def scan_workspace_boundary(fk_func, lower, upper, arm_name):
    """
    Scan to find workspace boundaries at the target orientation.
    Use grid search on x,y,z positions.
    """
    print(f"\n{'='*70}")
    print(f"  Workspace Scan: {arm_name}")
    print(f"  Orientation: quat=(0,1,0,0) [x,y,z,w] = 180° about X (top-down)")
    print(f"  Joint limits: {'CUSTOM (narrowed)' if np.any(lower != URDF_LEFT_LOWER) else 'URDF'}")
    print(f"  HARD_LIMIT_MARGIN: {MARGIN} rad")
    print(f"{'='*70}")
    
    # First: do a Monte-Carlo FK sampling to get rough bounds
    print("\n[Phase 1] Monte-Carlo FK sampling (100k random configs)...")
    n_samples = 100000
    positions = []
    for _ in range(n_samples):
        q = np.array([np.random.uniform(lower[i]+MARGIN, upper[i]-MARGIN) for i in range(7)])
        T = fk_func(q)
        R = T[:3, :3]
        ori_err = orientation_error(R)
        if ori_err < 0.3:  # ~17 degrees - rough filter
            positions.append(T[:3, 3])
    
    positions = np.array(positions)
    print(f"  Found {len(positions)} configs with ori_err < 0.3 rad ({len(positions)/n_samples*100:.1f}%)")
    
    if len(positions) == 0:
        print("  WARNING: No configurations found near target orientation!")
        # Just do FK scan anyway
        positions_all = []
        for _ in range(n_samples):
            q = np.array([np.random.uniform(lower[i]+MARGIN, upper[i]-MARGIN) for i in range(7)])
            T = fk_func(q)
            positions_all.append(T[:3, 3])
        positions_all = np.array(positions_all)
        print(f"  Overall FK position range:")
        print(f"    x: [{positions_all[:,0].min():.3f}, {positions_all[:,0].max():.3f}]")
        print(f"    y: [{positions_all[:,1].min():.3f}, {positions_all[:,1].max():.3f}]")
        print(f"    z: [{positions_all[:,2].min():.3f}, {positions_all[:,2].max():.3f}]")
        return
    
    print(f"  Rough position range (ori_err<0.3):")
    print(f"    x: [{positions[:,0].min():.3f}, {positions[:,0].max():.3f}]")
    print(f"    y: [{positions[:,1].min():.3f}, {positions[:,1].max():.3f}]")
    print(f"    z: [{positions[:,2].min():.3f}, {positions[:,2].max():.3f}]")
    
    # Phase 2: Fine IK grid scan
    print(f"\n[Phase 2] IK grid search for exact reachable boundary...")
    
    # Test specific positions of interest
    test_positions = []
    
    # Grid scan: x from 0.20 to 0.50, y from -0.35 to 0.35, z from -0.10 to 0.15
    x_range = np.arange(0.15, 0.55, 0.025)
    y_range = np.arange(-0.35, 0.40, 0.025)
    z_range = np.array([-0.05, -0.02, 0.0, 0.02, 0.05, 0.08, 0.10, 0.12])
    
    reachable = []
    unreachable = []
    
    total = len(x_range) * len(y_range) * len(z_range)
    done = 0
    
    for z in z_range:
        print(f"\n  --- z = {z:.3f} ---")
        z_reach = []
        for x in x_range:
            for y in y_range:
                done += 1
                pos = np.array([x, y, z])
                ok, q_sol, perr, oerr = check_ik_feasibility(fk_func, pos, lower, upper, n_tries=10)
                if ok:
                    z_reach.append((x, y, z))
                    reachable.append((x, y, z))
        
        if z_reach:
            z_arr = np.array(z_reach)
            print(f"    Reachable: {len(z_reach)} points")
            print(f"    x range: [{z_arr[:,0].min():.3f}, {z_arr[:,0].max():.3f}]")
            print(f"    y range: [{z_arr[:,1].min():.3f}, {z_arr[:,1].max():.3f}]")
        else:
            print(f"    Reachable: 0 points")
    
    print(f"\n{'='*70}")
    print(f"  SUMMARY for {arm_name}")
    print(f"{'='*70}")
    if reachable:
        r = np.array(reachable)
        print(f"  Total reachable grid points: {len(reachable)}")
        print(f"  x range: [{r[:,0].min():.3f}, {r[:,0].max():.3f}]")
        print(f"  y range: [{r[:,1].min():.3f}, {r[:,1].max():.3f}]")
        print(f"  z range: [{r[:,2].min():.3f}, {r[:,2].max():.3f}]")
        
        # Find max distance from torso origin
        dists = np.sqrt(r[:,0]**2 + r[:,1]**2 + r[:,2]**2)
        max_idx = np.argmax(dists)
        print(f"\n  Farthest reachable point: ({r[max_idx,0]:.3f}, {r[max_idx,1]:.3f}, {r[max_idx,2]:.3f}), dist={dists[max_idx]:.3f}")
        
        # For specific positions of interest
        print(f"\n  --- Checking specific positions ---")
        test_specific = [
            ("Place target",   [0.300, 0.250, 0.000]),
            ("Place offset50", [0.300, 0.250, 0.050]),
            ("Place offset30", [0.300, 0.250, 0.030]),
            ("Grasp sample",   [0.327, 0.116, 0.007]),
            ("Grasp off50",    [0.327, 0.116, 0.057]),
            ("Grasp off30",    [0.327, 0.116, 0.037]),
            ("Place y=0.20",   [0.300, 0.200, 0.000]),
            ("Place y=0.20 off30", [0.300, 0.200, 0.030]),
            ("Place y=0.20 off50", [0.300, 0.200, 0.050]),
            ("Place y=0.15",   [0.300, 0.150, 0.000]),
            ("Place y=0.15 off30", [0.300, 0.150, 0.030]),
            ("Place y=0.15 off50", [0.300, 0.150, 0.050]),
        ]
        for name, pos in test_specific:
            ok, q_sol, perr, oerr = check_ik_feasibility(fk_func, np.array(pos), lower, upper, n_tries=30)
            status = "✅ OK" if ok else "❌ FAIL"
            print(f"    {name:25s} ({pos[0]:.3f},{pos[1]:.3f},{pos[2]:.3f}): {status}  pos_err={perr*1000:.2f}mm ori_err={np.degrees(oerr):.1f}°")
    else:
        print(f"  No reachable points found!")

    return reachable


if __name__ == "__main__":
    np.random.seed(42)
    
    print("G1 Dual-Arm Workspace Analysis")
    print(f"Target orientation: quat=(0,1,0,0) [x,y,z,w]")
    print(f"  = 180° rotation about X axis (end-effector pointing DOWN)")
    
    # Verify FK with zero config
    T0 = left_arm_fk(np.zeros(7))
    print(f"\nFK sanity check (left arm, q=0):")
    print(f"  TCP pos: ({T0[0,3]:.4f}, {T0[1,3]:.4f}, {T0[2,3]:.4f})")
    q_zero = Rotation.from_matrix(T0[:3,:3]).as_quat()
    print(f"  TCP quat(xyzw): ({q_zero[0]:.4f}, {q_zero[1]:.4f}, {q_zero[2]:.4f}, {q_zero[3]:.4f})")
    
    T0r = right_arm_fk(np.zeros(7))
    print(f"\nFK sanity check (right arm, q=0):")
    print(f"  TCP pos: ({T0r[0,3]:.4f}, {T0r[1,3]:.4f}, {T0r[2,3]:.4f})")
    q_zeror = Rotation.from_matrix(T0r[:3,:3]).as_quat()
    print(f"  TCP quat(xyzw): ({q_zeror[0]:.4f}, {q_zeror[1]:.4f}, {q_zeror[2]:.4f}, {q_zeror[3]:.4f})")
    
    # Left arm with custom limits
    reachable_left = scan_workspace_boundary(left_arm_fk, CUSTOM_LEFT_LOWER, CUSTOM_LEFT_UPPER, "LEFT ARM (Custom Limits)")
    
    # Right arm with custom limits
    reachable_right = scan_workspace_boundary(right_arm_fk, CUSTOM_RIGHT_LOWER, CUSTOM_RIGHT_UPPER, "RIGHT ARM (Custom Limits)")
    
    print("\n\nDONE.")
