#!/usr/bin/env python3
"""
G1 Dual-Arm Workspace Analysis V2 - Fast version
Pure FK Monte-Carlo scan + targeted IK for specific positions.
"""

import numpy as np
from scipy.spatial.transform import Rotation
from scipy.optimize import minimize
import time

# ============================================================
# FK functions (same as V1)
# ============================================================

def make_tf(xyz, rpy):
    T = np.eye(4)
    T[:3, 3] = xyz
    if rpy is not None and np.any(np.array(rpy) != 0):
        T[:3, :3] = Rotation.from_euler('xyz', rpy).as_matrix()
    return T

def rot_axis(axis, angle):
    T = np.eye(4)
    T[:3, :3] = Rotation.from_euler(axis, angle).as_matrix()
    return T

def left_arm_fk(q):
    T = np.eye(4)
    T = T @ make_tf([0.0039563, 0.10022, 0.24778], [0.27931, 5.4949e-5, -0.00019159])
    T = T @ rot_axis('y', q[0])
    T = T @ make_tf([0, 0.038, -0.013831], [-0.27925, 0, 0])
    T = T @ rot_axis('x', q[1])
    T = T @ make_tf([0, 0.00624, -0.1032], [0, 0, 0])
    T = T @ rot_axis('z', q[2])
    T = T @ make_tf([0.015783, 0, -0.080518], [0, 0, 0])
    T = T @ rot_axis('y', q[3])
    T = T @ make_tf([0.100, 0.00188791, -0.010], [0, 0, 0])
    T = T @ rot_axis('x', q[4])
    T = T @ make_tf([0.038, 0, 0], [0, 0, 0])
    T = T @ rot_axis('y', q[5])
    T = T @ make_tf([0.046, 0, 0], [0, 0, 0])
    T = T @ rot_axis('z', q[6])
    T = T @ make_tf([0.0415, 0.003, 0], [1.5708, 0, 1.5708])
    T = T @ make_tf([0.0018, 0.0, 0.08], [0, 0, 0])
    return T

def right_arm_fk(q):
    T = np.eye(4)
    T = T @ make_tf([0.0039563, -0.10021, 0.24778], [-0.27931, 5.4949e-5, 0.00019159])
    T = T @ rot_axis('y', q[0])
    T = T @ make_tf([0, -0.038, -0.013831], [0.27925, 0, 0])
    T = T @ rot_axis('x', q[1])
    T = T @ make_tf([0, -0.00624, -0.1032], [0, 0, 0])
    T = T @ rot_axis('z', q[2])
    T = T @ make_tf([0.015783, 0, -0.080518], [0, 0, 0])
    T = T @ rot_axis('y', q[3])
    T = T @ make_tf([0.100, -0.00188791, -0.010], [0, 0, 0])
    T = T @ rot_axis('x', q[4])
    T = T @ make_tf([0.038, 0, 0], [0, 0, 0])
    T = T @ rot_axis('y', q[5])
    T = T @ make_tf([0.046, 0, 0], [0, 0, 0])
    T = T @ rot_axis('z', q[6])
    T = T @ make_tf([0.0415, -0.003, 0], [1.5708, 0, 1.5708])
    T = T @ make_tf([0.0018, 0.0, 0.08], [0, 0, 0])
    return T

# Joint limits
MARGIN = 0.02

CUSTOM_LEFT_LOWER  = np.array([-3.0892, -0.3, -1.2, -1.0472, -1.972222054, -1.614429558, -1.614429558])
CUSTOM_LEFT_UPPER  = np.array([ 2.6704,  1.8,  1.2,  1.5708,  1.972222054,  1.614429558,  1.614429558])
CUSTOM_RIGHT_LOWER = np.array([-3.0892, -1.8, -1.2, -1.0472, -1.972222054, -1.614429558, -1.614429558])
CUSTOM_RIGHT_UPPER = np.array([ 2.6704,  0.3,  1.2,  1.5708,  1.972222054,  1.614429558,  1.614429558])

# Target orientation
TARGET_QUAT = np.array([0, 1, 0, 0])  # x,y,z,w
TARGET_ROT = Rotation.from_quat(TARGET_QUAT).as_matrix()

def ori_error(R):
    R_err = TARGET_ROT.T @ R
    return np.arccos(np.clip((np.trace(R_err) - 1) / 2, -1, 1))

def ik_cost(q, fk_func, target_pos, lower, upper):
    T = fk_func(q)
    pos_err = np.linalg.norm(T[:3, 3] - target_pos)
    o_err = ori_error(T[:3, :3])
    lim_pen = sum(100.0 for i in range(7) if q[i] < lower[i]+MARGIN or q[i] > upper[i]-MARGIN)
    return pos_err * 1000 + o_err * 100 + lim_pen

def check_ik(fk_func, target_pos, lower, upper, n_tries=50):
    bounds = list(zip(lower + MARGIN, upper - MARGIN))
    best_perr = float('inf')
    best_oerr = float('inf')
    best_q = None
    
    for _ in range(n_tries):
        q0 = np.array([np.random.uniform(lo, hi) for lo, hi in bounds])
        try:
            result = minimize(
                lambda q: ik_cost(q, fk_func, target_pos, lower, upper),
                q0, method='L-BFGS-B', bounds=bounds,
                options={'maxiter': 300, 'ftol': 1e-9}
            )
            T = fk_func(result.x)
            perr = np.linalg.norm(T[:3, 3] - target_pos)
            oerr = ori_error(T[:3, :3])
            if perr + oerr < best_perr + best_oerr:
                best_perr = perr
                best_oerr = oerr
                best_q = result.x
        except:
            continue
    
    ok = best_perr < 0.002 and best_oerr < 0.05
    return ok, best_q, best_perr, best_oerr

def mc_scan(fk_func, lower, upper, arm_name, n_samples=500000):
    """Large Monte-Carlo FK scan to map reachable workspace at target orientation."""
    print(f"\n{'='*70}")
    print(f"  {arm_name}: Monte-Carlo FK Workspace Scan")
    print(f"  Orientation: quat=(0,1,0,0) = top-down grasp")
    print(f"  Samples: {n_samples:,}")
    print(f"{'='*70}")
    
    t0 = time.time()
    
    lo = lower + MARGIN
    hi = upper - MARGIN
    
    # Generate all random configs at once
    Q = np.random.uniform(lo, hi, size=(n_samples, 7))
    
    # Collect results in bins
    ori_thresholds = [0.05, 0.10, 0.15, 0.20, 0.30]
    results = {th: [] for th in ori_thresholds}
    
    for i in range(n_samples):
        T = fk_func(Q[i])
        oerr = ori_error(T[:3, :3])
        pos = T[:3, 3]
        for th in ori_thresholds:
            if oerr < th:
                results[th].append(pos)
    
    dt = time.time() - t0
    print(f"  Time: {dt:.1f}s\n")
    
    for th in ori_thresholds:
        pts = results[th]
        if pts:
            arr = np.array(pts)
            pct = len(pts) / n_samples * 100
            print(f"  ori_err < {th:.2f} rad ({np.degrees(th):.1f}°): {len(pts):,} configs ({pct:.2f}%)")
            print(f"    x: [{arr[:,0].min():.3f}, {arr[:,0].max():.3f}]")
            print(f"    y: [{arr[:,1].min():.3f}, {arr[:,1].max():.3f}]")
            print(f"    z: [{arr[:,2].min():.3f}, {arr[:,2].max():.3f}]")
            
            # Max reach in forward direction (x)
            max_x_idx = np.argmax(arr[:,0])
            print(f"    Max x reach: ({arr[max_x_idx,0]:.3f}, {arr[max_x_idx,1]:.3f}, {arr[max_x_idx,2]:.3f})")
            
            # Max dist from origin
            dists = np.sqrt(arr[:,0]**2 + arr[:,1]**2 + arr[:,2]**2)
            max_d_idx = np.argmax(dists)
            print(f"    Max distance: ({arr[max_d_idx,0]:.3f}, {arr[max_d_idx,1]:.3f}, {arr[max_d_idx,2]:.3f}), d={dists[max_d_idx]:.3f}")
        else:
            print(f"  ori_err < {th:.2f} rad: 0 configs")
        print()
    
    return results

def run_targeted_ik(fk_func, lower, upper, arm_name, positions):
    """Test IK for specific positions."""
    print(f"\n{'='*70}")
    print(f"  {arm_name}: Targeted IK Test")
    print(f"  orientation = (0, 1, 0, 0) [x,y,z,w]")
    print(f"{'='*70}")
    
    for name, pos in positions:
        t0 = time.time()
        ok, q_sol, perr, oerr = check_ik(fk_func, np.array(pos), lower, upper, n_tries=40)
        dt = time.time() - t0
        status = "✅ OK" if ok else "❌ FAIL"
        print(f"  {name:30s} ({pos[0]:.3f},{pos[1]:.3f},{pos[2]:.3f}): {status}  perr={perr*1000:.1f}mm oerr={np.degrees(oerr):.1f}°  ({dt:.1f}s)")
        if ok and q_sol is not None:
            T = fk_func(q_sol)
            actual_pos = T[:3, 3]
            print(f"    {'':30s}  actual=({actual_pos[0]:.4f},{actual_pos[1]:.4f},{actual_pos[2]:.4f})")
            # Check which joints are near limits
            near_limit = []
            for j in range(7):
                if q_sol[j] < lower[j] + 0.05:
                    near_limit.append(f"j{j}={q_sol[j]:.3f}~lower({lower[j]:.3f})")
                elif q_sol[j] > upper[j] - 0.05:
                    near_limit.append(f"j{j}={q_sol[j]:.3f}~upper({upper[j]:.3f})")
            if near_limit:
                print(f"    {'':30s}  ⚠️ Near limits: {', '.join(near_limit)}")

if __name__ == "__main__":
    np.random.seed(42)
    
    print("G1 Dual-Arm Workspace Analysis V2")
    print(f"Target: quat=(0,1,0,0) [x,y,z,w] = end-effector pointing DOWN")
    
    # FK sanity check
    T0 = left_arm_fk(np.zeros(7))
    print(f"\nFK check (left, q=0): pos=({T0[0,3]:.4f}, {T0[1,3]:.4f}, {T0[2,3]:.4f})")
    T0r = right_arm_fk(np.zeros(7))
    print(f"FK check (right, q=0): pos=({T0r[0,3]:.4f}, {T0r[1,3]:.4f}, {T0r[2,3]:.4f})")
    
    # Phase 1: Monte-Carlo scan
    mc_left = mc_scan(left_arm_fk, CUSTOM_LEFT_LOWER, CUSTOM_LEFT_UPPER, "LEFT ARM", n_samples=500000)
    mc_right = mc_scan(right_arm_fk, CUSTOM_RIGHT_LOWER, CUSTOM_RIGHT_UPPER, "RIGHT ARM", n_samples=500000)
    
    # Phase 2: Targeted IK for specific positions
    test_positions = [
        # Current place spots
        ("place (0.30, 0.25, 0.00)",     [0.300, 0.250, 0.000]),
        ("place+off50 (0.30,0.25,0.05)", [0.300, 0.250, 0.050]),
        ("place+off30 (0.30,0.25,0.03)", [0.300, 0.250, 0.030]),
        ("place+off20 (0.30,0.25,0.02)", [0.300, 0.250, 0.020]),
        # Alternative place spots (closer y)
        ("place (0.30, 0.20, 0.00)",     [0.300, 0.200, 0.000]),
        ("place+off50 (0.30,0.20,0.05)", [0.300, 0.200, 0.050]),
        ("place+off30 (0.30,0.20,0.03)", [0.300, 0.200, 0.030]),
        ("place (0.30, 0.15, 0.00)",     [0.300, 0.150, 0.000]),
        ("place+off50 (0.30,0.15,0.05)", [0.300, 0.150, 0.050]),
        ("place+off30 (0.30,0.15,0.03)", [0.300, 0.150, 0.030]),
        # Closer x
        ("place (0.25, 0.20, 0.00)",     [0.250, 0.200, 0.000]),
        ("place+off50 (0.25,0.20,0.05)", [0.250, 0.200, 0.050]),
        ("place+off30 (0.25,0.20,0.03)", [0.250, 0.200, 0.030]),
        # Grasp positions from latest log
        ("grasp (0.327,0.116,0.007)",    [0.327, 0.116, 0.007]),
        ("grasp+off50 (0.327,0.116,0.057)", [0.327, 0.116, 0.057]),
        ("grasp+off30 (0.327,0.116,0.037)", [0.327, 0.116, 0.037]),
    ]
    
    print("\n" + "="*70)
    print("  LEFT ARM - IK Tests")
    print("="*70)
    run_targeted_ik(left_arm_fk, CUSTOM_LEFT_LOWER, CUSTOM_LEFT_UPPER, "LEFT ARM", test_positions)
    
    # Right arm: mirror y for test
    test_positions_right = [
        ("place (0.30, -0.25, 0.00)",     [0.300, -0.250, 0.000]),
        ("place+off50 (0.30,-0.25,0.05)", [0.300, -0.250, 0.050]),
        ("place+off30 (0.30,-0.25,0.03)", [0.300, -0.250, 0.030]),
        ("place (0.30, -0.20, 0.00)",     [0.300, -0.200, 0.000]),
        ("place+off30 (0.30,-0.20,0.03)", [0.300, -0.200, 0.030]),
        ("place (0.30, -0.15, 0.00)",     [0.300, -0.150, 0.000]),
        ("place+off30 (0.30,-0.15,0.03)", [0.300, -0.150, 0.030]),
        # Grasp at y=+0.116 (left-side object tested with right arm)
        ("grasp (0.327,0.116,0.007)",    [0.327, 0.116, 0.007]),
        ("grasp (0.327,-0.116,0.007)",   [0.327, -0.116, 0.007]),
    ]
    
    print("\n" + "="*70)
    print("  RIGHT ARM - IK Tests")
    print("="*70)
    run_targeted_ik(right_arm_fk, CUSTOM_RIGHT_LOWER, CUSTOM_RIGHT_UPPER, "RIGHT ARM", test_positions_right)
    
    print("\n\nDONE.")
