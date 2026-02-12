#!/usr/bin/env python3
"""
Rotation Converter Tool
旋转格式转换工具

功能：
1. 欧拉角 (Roll, Pitch, Yaw) → 四元数 (x, y, z, w)
2. 四元数 (x, y, z, w) → 欧拉角 (Roll, Pitch, Yaw)

支持角度制 (degrees) 和弧度制 (radians)
自动归一化四元数
"""

import sys
import numpy as np

try:
    from scipy.spatial.transform import Rotation as R
    SCIPY_OK = True
except ImportError:
    SCIPY_OK = False
    print("⚠️  Warning: scipy not installed, using manual conversion (less accurate)")
    print("   Install: pip install scipy")
    print()

def manual_euler_to_quat(roll, pitch, yaw):
    """手动欧拉角转四元数 (XYZ顺序，弧度)"""
    cr = np.cos(roll * 0.5)
    sr = np.sin(roll * 0.5)
    cp = np.cos(pitch * 0.5)
    sp = np.sin(pitch * 0.5)
    cy = np.cos(yaw * 0.5)
    sy = np.sin(yaw * 0.5)

    qw = cr * cp * cy + sr * sp * sy
    qx = sr * cp * cy - cr * sp * sy
    qy = cr * sp * cy + sr * cp * sy
    qz = cr * cp * sy - sr * sp * cy

    return np.array([qx, qy, qz, qw])

def manual_quat_to_euler(qx, qy, qz, qw):
    """手动四元数转欧拉角 (XYZ顺序，返回弧度)"""
    # Roll (x-axis rotation)
    sinr_cosp = 2 * (qw * qx + qy * qz)
    cosr_cosp = 1 - 2 * (qx * qx + qy * qy)
    roll = np.arctan2(sinr_cosp, cosr_cosp)

    # Pitch (y-axis rotation)
    sinp = 2 * (qw * qy - qz * qx)
    if abs(sinp) >= 1:
        pitch = np.copysign(np.pi / 2, sinp)  # use 90 degrees if out of range
    else:
        pitch = np.arcsin(sinp)

    # Yaw (z-axis rotation)
    siny_cosp = 2 * (qw * qz + qx * qy)
    cosy_cosp = 1 - 2 * (qy * qy + qz * qz)
    yaw = np.arctan2(siny_cosp, cosy_cosp)

    return roll, pitch, yaw

def normalize_quaternion(qx, qy, qz, qw):
    """归一化四元数"""
    norm = np.sqrt(qx**2 + qy**2 + qz**2 + qw**2)
    if norm < 1e-9:
        print("❌ Error: Zero quaternion, using identity quaternion")
        return 0.0, 0.0, 0.0, 1.0
    return qx/norm, qy/norm, qz/norm, qw/norm

def euler_to_quaternion():
    """欧拉角转四元数"""
    print("\n" + "="*70)
    print("欧拉角 → 四元数转换")
    print("="*70)
    
    # 选择角度单位
    print("\n选择角度单位:")
    print("  1. 度 (degrees)")
    print("  2. 弧度 (radians)")
    
    while True:
        try:
            unit_choice = input("请输入选择 (1/2, 默认1): ").strip() or "1"
            if unit_choice in ["1", "2"]:
                break
            print("❌ 无效输入，请输入 1 或 2")
        except KeyboardInterrupt:
            print("\n\n👋 Bye!")
            sys.exit(0)
    
    use_degrees = (unit_choice == "1")
    unit_name = "度" if use_degrees else "弧度"
    
    # 输入欧拉角
    print(f"\n请输入欧拉角 (单位: {unit_name}):")
    print("欧拉角顺序: Roll (X轴), Pitch (Y轴), Yaw (Z轴)")
    print("示例: 0 90 0  (绕Y轴旋转90度，末端朝下)")
    
    while True:
        try:
            euler_input = input("\n请输入 Roll Pitch Yaw (用空格分隔): ").strip()
            if not euler_input:
                print("❌ 输入不能为空")
                continue
            
            values = euler_input.split()
            if len(values) != 3:
                print(f"❌ 需要输入3个值，你输入了 {len(values)} 个")
                continue
            
            roll, pitch, yaw = map(float, values)
            break
            
        except ValueError:
            print("❌ 无效输入，请输入数字")
        except KeyboardInterrupt:
            print("\n\n👋 Bye!")
            sys.exit(0)
    
    # 转换为弧度（如果需要）
    if use_degrees:
        roll_rad = np.radians(roll)
        pitch_rad = np.radians(pitch)
        yaw_rad = np.radians(yaw)
    else:
        roll_rad, pitch_rad, yaw_rad = roll, pitch, yaw
    
    # 执行转换
    if SCIPY_OK:
        r = R.from_euler('xyz', [roll_rad, pitch_rad, yaw_rad], degrees=False)
        quat = r.as_quat()  # [x, y, z, w]
        qx, qy, qz, qw = quat
    else:
        quat = manual_euler_to_quat(roll_rad, pitch_rad, yaw_rad)
        qx, qy, qz, qw = quat
    
    # 归一化（确保精度）
    qx, qy, qz, qw = normalize_quaternion(qx, qy, qz, qw)
    
    # 输出结果
    print("\n" + "="*70)
    print("✅ 转换结果:")
    print("="*70)
    print(f"\n输入欧拉角 ({unit_name}):")
    print(f"  Roll  (X轴): {roll:.6f}")
    print(f"  Pitch (Y轴): {pitch:.6f}")
    print(f"  Yaw   (Z轴): {yaw:.6f}")
    
    if use_degrees:
        print(f"\n欧拉角 (弧度):")
        print(f"  Roll:  {roll_rad:.6f}")
        print(f"  Pitch: {pitch_rad:.6f}")
        print(f"  Yaw:   {yaw_rad:.6f}")
    
    print(f"\n四元数 (归一化):")
    print(f"  x: {qx:.6f}")
    print(f"  y: {qy:.6f}")
    print(f"  z: {qz:.6f}")
    print(f"  w: {qw:.6f}")
    
    # 验证归一化
    norm = np.sqrt(qx**2 + qy**2 + qz**2 + qw**2)
    print(f"\n✓ 四元数范数: {norm:.9f} (应该 ≈ 1.0)")
    
    # ROS格式输出
    print("\n" + "-"*70)
    print("📋 ROS geometry_msgs/Quaternion 格式:")
    print("-"*70)
    print(f"orientation: {{x: {qx:.3f}, y: {qy:.3f}, z: {qz:.3f}, w: {qw:.3f}}}")
    
    # 完整 PoseStamped 示例
    print("\n" + "-"*70)
    print("📋 完整 ROS PoseStamped 示例:")
    print("-"*70)
    print("ros2 topic pub --once /manual_grasp_pose geometry_msgs/msg/PoseStamped '{")
    print("  header: {frame_id: \"torso_link\"},")
    print("  pose: {")
    print("    position: {x: 0.3, y: 0.15, z: 0.1},")
    print(f"    orientation: {{x: {qx:.3f}, y: {qy:.3f}, z: {qz:.3f}, w: {qw:.3f}}}")
    print("  }")
    print("}'")
    print()

def quaternion_to_euler():
    """四元数转欧拉角"""
    print("\n" + "="*70)
    print("四元数 → 欧拉角转换")
    print("="*70)
    
    # 输入四元数
    print("\n请输入四元数 [x, y, z, w]:")
    print("示例: 0 0.707 0 0.707  (绕Y轴旋转90度)")
    
    while True:
        try:
            quat_input = input("\n请输入 x y z w (用空格分隔): ").strip()
            if not quat_input:
                print("❌ 输入不能为空")
                continue
            
            values = quat_input.split()
            if len(values) != 4:
                print(f"❌ 需要输入4个值，你输入了 {len(values)} 个")
                continue
            
            qx, qy, qz, qw = map(float, values)
            break
            
        except ValueError:
            print("❌ 无效输入，请输入数字")
        except KeyboardInterrupt:
            print("\n\n👋 Bye!")
            sys.exit(0)
    
    # 归一化
    qx, qy, qz, qw = normalize_quaternion(qx, qy, qz, qw)
    
    # 选择输出单位
    print("\n选择输出角度单位:")
    print("  1. 度 (degrees)")
    print("  2. 弧度 (radians)")
    
    while True:
        try:
            unit_choice = input("请输入选择 (1/2, 默认1): ").strip() or "1"
            if unit_choice in ["1", "2"]:
                break
            print("❌ 无效输入，请输入 1 或 2")
        except KeyboardInterrupt:
            print("\n\n👋 Bye!")
            sys.exit(0)
    
    use_degrees = (unit_choice == "1")
    
    # 执行转换
    if SCIPY_OK:
        r = R.from_quat([qx, qy, qz, qw])
        roll_rad, pitch_rad, yaw_rad = r.as_euler('xyz', degrees=False)
    else:
        roll_rad, pitch_rad, yaw_rad = manual_quat_to_euler(qx, qy, qz, qw)
    
    # 转换为度（如果需要）
    if use_degrees:
        roll = np.degrees(roll_rad)
        pitch = np.degrees(pitch_rad)
        yaw = np.degrees(yaw_rad)
        unit_name = "度"
    else:
        roll, pitch, yaw = roll_rad, pitch_rad, yaw_rad
        unit_name = "弧度"
    
    # 输出结果
    print("\n" + "="*70)
    print("✅ 转换结果:")
    print("="*70)
    print(f"\n输入四元数 (归一化后):")
    print(f"  x: {qx:.6f}")
    print(f"  y: {qy:.6f}")
    print(f"  z: {qz:.6f}")
    print(f"  w: {qw:.6f}")
    
    # 验证归一化
    norm = np.sqrt(qx**2 + qy**2 + qz**2 + qw**2)
    print(f"\n✓ 四元数范数: {norm:.9f} (应该 ≈ 1.0)")
    
    print(f"\n欧拉角 ({unit_name}):")
    print(f"  Roll  (X轴): {roll:.6f}")
    print(f"  Pitch (Y轴): {pitch:.6f}")
    print(f"  Yaw   (Z轴): {yaw:.6f}")
    
    if use_degrees:
        print(f"\n欧拉角 (弧度):")
        print(f"  Roll:  {roll_rad:.6f}")
        print(f"  Pitch: {pitch_rad:.6f}")
        print(f"  Yaw:   {yaw_rad:.6f}")
    
    print()

def main():
    """主函数"""
    print("\n" + "="*70)
    print("🔄 旋转格式转换工具")
    print("="*70)
    print("\nRotation Converter Tool")
    print("欧拉角 (Roll, Pitch, Yaw) ↔ 四元数 (x, y, z, w)")
    
    while True:
        print("\n" + "-"*70)
        print("请选择转换方向:")
        print("  1. 欧拉角 → 四元数")
        print("  2. 四元数 → 欧拉角")
        print("  3. 退出")
        print("-"*70)
        
        try:
            choice = input("请输入选择 (1/2/3): ").strip()
            
            if choice == "1":
                euler_to_quaternion()
            elif choice == "2":
                quaternion_to_euler()
            elif choice == "3":
                print("\n👋 Bye!")
                break
            else:
                print("❌ 无效选择，请输入 1, 2 或 3")
                
        except KeyboardInterrupt:
            print("\n\n👋 Bye!")
            break
        except Exception as e:
            print(f"\n❌ 错误: {e}")
            print("请重试")

if __name__ == "__main__":
    main()
