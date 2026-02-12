"""
g1_strategy.utils.pose_ops
===========================

Pose 操作工具模块

根据架构设计文档定义:
- listSys(Pose): Pose 对称变换 (绕末端 Z 轴旋转 180°)
- offsetPose(Pose, h_offset): 抓放点 offset (沿接近方向平移)

文档参考: 高层-任务决策层g1_strategy_task.md V1.6 B.1, B.2
"""

from geometry_msgs.msg import Pose, PoseStamped, Point, Quaternion
from typing import Optional, Tuple
import numpy as np

# 尝试导入 scipy，如果失败则使用内置实现
try:
    from scipy.spatial.transform import Rotation as R
    HAS_SCIPY = True
except ImportError:
    HAS_SCIPY = False


def _quaternion_multiply(q1: np.ndarray, q2: np.ndarray) -> np.ndarray:
    """四元数乘法 (不依赖 scipy 的备用实现)
    
    q 格式: [x, y, z, w]
    """
    x1, y1, z1, w1 = q1
    x2, y2, z2, w2 = q2
    return np.array([
        w1*x2 + x1*w2 + y1*z2 - z1*y2,
        w1*y2 - x1*z2 + y1*w2 + z1*x2,
        w1*z2 + x1*y2 - y1*x2 + z1*w2,
        w1*w2 - x1*x2 - y1*y2 - z1*z2
    ])


def _quaternion_rotate_z_180() -> np.ndarray:
    """生成绕 Z 轴旋转 180° 的四元数 [x, y, z, w]"""
    # 绕 Z 轴旋转 180°: [0, 0, sin(90°), cos(90°)] = [0, 0, 1, 0]
    return np.array([0.0, 0.0, 1.0, 0.0])


def listSys(pose: Pose) -> Pose:
    """
    Pose 对称变换 (绕末端执行器 Z 轴旋转 180°)
    
    根据文档 B.1:
    - 在物体坐标系内进行旋转 (Local/Intrinsic rotation)
    - 基于当前末端执行器的 Z 轴进行自旋
    - 对称 pose 的 confidence 继承原始 pose
    
    Args:
        pose: 输入姿态 (geometry_msgs/Pose)
        
    Returns:
        对称后的姿态 (geometry_msgs/Pose)
    """
    # 提取原始四元数 [x, y, z, w]
    q_orig = np.array([
        pose.orientation.x,
        pose.orientation.y,
        pose.orientation.z,
        pose.orientation.w
    ])
    
    if HAS_SCIPY:
        # 使用 scipy 进行旋转
        r_orig = R.from_quat(q_orig)  # scipy 格式: [x, y, z, w]
        r_180_z = R.from_euler('z', 180, degrees=True)
        # Intrinsic rotation: r_new = r_orig * r_180_z
        r_new = r_orig * r_180_z
        q_new = r_new.as_quat()  # [x, y, z, w]
    else:
        # 备用实现: 直接四元数乘法
        q_180_z = _quaternion_rotate_z_180()
        # Local rotation: q_new = q_orig * q_rot
        q_new = _quaternion_multiply(q_orig, q_180_z)
    
    # 规范化四元数
    q_new = q_new / np.linalg.norm(q_new)
    
    # 构造新 Pose (position 保持不变)
    sym_pose = Pose()
    sym_pose.position = pose.position
    sym_pose.orientation.x = float(q_new[0])
    sym_pose.orientation.y = float(q_new[1])
    sym_pose.orientation.z = float(q_new[2])
    sym_pose.orientation.w = float(q_new[3])
    
    return sym_pose


def listSys_stamped(pose_stamped: PoseStamped) -> PoseStamped:
    """
    PoseStamped 的对称变换
    
    Args:
        pose_stamped: 输入姿态 (带 header)
        
    Returns:
        对称后的姿态 (header 继承原始)
    """
    sym_pose_stamped = PoseStamped()
    sym_pose_stamped.header = pose_stamped.header
    sym_pose_stamped.pose = listSys(pose_stamped.pose)
    return sym_pose_stamped


def offsetPose(pose: Pose, h_offset: float, direction: str = "z") -> Pose:
    """
    Pose 沿接近方向偏移
    
    根据文档 B.2:
    - 对 pose 在目标位姿进行平移
    - 默认沿末端执行器局部 Z 轴 (接近方向) 偏移
    
    Args:
        pose: 输入姿态
        h_offset: 偏移量 (米), 正值表示沿正方向
        direction: 偏移方向 "z" (默认), "x", "y"
        
    Returns:
        偏移后的姿态
    """
    # 提取四元数并计算局部坐标轴在世界坐标系中的方向
    q = np.array([
        pose.orientation.x,
        pose.orientation.y,
        pose.orientation.z,
        pose.orientation.w
    ])
    
    if HAS_SCIPY:
        rot = R.from_quat(q)
        rot_matrix = rot.as_matrix()
    else:
        # 备用实现: 四元数转旋转矩阵
        rot_matrix = _quaternion_to_matrix(q)
    
    # 选择偏移方向 (局部坐标轴)
    if direction == "x":
        offset_dir = rot_matrix[:, 0]  # 局部 X 轴
    elif direction == "y":
        offset_dir = rot_matrix[:, 1]  # 局部 Y 轴
    else:  # "z"
        offset_dir = rot_matrix[:, 2]  # 局部 Z 轴 (接近方向)
    
    # 计算偏移后的 position
    offset_vec = offset_dir * h_offset
    
    # 构造新 Pose
    offset_pose = Pose()
    offset_pose.position.x = pose.position.x + offset_vec[0]
    offset_pose.position.y = pose.position.y + offset_vec[1]
    offset_pose.position.z = pose.position.z + offset_vec[2]
    offset_pose.orientation = pose.orientation  # orientation 不变
    
    return offset_pose


def offsetPose_stamped(
    pose_stamped: PoseStamped,
    h_offset: float,
    direction: str = "z"
) -> PoseStamped:
    """
    PoseStamped 的偏移变换
    
    Args:
        pose_stamped: 输入姿态 (带 header)
        h_offset: 偏移量 (米)
        direction: 偏移方向
        
    Returns:
        偏移后的姿态 (header 继承原始)
    """
    offset_pose_stamped = PoseStamped()
    offset_pose_stamped.header = pose_stamped.header
    offset_pose_stamped.pose = offsetPose(pose_stamped.pose, h_offset, direction)
    return offset_pose_stamped


def _quaternion_to_matrix(q: np.ndarray) -> np.ndarray:
    """四元数转旋转矩阵 (备用实现)
    
    q 格式: [x, y, z, w]
    """
    x, y, z, w = q
    
    # 旋转矩阵
    return np.array([
        [1 - 2*(y*y + z*z), 2*(x*y - z*w),     2*(x*z + y*w)],
        [2*(x*y + z*w),     1 - 2*(x*x + z*z), 2*(y*z - x*w)],
        [2*(x*z - y*w),     2*(y*z + x*w),     1 - 2*(x*x + y*y)]
    ])


def transform_pose(
    pose: PoseStamped,
    target_frame: str,
    source_frame: Optional[str] = None
) -> PoseStamped:
    """
    坐标系变换 (预留接口)
    
    将 pose 从 source_frame 变换到 target_frame
    
    注意: 实际使用需要 tf2 buffer, 这里只是预留接口
    
    Args:
        pose: 输入姿态
        target_frame: 目标坐标系
        source_frame: 源坐标系 (默认使用 pose.header.frame_id)
        
    Returns:
        变换后的姿态
    """
    # TODO: 需要在节点中实现，传入 tf_buffer
    raise NotImplementedError(
        "transform_pose requires tf2 buffer. "
        "Use node.tf_buffer.transform() instead."
    )
