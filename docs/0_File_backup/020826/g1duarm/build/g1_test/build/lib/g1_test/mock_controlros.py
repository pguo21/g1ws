#!/usr/bin/env python3
"""
mock_controlros.py
==================

Mock Controlros Layer 测试节点

用于测试 Interface → Task → Executor 的数据流
无需真实机器人，模拟 Controlros 层的所有通讯

Mock 功能:
1. LeftArm/RightArm/DualArm Action Servers - 接收轨迹执行命令
2. /joint_states Topic Publisher - 发布关节状态
3. /arm_states Topic Publisher - 发布手臂状态
4. /set_gripper Service - Mock 夹爪控制
5. Back2GPState/Back2HomeState Services - Mock 回位服务

执行流程:
1. 收到 Action Goal 后等待 3 秒
2. 将轨迹最后一个点的 q 作为 q_current 发布到 /joint_states
3. 返回执行成功的 Result

使用方式:
    ros2 run g1_test mock_controlros
"""

import rclpy
from rclpy.node import Node
from rclpy.action import ActionServer, GoalResponse, CancelResponse
from rclpy.callback_groups import ReentrantCallbackGroup
from rclpy.executors import MultiThreadedExecutor

import time
import threading
from typing import List, Optional
from dataclasses import dataclass, field
from datetime import datetime

# ROS2 标准消息
from std_msgs.msg import Header, String
from std_srvs.srv import SetBool
from sensor_msgs.msg import JointState
from builtin_interfaces.msg import Duration

# g1_interfaces 消息
from g1_interfaces.action import LeftArm, RightArm, DualArm
from g1_interfaces.msg import (
    ActionInfo, ActionComp,
    TrajData, TrajPoint, TrajStatus,
    ExecuteStatus, ErrMsg, ArmStates, ArmStatus,
    ObjectInfo, ObjectClass, JointQuantity
)
from g1_interfaces.srv import Back2GPState, Back2HomeState

import os
import yaml
import logging
from typing import NamedTuple
from ament_index_python.packages import get_package_share_directory, PackageNotFoundError

# 定义日志记录器
logger = logging.getLogger(__name__)


# ============================================================================
# 常量定义
# ============================================================================

# 左臂关节名称 (7DOF) - ROS topic 用
LEFT_ARM_JOINTS = [
    "left_shoulder_pitch_joint",
    "left_shoulder_roll_joint",
    "left_shoulder_yaw_joint",
    "left_elbow_joint",
    "left_wrist_roll_joint",
    "left_wrist_pitch_joint",
    "left_wrist_yaw_joint"
]

# 右臂关节名称 (7DOF) - ROS topic 用
RIGHT_ARM_JOINTS = [
    "right_shoulder_pitch_joint",
    "right_shoulder_roll_joint",
    "right_shoulder_yaw_joint",
    "right_elbow_joint",
    "right_wrist_roll_joint",
    "right_wrist_pitch_joint",
    "right_wrist_yaw_joint"
]

# 全部手臂关节名称 (14DOF)
ALL_ARM_JOINTS = LEFT_ARM_JOINTS + RIGHT_ARM_JOINTS

# YAML 配置中的电机名称映射 (motor_id -> yaml_key)
# Physical Meaning: 7DOF Arm (Pitch, Roll, Yaw, Elbow, Roll, Pitch, Yaw)
LEFT_MOTOR_NAMES = [
    'motor_15_left_shoulder_pitch', 'motor_16_left_shoulder_roll', 'motor_17_left_shoulder_yaw',
    'motor_18_left_elbow',
    'motor_19_left_wrist_roll', 'motor_20_left_wrist_pitch', 'motor_21_left_wrist_yaw'
]

RIGHT_MOTOR_NAMES = [
    'motor_22_right_shoulder_pitch', 'motor_23_right_shoulder_roll', 'motor_24_right_shoulder_yaw',
    'motor_25_right_elbow',
    'motor_26_right_wrist_roll', 'motor_27_right_wrist_pitch', 'motor_28_right_wrist_yaw'
]


# 使用 NamedTuple 增强返回值的可读性
class G1DualArmConfig(NamedTuple):
    """G1 双臂关节配置"""
    left_joints: List[float]
    right_joints: List[float]


def load_g1_home_configuration(
    package_name: str = 'g1_motion', 
    config_file: str = 'g1_joint_config.yaml'
) -> G1DualArmConfig:
    """
    加载 G1 机器人的初始姿态配置 (GP_State_HC)。
    
    原则：
    1. 仅从 install/share 目录读取，确保环境一致性。
    2. 如果文件缺失或解析失败，显式抛出异常，禁止静默失败。
    
    Note:
        开发时使用 `colcon build --symlink-install` 可避免每次修改 YAML 都需要重新编译。
    
    Args:
        package_name: ROS 2 包名
        config_file: 配置文件名
        
    Returns:
        G1DualArmConfig: 包含左右臂关节角度的具名元组
        
    Raises:
        FileNotFoundError: 配置文件未找到
        KeyError: YAML 格式不符合预期
        PackageNotFoundError: ROS 包未找到
    """
    
    # 1. 获取标准路径 (Standard Path Resolution)
    # 不再尝试读取硬编码路径，确保移植性
    try:
        share_dir = get_package_share_directory(package_name)
    except PackageNotFoundError:
        logger.error(f"ROS Package '{package_name}' not found. Did you source setup.bash?")
        raise

    yaml_path = os.path.join(share_dir, 'config', config_file)
    
    # 2. 存在性检查 (Existence Check)
    if not os.path.exists(yaml_path):
        error_msg = f"Configuration file not found at: {yaml_path}"
        logger.error(error_msg)
        raise FileNotFoundError(error_msg)

    # 3. 安全加载 (Safe Loading)
    try:
        with open(yaml_path, 'r') as f:
            config = yaml.safe_load(f)
    except yaml.YAMLError as e:
        logger.error(f"Failed to parse YAML file: {e}")
        raise

    # 4. 数据验证 (Data Validation)
    if config is None or 'GP_State_HC' not in config:
        error_msg = "Key 'GP_State_HC' missing in config file. Aborting to prevent unsafe zero-initialization."
        logger.error(error_msg)
        raise KeyError(error_msg)
    
    gp_hc = config['GP_State_HC']['joints']
    
    # 5. 映射与提取 (Mapping and Extraction)
    try:
        # 使用列表推导式提取，缺失 key 时使用 0.0 作为 fallback
        # 如果需要严格模式，可改为 gp_hc[name] 直接抛出 KeyError
        left_joints = [float(gp_hc.get(name, 0.0)) for name in LEFT_MOTOR_NAMES]
        right_joints = [float(gp_hc.get(name, 0.0)) for name in RIGHT_MOTOR_NAMES]
    except ValueError as e:
        logger.error(f"Non-numeric value found in joint config: {e}")
        raise

    logger.info(f"Successfully loaded G1 home configuration from {yaml_path}")
    return G1DualArmConfig(left_joints=left_joints, right_joints=right_joints)


# 从 yaml 加载初始关节位置 (GP_State_HC)
# 注意：在正式 Node 中应在 __init__ 或 on_configure 中调用，而非模块级别
_home_config = load_g1_home_configuration()
DEFAULT_LEFT_JOINTS = list(_home_config.left_joints)
DEFAULT_RIGHT_JOINTS = list(_home_config.right_joints)

# 执行延迟 (秒)
EXECUTION_DELAY = 3.0


# ============================================================================
# 数据记录
# ============================================================================

@dataclass
class ExecutionRecord:
    """执行记录"""
    timestamp: str
    action_type: str  # "LeftArm" / "RightArm" / "DualArm"
    arm: str
    scene_id: int
    stage_id: int
    op_id: int
    traj_points_count: int
    execution_time: float
    success: bool
    q_final: List[float] = field(default_factory=list)


class MockControlros(Node):
    """
    Mock Controlros 节点
    
    模拟真实 g1_motion_controlros 的所有 ROS 接口
    """
    
    def __init__(self):
        super().__init__("mock_controlros")
        
        self._callback_group = ReentrantCallbackGroup()
        
        # ====================================================================
        # 状态变量
        # ====================================================================
        self._q_current_left: List[float] = DEFAULT_LEFT_JOINTS.copy()
        self._q_current_right: List[float] = DEFAULT_RIGHT_JOINTS.copy()
        self._left_arm_busy: bool = False
        self._right_arm_busy: bool = False
        self._gripper_left_open: bool = True
        self._gripper_right_open: bool = True
        
        # 执行记录
        self._execution_records: List[ExecutionRecord] = []
        self._lock = threading.Lock()
        
        # ====================================================================
        # Publishers
        # ====================================================================
        
        # /joint_states - 关节状态
        self._joint_states_pub = self.create_publisher(
            JointState, '/joint_states', 10
        )
        
        # /arm_states - 手臂状态
        self._arm_states_pub = self.create_publisher(
            ArmStates, '/arm_states', 10
        )
        
        # 定时发布 (20Hz)
        self._pub_timer = self.create_timer(
            0.05, self._publish_states, callback_group=self._callback_group
        )
        
        # ====================================================================
        # Action Servers
        # ====================================================================
        
        # LeftArm Action Server
        self._left_arm_server = ActionServer(
            self,
            LeftArm,
            '/left_arm_controller/execute',
            execute_callback=self._execute_left_arm,
            goal_callback=self._goal_callback,
            cancel_callback=self._cancel_callback,
            callback_group=self._callback_group
        )
        
        # RightArm Action Server
        self._right_arm_server = ActionServer(
            self,
            RightArm,
            '/right_arm_controller/execute',
            execute_callback=self._execute_right_arm,
            goal_callback=self._goal_callback,
            cancel_callback=self._cancel_callback,
            callback_group=self._callback_group
        )
        
        # DualArm Action Server
        self._dual_arm_server = ActionServer(
            self,
            DualArm,
            '/dual_arm_controller/execute',
            execute_callback=self._execute_dual_arm,
            goal_callback=self._goal_callback,
            cancel_callback=self._cancel_callback,
            callback_group=self._callback_group
        )
        
        # ====================================================================
        # Services
        # ====================================================================
        
        # /set_gripper - 夹爪控制
        self._gripper_service = self.create_service(
            SetBool, '/set_gripper',
            self._gripper_callback,
            callback_group=self._callback_group
        )
        
        # /back_to_gp_state - 回到 GP 位置
        self._back_to_gp_service = self.create_service(
            Back2GPState, '/back_to_gp_state',
            self._back_to_gp_callback,
            callback_group=self._callback_group
        )
        
        # /back_to_home_state - 回到 Home 位置
        self._back_to_home_service = self.create_service(
            Back2HomeState, '/back_to_home_state',
            self._back_to_home_callback,
            callback_group=self._callback_group
        )
        
        self.get_logger().info("=" * 60)
        self.get_logger().info("  Mock Controlros Node Started")
        self.get_logger().info("=" * 60)
        self.get_logger().info("  Action Servers:")
        self.get_logger().info("    - /left_arm_controller/execute")
        self.get_logger().info("    - /right_arm_controller/execute")
        self.get_logger().info("    - /dual_arm_controller/execute")
        self.get_logger().info("  Services:")
        self.get_logger().info("    - /set_gripper")
        self.get_logger().info("    - /back_to_gp_state")
        self.get_logger().info("    - /back_to_home_state")
        self.get_logger().info("  Publishers:")
        self.get_logger().info("    - /joint_states (20Hz)")
        self.get_logger().info("    - /arm_states (20Hz)")
        self.get_logger().info("=" * 60)
    
    # ========================================================================
    # State Publishers
    # ========================================================================
    
    def _publish_states(self):
        """定时发布关节状态和手臂状态"""
        now = self.get_clock().now().to_msg()
        
        # 1. 发布 /joint_states
        joint_state = JointState()
        joint_state.header.stamp = now
        joint_state.header.frame_id = "torso_link"
        joint_state.name = ALL_ARM_JOINTS
        joint_state.position = self._q_current_left + self._q_current_right
        joint_state.velocity = [0.0] * 14
        joint_state.effort = [0.0] * 14
        self._joint_states_pub.publish(joint_state)
        
        # 2. 发布 /arm_states
        arm_states = ArmStates()
        arm_states.header.stamp = now
        arm_states.header.frame_id = "torso_link"
        arm_states.arm_model = "G1_DuArm"
        arm_states.arm_status = ArmStatus()
        arm_states.arm_status.left = "Busy" if self._left_arm_busy else "Ready"
        arm_states.arm_status.right = "Busy" if self._right_arm_busy else "Ready"
        self._arm_states_pub.publish(arm_states)
    
    # ========================================================================
    # Action Callbacks
    # ========================================================================
    
    def _goal_callback(self, goal_request):
        """Accept all goals"""
        self.get_logger().info("[Action] Goal received, accepting...")
        return GoalResponse.ACCEPT
    
    def _cancel_callback(self, goal_handle):
        """Accept all cancellations"""
        self.get_logger().info("[Action] Cancel requested, accepting...")
        return CancelResponse.ACCEPT
    
    async def _execute_left_arm(self, goal_handle):
        """执行 LeftArm Action"""
        self.get_logger().info("=" * 50)
        self.get_logger().info("[LeftArm] Executing...")
        
        goal = goal_handle.request
        self._left_arm_busy = True
        
        # 记录信息
        scene_id = goal.action_info.scene_id
        stage_id = goal.action_info.stage_id
        op_id = goal.action_info.op_id
        traj_points = goal.traj_data.points
        
        self.get_logger().info(f"  scene_id={scene_id}, stage_id={stage_id}, op_id={op_id}")
        self.get_logger().info(f"  traj_points_count={len(traj_points)}")
        self.get_logger().info(f"  action_type={goal.action_comp.type}, stage={goal.action_comp.stage}")
        
        # 发送 Feedback
        feedback = LeftArm.Feedback()
        feedback.header.stamp = self.get_clock().now().to_msg()
        feedback.action_info = goal.action_info
        feedback.action_comp = goal.action_comp
        feedback.traj_status = TrajStatus()
        goal_handle.publish_feedback(feedback)
        
        # 等待执行时间
        self.get_logger().info(f"  Waiting {EXECUTION_DELAY} seconds...")
        start_time = time.time()
        await self._async_sleep(EXECUTION_DELAY)
        execution_time = time.time() - start_time
        
        # 更新 q_current (使用轨迹最后一个点)
        q_final = []
        if len(traj_points) > 0:
            last_point = traj_points[-1]
            if len(last_point.positions) >= 7:
                q_final = list(last_point.positions[:7])
                self._q_current_left = q_final
                self.get_logger().info(f"  Updated q_current_left: {[f'{q:.3f}' for q in q_final]}")
        
        # 记录执行
        self._add_record("LeftArm", "LEFT", goal.action_info, len(traj_points), execution_time, True, q_final)
        
        self._left_arm_busy = False
        
        # 构建 Result
        result = LeftArm.Result()
        result.header.stamp = self.get_clock().now().to_msg()
        result.action_info = goal.action_info
        result.action_comp = goal.action_comp
        result.execute_status = self._create_execute_status(True, "LeftArm execution completed")
        
        goal_handle.succeed()
        self.get_logger().info("[LeftArm] Completed successfully")
        self.get_logger().info("=" * 50)
        
        return result
    
    async def _execute_right_arm(self, goal_handle):
        """执行 RightArm Action"""
        self.get_logger().info("=" * 50)
        self.get_logger().info("[RightArm] Executing...")
        
        goal = goal_handle.request
        self._right_arm_busy = True
        
        # 记录信息
        scene_id = goal.action_info.scene_id
        stage_id = goal.action_info.stage_id
        op_id = goal.action_info.op_id
        traj_points = goal.traj_data.points
        
        self.get_logger().info(f"  scene_id={scene_id}, stage_id={stage_id}, op_id={op_id}")
        self.get_logger().info(f"  traj_points_count={len(traj_points)}")
        self.get_logger().info(f"  action_type={goal.action_comp.type}, stage={goal.action_comp.stage}")
        
        # 发送 Feedback
        feedback = RightArm.Feedback()
        feedback.header.stamp = self.get_clock().now().to_msg()
        feedback.action_info = goal.action_info
        feedback.action_comp = goal.action_comp
        feedback.traj_status = TrajStatus()
        goal_handle.publish_feedback(feedback)
        
        # 等待执行时间
        self.get_logger().info(f"  Waiting {EXECUTION_DELAY} seconds...")
        start_time = time.time()
        await self._async_sleep(EXECUTION_DELAY)
        execution_time = time.time() - start_time
        
        # 更新 q_current (使用轨迹最后一个点)
        q_final = []
        if len(traj_points) > 0:
            last_point = traj_points[-1]
            if len(last_point.positions) >= 7:
                q_final = list(last_point.positions[:7])
                self._q_current_right = q_final
                self.get_logger().info(f"  Updated q_current_right: {[f'{q:.3f}' for q in q_final]}")
        
        # 记录执行
        self._add_record("RightArm", "RIGHT", goal.action_info, len(traj_points), execution_time, True, q_final)
        
        self._right_arm_busy = False
        
        # 构建 Result
        result = RightArm.Result()
        result.header.stamp = self.get_clock().now().to_msg()
        result.action_info = goal.action_info
        result.action_comp = goal.action_comp
        result.execute_status = self._create_execute_status(True, "RightArm execution completed")
        
        goal_handle.succeed()
        self.get_logger().info("[RightArm] Completed successfully")
        self.get_logger().info("=" * 50)
        
        return result
    
    async def _execute_dual_arm(self, goal_handle):
        """执行 DualArm Action (14DOF 融合轨迹)"""
        self.get_logger().info("=" * 50)
        self.get_logger().info("[DualArm] Executing 14DOF trajectory...")
        
        goal = goal_handle.request
        self._left_arm_busy = True
        self._right_arm_busy = True
        
        # 记录信息
        scene_id_a = goal.action_info_a.scene_id
        stage_id_a = goal.action_info_a.stage_id
        op_id_a = goal.action_info_a.op_id
        scene_id_b = goal.action_info_b.scene_id
        stage_id_b = goal.action_info_b.stage_id
        op_id_b = goal.action_info_b.op_id
        traj_points = goal.traj_data.points
        
        self.get_logger().info(f"  Object A: scene_id={scene_id_a}, stage_id={stage_id_a}, op_id={op_id_a}")
        self.get_logger().info(f"  Object B: scene_id={scene_id_b}, stage_id={stage_id_b}, op_id={op_id_b}")
        self.get_logger().info(f"  traj_points_count={len(traj_points)}")
        self.get_logger().info(f"  action_type={goal.action_comp.type}, arm={goal.action_comp.arm}")
        
        # 发送 Feedback
        feedback = DualArm.Feedback()
        feedback.header.stamp = self.get_clock().now().to_msg()
        feedback.action_info_a = goal.action_info_a
        feedback.action_info_b = goal.action_info_b
        feedback.action_comp = goal.action_comp
        feedback.traj_status = TrajStatus()
        goal_handle.publish_feedback(feedback)
        
        # 等待执行时间
        self.get_logger().info(f"  Waiting {EXECUTION_DELAY} seconds...")
        start_time = time.time()
        await self._async_sleep(EXECUTION_DELAY)
        execution_time = time.time() - start_time
        
        # 更新 q_current (使用轨迹最后一个点，14DOF: 0-6 左臂, 7-13 右臂)
        q_final_left = []
        q_final_right = []
        if len(traj_points) > 0:
            last_point = traj_points[-1]
            if len(last_point.positions) >= 14:
                q_final_left = list(last_point.positions[:7])
                q_final_right = list(last_point.positions[7:14])
                self._q_current_left = q_final_left
                self._q_current_right = q_final_right
                self.get_logger().info(f"  Updated q_current_left: {[f'{q:.3f}' for q in q_final_left]}")
                self.get_logger().info(f"  Updated q_current_right: {[f'{q:.3f}' for q in q_final_right]}")
        
        # 记录执行 (分别记录左右臂)
        self._add_record("DualArm", "LEFT", goal.action_info_a, len(traj_points), execution_time, True, q_final_left)
        self._add_record("DualArm", "RIGHT", goal.action_info_b, len(traj_points), execution_time, True, q_final_right)
        
        self._left_arm_busy = False
        self._right_arm_busy = False
        
        # 构建 Result
        result = DualArm.Result()
        result.header.stamp = self.get_clock().now().to_msg()
        result.action_info_a = goal.action_info_a
        result.action_info_b = goal.action_info_b
        result.action_comp = goal.action_comp
        result.execute_status = self._create_execute_status(True, "DualArm 14DOF execution completed")
        
        goal_handle.succeed()
        self.get_logger().info("[DualArm] Completed successfully")
        self.get_logger().info("=" * 50)
        
        return result
    
    # ========================================================================
    # Service Callbacks
    # ========================================================================
    
    def _gripper_callback(self, request, response):
        """处理夹爪控制请求"""
        action = "OPEN" if request.data else "CLOSE"
        self.get_logger().info(f"[Gripper] {action} requested")
        
        # Mock: 简单设置状态
        self._gripper_left_open = request.data
        self._gripper_right_open = request.data
        
        # 模拟延迟
        time.sleep(0.5)
        
        response.success = True
        response.message = f"Gripper {action} completed"
        self.get_logger().info(f"[Gripper] {action} completed")
        
        return response
    
    def _back_to_gp_callback(self, request, response):
        """处理回到 GP 位置请求"""
        self.get_logger().info("[Back2GP] Request received")
        
        # Mock: 设置到 GP 位置 (这里简单使用默认位置)
        self._q_current_left = DEFAULT_LEFT_JOINTS.copy()
        self._q_current_right = DEFAULT_RIGHT_JOINTS.copy()
        
        # 模拟延迟
        time.sleep(1.0)
        
        response.success = True
        response.message = "Back to GP state completed"
        self.get_logger().info("[Back2GP] Completed")
        
        return response
    
    def _back_to_home_callback(self, request, response):
        """处理回到 Home 位置请求"""
        self.get_logger().info("[Back2Home] Request received")
        
        # Mock: 设置到 Home 位置
        self._q_current_left = DEFAULT_LEFT_JOINTS.copy()
        self._q_current_right = DEFAULT_RIGHT_JOINTS.copy()
        
        # 模拟延迟
        time.sleep(1.0)
        
        response.success = True
        response.message = "Back to Home state completed"
        self.get_logger().info("[Back2Home] Completed")
        
        return response
    
    # ========================================================================
    # Helper Methods
    # ========================================================================
    
    async def _async_sleep(self, seconds: float):
        """异步等待 (使用 time.sleep 兼容 ROS2 action callback)"""
        import time
        time.sleep(seconds)
    
    def _create_execute_status(self, success: bool, info: str) -> ExecuteStatus:
        """创建 ExecuteStatus 消息"""
        status = ExecuteStatus()
        status.success = success
        status.info = info
        status.current_phase = ExecuteStatus.PHASE_COMPLETE if success else ExecuteStatus.PHASE_IDLE
        status.time_use = EXECUTION_DELAY
        status.retryable = "none"
        
        # 设置空的 ObjectInfo
        status.object_info = ObjectInfo()
        status.object_info.object_id = 0
        status.object_info.object_class = ObjectClass()
        
        # 设置空的 ErrMsg
        status.err = ErrMsg()
        status.err.err_code = 0
        status.err.err_msg = ""
        
        # 设置 ArmStates
        status.arm_states = ArmStates()
        status.arm_states.header.stamp = self.get_clock().now().to_msg()
        status.arm_states.arm_model = "G1_DuArm"
        status.arm_states.arm_status = ArmStatus()
        status.arm_states.arm_status.left = "Ready"
        status.arm_states.arm_status.right = "Ready"
        
        return status
    
    def _add_record(self, action_type: str, arm: str, action_info: ActionInfo,
                    traj_count: int, exec_time: float, success: bool, q_final: List[float]):
        """添加执行记录"""
        with self._lock:
            record = ExecutionRecord(
                timestamp=datetime.now().strftime("%Y-%m-%d %H:%M:%S.%f"),
                action_type=action_type,
                arm=arm,
                scene_id=action_info.scene_id,
                stage_id=action_info.stage_id,
                op_id=action_info.op_id,
                traj_points_count=traj_count,
                execution_time=exec_time,
                success=success,
                q_final=q_final
            )
            self._execution_records.append(record)
    
    def get_records(self) -> List[ExecutionRecord]:
        """获取所有执行记录"""
        with self._lock:
            return self._execution_records.copy()
    
    def print_summary(self):
        """打印执行摘要"""
        records = self.get_records()
        self.get_logger().info("=" * 60)
        self.get_logger().info("  Mock Controlros Execution Summary")
        self.get_logger().info("=" * 60)
        self.get_logger().info(f"  Total executions: {len(records)}")
        
        for i, r in enumerate(records):
            self.get_logger().info(f"  [{i+1}] {r.action_type} ({r.arm}): "
                                   f"scene={r.scene_id}, stage={r.stage_id}, op={r.op_id}, "
                                   f"points={r.traj_points_count}, time={r.execution_time:.2f}s, "
                                   f"success={r.success}")
        
        self.get_logger().info("=" * 60)


def main(args=None):
    rclpy.init(args=args)
    
    node = MockControlros()
    
    # 使用多线程执行器
    executor = MultiThreadedExecutor(num_threads=4)
    executor.add_node(node)
    
    try:
        executor.spin()
    except KeyboardInterrupt:
        node.get_logger().info("Shutting down...")
        node.print_summary()
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == "__main__":
    main()
