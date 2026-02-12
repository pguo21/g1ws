/******************************************************************************
 * G1 Motion Control ROS - 双模式控制节点
 *   1.1 - 添加模式切换统一入口和状态机
 *   1.2 - 实现HC输出裁剪层（MotorCommand29 → HcUpperCmd）
 *   1.3 - 明确LP使用边界（HC只读upper subset）
 *   2.3 - 分离控制频率(2ms)和发布频率(LC:2ms/HC:2ms)
 *   
 * 参考：
 *   - g1_motion_controlros.pdf（状态机设计）
 *   - xr_teleoperate/robot_arm.py（话题选择）
 *   - g1_arm_sdk_dds_example.cpp（HC_Mode 权重实现）
 *****************************************************************************/

#include "g1_motion/control/g1_motion_controlros.hpp"
#include "motor_crc_hg.h"
#include <algorithm>
#include <cmath>
#include <optional>
#include <vector>

using namespace std::chrono_literals;
using namespace g1_control;

// ============================================================================
// 全局常量定义
// ============================================================================
const std::array<MotorType, G1_NUM_MOTOR> g1_control::G1MotorType{
    // clang-format off
    GEARBOX_M, GEARBOX_M, GEARBOX_M, GEARBOX_L, GEARBOX_S, GEARBOX_S,
    GEARBOX_M, GEARBOX_M, GEARBOX_M, GEARBOX_L, GEARBOX_S, GEARBOX_S,
    GEARBOX_M, GEARBOX_S, GEARBOX_S,
    GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S,
    GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S
    // clang-format on
};

// ============================================================================
// PDF 1.2：HC输出裁剪层（MotorCommand29 → HcUpperCmd → LowCmd）
// 参考：g1_arm_sdk_dds_example.cpp - HC模式不需要设置mode, mode_pr, mode_machine
// ============================================================================
void G1MotionControlRos::BuildHcUpperCommand(
    unitree_hg::msg::LowCmd& cmd,
    const MotorCommand& mc) {
  
  // HC模式：不设置 mode_pr 和 mode_machine（SDK示例不设置这些）
  // cmd.mode_pr = 0;
  // cmd.mode_machine = mode_machine_;
  
  // 仅填充arm joints（SDK示例方式：只设置 q, dq, kp, kd, tau，不设置 mode）
  for (int idx : HC_ARM_JOINTS) {
    cmd.motor_cmd[idx].q = mc.q_target[idx];
    cmd.motor_cmd[idx].dq = mc.dq_target[idx];
    cmd.motor_cmd[idx].kp = mc.kp[idx];
    cmd.motor_cmd[idx].kd = mc.kd[idx];
    cmd.motor_cmd[idx].tau = mc.tau_ff[idx];
  }

  // 腰部关节增加阻尼
  for (int idx : WAIST_JOINTS) {
    cmd.motor_cmd[idx].q = 0.0f;
    cmd.motor_cmd[idx].dq = 0.0f;
    cmd.motor_cmd[idx].kp = 0.0f;
    cmd.motor_cmd[idx].kd = 6.0f; // 给予一定阻尼
    cmd.motor_cmd[idx].tau = 0.0f;
  }

  
  // 填充weight gate（SDK示例：NOT_USED_JOINT 的 q 字段）
  cmd.motor_cmd[WEIGHT_GATE_INDEX].q = hc_weight_;
  
  // Debug: 每秒打印一次实际发送的指令
  static int build_cmd_counter = 0;
  if (++build_cmd_counter % 500 == 0) {
    RCLCPP_INFO(this->get_logger(), "[BuildHcCmd] motor[15]: mode=%d, q=%.4f, kp=%.1f, kd=%.1f, weight_gate[%d].q=%.2f",
                cmd.motor_cmd[15].mode, cmd.motor_cmd[15].q, cmd.motor_cmd[15].kp, cmd.motor_cmd[15].kd,
                WEIGHT_GATE_INDEX, cmd.motor_cmd[WEIGHT_GATE_INDEX].q);
  }
}

void G1MotionControlRos::BuildLcFullBodyCommand(
    unitree_hg::msg::LowCmd& cmd,
    const MotorCommand& mc) {
  
  // 设置 mode_pr 和 mode_machine（参考 teleop robot_arm.py）
  cmd.mode_pr = 0;
  cmd.mode_machine = mode_machine_;
  
  // LC模式：填充全身29个关节
  for (int i = 0; i < G1_NUM_MOTOR; ++i) {
    cmd.motor_cmd[i].mode = 0x01;  // Servo mode
    cmd.motor_cmd[i].q = mc.q_target[i];
    cmd.motor_cmd[i].dq = mc.dq_target[i];
    cmd.motor_cmd[i].kp = mc.kp[i];
    cmd.motor_cmd[i].kd = mc.kd[i];
    cmd.motor_cmd[i].tau = mc.tau_ff[i];
  }
}

// ============================================================================
// 辅助函数实现
// ============================================================================
uint32_t g1_control::Crc32Core(const uint32_t *ptr, uint32_t len) {
  uint32_t xbit = 0;
  uint32_t data = 0;
  uint32_t CRC32 = 0xFFFFFFFF;
  const uint32_t dwPolynomial = 0x04c11db7;
  for (uint32_t i = 0; i < len; i++) {
    xbit = 1 << 31;
    data = ptr[i];
    for (uint32_t bits = 0; bits < 32; bits++) {
      if ((CRC32 & 0x80000000) != 0U) {
        CRC32 <<= 1;
        CRC32 ^= dwPolynomial;
      } else {
        CRC32 <<= 1;
      }
      if ((data & xbit) != 0U) {
        CRC32 ^= dwPolynomial;
      }
      xbit >>= 1;
    }
  }
  return CRC32;
}

float g1_control::GetMotorKp(MotorType type) {
  switch (type) {
    case GEARBOX_S:
    case GEARBOX_M:
      return 40.0f;
    case GEARBOX_L:
      return 100.0f;
    default:
      return 40.0f;
  }
}

float g1_control::GetMotorKd(MotorType type) {
  switch (type) {
    case GEARBOX_S:
    case GEARBOX_M:
    case GEARBOX_L:
      return 1.0f;
    default:
      return 1.0f;
  }
}

// ============================================================================
// Debug Helpers
// ============================================================================
std::string G1MotionControlRos::GetStateString() {
  std::stringstream ss;
  ss << (control_mode_ == LC_MODE ? "LC" : "HC") << "|";
  if (robot_state_ == HOME_STATE) {
    ss << "HOME";
  } else {
    ss << "GP:";
    switch(gp_sub_state_) {
      case GP_TRANSITION: ss << "TRANSITION"; break;
      case GP_HOLD: ss << "HOLD"; break;
      case GP_PLANEXE: ss << "PLANEXE"; break;
    }
  }
  return ss.str();
}

void G1MotionControlRos::PublishDebugJoints(
    rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr pub,
    const std::array<float, G1_NUM_MOTOR>& joints) {
  if (!pub) return;
  sensor_msgs::msg::JointState msg;
  msg.header.stamp = this->now();
  msg.header.frame_id = GetStateString();
  msg.name = joint_names_;
  msg.position.resize(G1_NUM_MOTOR);
  for(size_t i=0; i<G1_NUM_MOTOR; ++i) {
    msg.position[i] = joints[i];
  }
  pub->publish(msg);
}

void G1MotionControlRos::PublishDebugJoints(
    rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr pub,
    const std::vector<double>& joints) {
  if (!pub || joints.size() < G1_NUM_MOTOR) return;
  sensor_msgs::msg::JointState msg;
  msg.header.stamp = this->now();
  msg.header.frame_id = GetStateString();
  msg.name = joint_names_;
  msg.position.resize(G1_NUM_MOTOR);
  for(size_t i=0; i<G1_NUM_MOTOR; ++i) {
    msg.position[i] = static_cast<float>(joints[i]);
  }
  pub->publish(msg);
}

// ============================================================================
// 构造函数与初始化
// ============================================================================
G1MotionControlRos::G1MotionControlRos(const rclcpp::NodeOptions& options, std::string config_file_path)
  : Node("g1_motion_controlros", options),
      config_file_path_(config_file_path),
      control_mode_(LC_MODE),
      target_control_mode_(LC_MODE),
      mode_transition_state_(MODE_STABLE),
      robot_state_(HOME_STATE),  // LC默认HOME_STATE，HC在InitializationThread中设为GRASP_PLACE_STATE
      gp_sub_state_(GP_HOLD),
      last_trajectory_end_time_(this->now()) {
  
  // 0. 读取控制模式参数 (LC_MODE or HC_MODE)
  this->declare_parameter<std::string>("control_mode", "LC_MODE");
  std::string mode_str;
  this->get_parameter("control_mode", mode_str);
  
  if (mode_str == "HC_MODE") {
    control_mode_ = HC_MODE;
    target_control_mode_ = HC_MODE;
    RCLCPP_INFO(this->get_logger(), "Startup Mode: HC_MODE");
  } else {
    control_mode_ = LC_MODE;
    target_control_mode_ = LC_MODE;
    RCLCPP_INFO(this->get_logger(), "Startup Mode: LC_MODE");
  }

  // Precompute arm-joint membership for O(1) checks in control loops
  is_arm_joint_.fill(false);
  for (int idx : HC_ARM_JOINTS) {
    if (idx >= 0 && idx < G1_NUM_MOTOR) {
      is_arm_joint_[idx] = true;
    }
  }

  // 1. 加载配置
  LoadJointConfig();
  
  // 2. 初始化关节名称与电机索引映射（PDF 1.2：包含waist）
  // 注意：joint_names_ 必须有明确顺序（与 motor_idx 顺序对应），不能从 map 遍历
  joint_names_ = {
    // Left Leg (6 joints) - motor_idx 0-5
    "left_hip_pitch_joint", "left_hip_roll_joint", "left_hip_yaw_joint",
    "left_knee_joint", "left_ankle_pitch_joint", "left_ankle_roll_joint",
    // Right Leg (6 joints) - motor_idx 6-11
    "right_hip_pitch_joint", "right_hip_roll_joint", "right_hip_yaw_joint",
    "right_knee_joint", "right_ankle_pitch_joint", "right_ankle_roll_joint",
    // Waist (3 joints) - motor_idx 12-14
    "waist_yaw_joint", "waist_roll_joint", "waist_pitch_joint",
    // Left arm (7 joints) - motor_idx 15-21
    "left_shoulder_pitch_joint", "left_shoulder_roll_joint", "left_shoulder_yaw_joint",
    "left_elbow_joint", "left_wrist_roll_joint", "left_wrist_pitch_joint", "left_wrist_yaw_joint",
    // Right arm (7 joints) - motor_idx 22-28
    "right_shoulder_pitch_joint", "right_shoulder_roll_joint", "right_shoulder_yaw_joint",
    "right_elbow_joint", "right_wrist_roll_joint", "right_wrist_pitch_joint", "right_wrist_yaw_joint"
  };
  
  joint_to_motor_map_ = {
    // Left Leg (6 joints)
    {"left_hip_pitch_joint", 0},
    {"left_hip_roll_joint", 1},
    {"left_hip_yaw_joint", 2},
    {"left_knee_joint", 3},
    {"left_ankle_pitch_joint", 4},
    {"left_ankle_roll_joint", 5},
    // Right Leg (6 joints)
    {"right_hip_pitch_joint", 6},
    {"right_hip_roll_joint", 7},
    {"right_hip_yaw_joint", 8},
    {"right_knee_joint", 9},
    {"right_ankle_pitch_joint", 10},
    {"right_ankle_roll_joint", 11},
    // Waist (3 joints)
    {"waist_yaw_joint", WAIST_YAW},
    {"waist_roll_joint", WAIST_ROLL},
    {"waist_pitch_joint", WAIST_PITCH},
    // Left arm (7 joints)
    {"left_shoulder_pitch_joint", LEFT_SHOULDER_PITCH},
    {"left_shoulder_roll_joint", LEFT_SHOULDER_ROLL},
    {"left_shoulder_yaw_joint", LEFT_SHOULDER_YAW},
    {"left_elbow_joint", LEFT_ELBOW},
    {"left_wrist_roll_joint", LEFT_WRIST_ROLL},
    {"left_wrist_pitch_joint", LEFT_WRIST_PITCH},
    {"left_wrist_yaw_joint", LEFT_WRIST_YAW},
    // Right arm (7 joints)
    {"right_shoulder_pitch_joint", RIGHT_SHOULDER_PITCH},
    {"right_shoulder_roll_joint", RIGHT_SHOULDER_ROLL},
    {"right_shoulder_yaw_joint", RIGHT_SHOULDER_YAW},
    {"right_elbow_joint", RIGHT_ELBOW},
    {"right_wrist_roll_joint", RIGHT_WRIST_ROLL},
    {"right_wrist_pitch_joint", RIGHT_WRIST_PITCH},
    {"right_wrist_yaw_joint", RIGHT_WRIST_YAW}
  };
  
  // 3. 创建Publisher（统一publisher，模式切换时改变topic内容）
  rclcpp::QoS qos_pub(rclcpp::KeepLast(1));
  qos_pub.reliability(RMW_QOS_POLICY_RELIABILITY_BEST_EFFORT);
  
  std::string lowcmd_topic = (control_mode_ == LC_MODE) ? "/lowcmd" : "/arm_sdk";
  lowcmd_publisher_ = this->create_publisher<unitree_hg::msg::LowCmd>(
      lowcmd_topic, qos_pub);
  
  RCLCPP_INFO(this->get_logger(), "控制模式: %s, Topic: %s",
              control_mode_ == LC_MODE ? "LC_MODE" : "HC_MODE",
              lowcmd_topic.c_str());
  
  // 4. Subscriber - /lowstate uses RELIABLE QoS
  rclcpp::QoS qos_sub(rclcpp::KeepLast(1));
  qos_sub.reliability(RMW_QOS_POLICY_RELIABILITY_RELIABLE);
  
  lowstate_subscriber_ = this->create_subscription<unitree_hg::msg::LowState>(
      "/lowstate", qos_sub,
      std::bind(&G1MotionControlRos::LowStateHandler, this, std::placeholders::_1));
  
  // Publishers
  joint_state_publisher_ = this->create_publisher<sensor_msgs::msg::JointState>(
      "/joint_states", 10);
  
  locked_joint_state_publisher_ = this->create_publisher<sensor_msgs::msg::JointState>(
      "/locked_joint_states", 10);

  // Debug Publishers
  debug_transition_start_publisher_ = this->create_publisher<sensor_msgs::msg::JointState>(
      "/g1_debug/transition_start", 10);
  debug_q_ref_publisher_ = this->create_publisher<sensor_msgs::msg::JointState>(
      "/g1_debug/q_ref", 10);
  debug_final_cmd_publisher_ = this->create_publisher<sensor_msgs::msg::JointState>(
      "/g1_debug/final_cmd", 10);
  
  // 5. 定时器（PDF 2.3：分离控制和发布频率）
  // 控制循环：固定2ms
  control_timer_ = this->create_wall_timer(
      std::chrono::microseconds(static_cast<int64_t>(CONTROL_DT * 1e6)),
      std::bind(&G1MotionControlRos::TrajectoryControl, this));
  
  // 发布循环：LC=2ms, HC=20ms
  double publish_dt = (control_mode_ == HC_MODE) ? PUBLISH_DT_HC : PUBLISH_DT_LC;
  publish_timer_ = this->create_wall_timer(
      std::chrono::microseconds(static_cast<int64_t>(publish_dt * 1e6)),
      std::bind(&G1MotionControlRos::LowCommandPublisher, this));
  
  joint_state_timer_ = this->create_wall_timer(
      20ms,  // 50Hz
      std::bind(&G1MotionControlRos::PublishJointStates, this));
  
  // 发布 locked_joint_states (供 Executor 监控)
  locked_joint_state_timer_ = this->create_wall_timer(
      50ms,  // 20Hz
      std::bind(&G1MotionControlRos::PublishLockedJointStates, this));

    arm_states_publisher_ = this->create_publisher<g1_interfaces::msg::ArmStates>(
      "arm_states", 10);  // 修复: Arm_States_Pub -> arm_states (符合 ROS2 命名规范)
    arm_states_timer_ = this->create_wall_timer(
      50ms,
      std::bind(&G1MotionControlRos::PublishArmStates, this));
  
  // 6. Action Servers (g1_interfaces Actions)
  left_action_server_ = rclcpp_action::create_server<LeftArmAction>(
      this, "/left_arm_controller/execute",
      std::bind(&G1MotionControlRos::HandleLeftGoal, this, std::placeholders::_1, std::placeholders::_2),
      std::bind(&G1MotionControlRos::HandleLeftCancel, this, std::placeholders::_1),
      std::bind(&G1MotionControlRos::HandleLeftAccepted, this, std::placeholders::_1));
  
  right_action_server_ = rclcpp_action::create_server<RightArmAction>(
      this, "/right_arm_controller/execute",
      std::bind(&G1MotionControlRos::HandleRightGoal, this, std::placeholders::_1, std::placeholders::_2),
      std::bind(&G1MotionControlRos::HandleRightCancel, this, std::placeholders::_1),
      std::bind(&G1MotionControlRos::HandleRightAccepted, this, std::placeholders::_1));

  dual_arm_action_server_ = rclcpp_action::create_server<DualArmAction>(
      this, "/dual_arm_controller/execute",
      std::bind(&G1MotionControlRos::HandleDualArmGoal, this, std::placeholders::_1, std::placeholders::_2),
      std::bind(&G1MotionControlRos::HandleDualArmCancel, this, std::placeholders::_1),
      std::bind(&G1MotionControlRos::HandleDualArmAccepted, this, std::placeholders::_1));
  
  // 7. Services (使用 g1_interfaces::srv 类型，与 Task 层匹配)
  back_to_home_state_service_ = this->create_service<g1_interfaces::srv::Back2HomeState>(
      "back_to_home_state",
      std::bind(&G1MotionControlRos::Back2HomeStateCallback, this,
                std::placeholders::_1, std::placeholders::_2));
  
  back_to_gp_state_service_ = this->create_service<g1_interfaces::srv::Back2GPState>(
      "back_to_gp_state",
      std::bind(&G1MotionControlRos::Back2GPStateCallback, this,
                std::placeholders::_1, std::placeholders::_2));
  
  // 8. 初始化 G1 Motion Switch Client（仅 LC 模式需要，用于 ReleaseMode）
  // HC 模式不需要 MotionSwitchClient，直接通过 /arm_sdk topic 和 weight 控制
  if (control_mode_ == LC_MODE) {
    motion_switch_client_ = std::make_shared<unitree::robot::g1::MotionSwitchClient>(this);
    RCLCPP_INFO(this->get_logger(), "LC_MODE: MotionSwitchClient initialized");
  } else {
    motion_switch_client_ = nullptr;
    RCLCPP_INFO(this->get_logger(), "HC_MODE: MotionSwitchClient not needed");
  }
  
  // 9. 启动初始化线程
  init_thread_ = std::thread(&G1MotionControlRos::InitializationThread, this);
  // init_thread_.detach(); // REMOVED: Destructor handles join(), detach causes race condition
  
  RCLCPP_INFO(this->get_logger(), "G1 Motion Control Node started");
}

G1MotionControlRos::~G1MotionControlRos() {
  RCLCPP_INFO(this->get_logger(), "Shutting down G1 Motion Control Node...");
  
  if (init_thread_.joinable()) {
    init_thread_.join();
  }

  // 恢复权重 1 -> 0 的逻辑 (SDK DDS 风格)
  if (control_mode_ == HC_MODE && hc_weight_ > 0.0f) {
    RCLCPP_INFO(this->get_logger(), "Destructor: Ramping weight down 1.0 -> 0...");
    
    // 使用locked_positions_（目标位置）而不是actual位置
    // 这样可以避免在插值过程中被打断时，使用半路位置做weight ramp
    std::array<float, G1_NUM_MOTOR> hold_positions = locked_positions_;

    const double weight_ramp_duration = 2.0;
    const int weight_steps = static_cast<int>(weight_ramp_duration / CONTROL_DT);
    
    // 打印退出时保持的位置（目标位置）
    RCLCPP_INFO(this->get_logger(), "[Destructor] Hold positions (target) during weight ramp down:");
    for (int idx : HC_ARM_JOINTS) {
      RCLCPP_INFO(this->get_logger(), "  [%d] = %.4f", idx, hold_positions[idx]);
    }
    
    for (int step = 0; step <= weight_steps; ++step) {
      float weight = 1.0f - static_cast<float>(step) / weight_steps;
      
      unitree_hg::msg::LowCmd low_cmd;
      
      for (int idx : HC_ARM_JOINTS) {
        low_cmd.motor_cmd[idx].q = hold_positions[idx];
        low_cmd.motor_cmd[idx].dq = 0.0f;
        low_cmd.motor_cmd[idx].kp = 60.0f;
        low_cmd.motor_cmd[idx].kd = 1.5f;
        low_cmd.motor_cmd[idx].tau = 0.0f;
      }
      
      low_cmd.motor_cmd[WEIGHT_GATE_INDEX].q = weight;
      lowcmd_publisher_->publish(low_cmd);
      
      std::this_thread::sleep_for(std::chrono::microseconds(static_cast<int>(CONTROL_DT * 1e6)));
    }
    RCLCPP_INFO(this->get_logger(), "Destructor: Weight ramp down complete.");
  }
  
  RCLCPP_INFO(this->get_logger(), "Node destructor complete");
}

// ============================================================================
// 初始化线程
// ============================================================================
void G1MotionControlRos::InitializationThread() {
  std::this_thread::sleep_for(5s);
  
  // 第一步：获取当前电机状态（必须最先执行）
  auto motor_state = motor_state_buffer_.GetData();
  int retries = 0;
  while (!motor_state && retries < 50) {
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    motor_state = motor_state_buffer_.GetData();
    retries++;
  }

  if (!motor_state) {
    RCLCPP_ERROR(this->get_logger(), "[Init] Failed to get motor state after 5 seconds, initialization aborted!");
    return;
  }

  // 第二步：保存启动时的初始位置（无论HC/LC都保存）
  initial_arm_positions_ = motor_state->q_meas;
  RCLCPP_INFO(this->get_logger(), "[Init] Saved initial position: L_shoulder=%.4f, L_elbow=%.4f",
              initial_arm_positions_[15], initial_arm_positions_[18]);
  
  if (control_mode_ == LC_MODE) {
    // LC模式：释放高级控制
    RCLCPP_INFO(this->get_logger(), "LC_MODE: Calling ReleaseMode()");
    motion_switch_client_->ReleaseMode();
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    
    // LC模式初始化
    locked_positions_ = home_mode_positions_;
    q_ref_ = locked_positions_;
    robot_state_ = HOME_STATE;
    state_initialized_ = true;
    RCLCPP_INFO(this->get_logger(), "[Init] LC mode: Initial state set to HOME_STATE");
    
  } else if (control_mode_ == HC_MODE) {
    // HC模式：检查高级控制是否就绪
    RCLCPP_INFO(this->get_logger(), "HC_MODE: Checking high-level control...");
    
    if (!CheckHighLevelRunning()) {
      RCLCPP_ERROR(this->get_logger(), "High-level control not ready!");
      return;
    }
    RCLCPP_INFO(this->get_logger(), "High-level control ready");
    
    // HC模式第一步：权重渐变（直接从0.9开始，避免低层默认策略干扰）
    RCLCPP_INFO(this->get_logger(), "[Init] HC: Starting weight ramp 0.9->1 (sending initial position)...");
    
    // HC模式第一步：执行权重渐变 0→1（期间发送initial_arm_positions_保持当前位置）
    RCLCPP_INFO(this->get_logger(), "[Init] HC: Starting weight ramp 0->1 (sending initial position)...");
    hc_weight_ = 0.0f;
    
    // 权重渐变：1.5秒，使用2ms间隔
    const double weight_ramp_duration = 1.5;
    const int weight_steps = static_cast<int>(weight_ramp_duration / CONTROL_DT);
    
    // 打印 initial_arm_positions_ 的完整内容
    RCLCPP_INFO(this->get_logger(), "[Init] Initial arm positions (all 29 joints):");
    for (int i = 0; i < G1_NUM_MOTOR; ++i) {
      RCLCPP_INFO(this->get_logger(), "  [%d] = %.4f", i, initial_arm_positions_[i]);
    }
    
    for (int step = 0; step <= weight_steps; ++step) {
      hc_weight_ = static_cast<float>(step) / weight_steps;
      
      // 发送当前位置 + 权重
      unitree_hg::msg::LowCmd low_cmd;
      for (int idx : HC_ARM_JOINTS) {
        low_cmd.motor_cmd[idx].q = initial_arm_positions_[idx];
        low_cmd.motor_cmd[idx].dq = 0.0f;
        low_cmd.motor_cmd[idx].kp = 60.0f;
        low_cmd.motor_cmd[idx].kd = 1.5f;
        low_cmd.motor_cmd[idx].tau = 0.0f;
      }
      low_cmd.motor_cmd[WEIGHT_GATE_INDEX].q = hc_weight_;
      lowcmd_publisher_->publish(low_cmd);
      
      if (step % 125 == 0) {
        RCLCPP_INFO(this->get_logger(), "[Init] Weight ramp: %.2f", hc_weight_);
      }
      
      std::this_thread::sleep_for(std::chrono::microseconds(static_cast<int>(CONTROL_DT * 1e6)));
    }
    
    hc_weight_ = 1.0f;
    RCLCPP_INFO(this->get_logger(), "[Init] HC: Weight ramp complete (weight=1.0)");
    
    // 权重=1后，读取当前实际位置作为插值起点
    auto current_state = motor_state_buffer_.GetData();
    if (current_state) {
      transition_start_positions_.assign(current_state->q_meas.begin(), current_state->q_meas.end());
      q_ref_ = current_state->q_meas;
      RCLCPP_INFO(this->get_logger(), "[Init] After weight=1, current position: L_shoulder=%.4f, L_elbow=%.4f",
                  current_state->q_meas[15], current_state->q_meas[18]);
    } else {
      transition_start_positions_.assign(initial_arm_positions_.begin(), initial_arm_positions_.end());
      q_ref_ = initial_arm_positions_;
      RCLCPP_WARN(this->get_logger(), "[Init] Using initial_arm_positions_ as fallback");
    }
    
    // 设置目标姿态
    locked_positions_ = q_ref_;  // 先用当前值初始化
    for (int idx : HC_ARM_JOINTS) {
      locked_positions_[idx] = grasp_place_positions_[idx];
    }
    
    // 现在才设置state_initialized_，开始正常控制
    robot_state_ = GRASP_PLACE_STATE;
    gp_sub_state_ = GP_TRANSITION;
    gp_transition_start_time_ = this->now();
    state_initialized_ = true;
    
    RCLCPP_INFO(this->get_logger(), "[Init] HC mode: Starting GP_TRANSITION to target pose");
    
    float max_diff = 0.0f;
    for(int idx : HC_ARM_JOINTS) {
        max_diff = std::max(max_diff, static_cast<float>(std::abs(transition_start_positions_[idx] - locked_positions_[idx])));
    }
    RCLCPP_INFO(this->get_logger(), "[Init] Max distance to Ready Pose: %.4f rad", max_diff);

    RCLCPP_INFO(this->get_logger(), "[Init] Target: L_shoulder=%.4f, L_elbow=%.4f",
                locked_positions_[15], locked_positions_[18]);
  }
  
  RCLCPP_INFO(this->get_logger(), "Initialization complete");
}

void G1MotionControlRos::LoadJointConfig() {
  try {
    YAML::Node config = YAML::LoadFile(config_file_path_);
    
    // 按照motor索引顺序加载
    std::vector<std::string> motor_names = {
      "motor_0_left_hip_pitch", "motor_1_left_hip_roll", "motor_2_left_hip_yaw",
      "motor_3_left_knee", "motor_4_left_ankle_pitch", "motor_5_left_ankle_roll",
      "motor_6_right_hip_pitch", "motor_7_right_hip_roll", "motor_8_right_hip_yaw",
      "motor_9_right_knee", "motor_10_right_ankle_pitch", "motor_11_right_ankle_roll",
      "motor_12_waist_yaw", "motor_13_waist_roll", "motor_14_waist_pitch",
      "motor_15_left_shoulder_pitch", "motor_16_left_shoulder_roll", "motor_17_left_shoulder_yaw",
      "motor_18_left_elbow", "motor_19_left_wrist_roll", "motor_20_left_wrist_pitch", "motor_21_left_wrist_yaw",
      "motor_22_right_shoulder_pitch", "motor_23_right_shoulder_roll", "motor_24_right_shoulder_yaw",
      "motor_25_right_elbow", "motor_26_right_wrist_roll", "motor_27_right_wrist_pitch", "motor_28_right_wrist_yaw"
    };

    // 1. Load home_mode (LC Mode 使用: 29个关节)
    if (config["home_mode"] && config["home_mode"]["joints"]) {
      auto joints = config["home_mode"]["joints"];
      bool all_joints_loaded = true;
      
      for (size_t i = 0; i < G1_NUM_MOTOR && i < motor_names.size(); ++i) {
        if (joints[motor_names[i]]) {
          home_mode_positions_[i] = joints[motor_names[i]].as<float>();
        } else {
          RCLCPP_ERROR(this->get_logger(), "Missing joint in home_mode: %s", motor_names[i].c_str());
          all_joints_loaded = false;
        }
      }
      
      if (all_joints_loaded) {
        if (control_mode_ == LC_MODE) {
          RCLCPP_INFO(this->get_logger(), "Loaded home_mode (29 joints) from YAML");
        }
      } else {
        RCLCPP_ERROR(this->get_logger(), "home_mode incomplete! Some joints are missing.");
        throw std::runtime_error("Incomplete home_mode configuration in YAML");
      }
    } else {
      RCLCPP_ERROR(this->get_logger(), "No home_mode in YAML! Cannot initialize LC mode.");
      throw std::runtime_error("Missing home_mode configuration in YAML");
    }

    // 2. Load GP_State_LC (LC Mode 的 GRASP_PLACE_STATE: 29个关节)
    if (control_mode_ == LC_MODE) {
      if (config["GP_State_LC"] && config["GP_State_LC"]["joints"]) {
        auto joints = config["GP_State_LC"]["joints"];
        bool all_joints_loaded = true;
        
        for (size_t i = 0; i < G1_NUM_MOTOR && i < motor_names.size(); ++i) {
          if (joints[motor_names[i]]) {
            grasp_place_positions_[i] = joints[motor_names[i]].as<float>();
          } else {
            RCLCPP_ERROR(this->get_logger(), "Missing joint in GP_State_LC: %s", motor_names[i].c_str());
            all_joints_loaded = false;
          }
        }
        
        if (all_joints_loaded) {
          RCLCPP_INFO(this->get_logger(), "Loaded GP_State_LC (29 joints) from YAML");
        } else {
          RCLCPP_ERROR(this->get_logger(), "GP_State_LC incomplete! Some joints are missing.");
          throw std::runtime_error("Incomplete GP_State_LC configuration in YAML");
        }
      } else {
        RCLCPP_ERROR(this->get_logger(), "No GP_State_LC in YAML! Cannot initialize LC mode GRASP_PLACE_STATE.");
        throw std::runtime_error("Missing GP_State_LC configuration in YAML");
      }
    }

    // 3. Load GP_State_HC (HC Mode 的 GRASP_PLACE_STATE: 14个双臂关节)
    // 注意：这里只加载双臂关节，其他关节保持为0（将在初始化时从motor_state获取）
    if (control_mode_ == HC_MODE) {
      if (config["GP_State_HC"] && config["GP_State_HC"]["joints"]) {
        auto joints = config["GP_State_HC"]["joints"];
        bool all_arm_joints_loaded = true;
        
        // 只加载双臂关节（索引15-28）
        for (int idx : HC_ARM_JOINTS) {
          if (joints[motor_names[idx]]) {
            grasp_place_positions_[idx] = joints[motor_names[idx]].as<float>();
          } else {
            RCLCPP_ERROR(this->get_logger(), "Missing arm joint in GP_State_HC: %s", motor_names[idx].c_str());
            all_arm_joints_loaded = false;
          }
        }
        
        if (all_arm_joints_loaded) {
          RCLCPP_INFO(this->get_logger(), "Loaded GP_State_HC (14 arm joints) from YAML");
        } else {
          RCLCPP_ERROR(this->get_logger(), "GP_State_HC incomplete! Some arm joints are missing.");
          throw std::runtime_error("Incomplete GP_State_HC configuration in YAML");
        }
      } else {
        RCLCPP_ERROR(this->get_logger(), "No GP_State_HC in YAML! Cannot initialize HC mode.");
        throw std::runtime_error("Missing GP_State_HC configuration in YAML");
      }
    }

  } catch (const YAML::Exception& e) {
    RCLCPP_ERROR(this->get_logger(), "Failed to load YAML config: %s", e.what());
    throw std::runtime_error("YAML configuration loading failed");
  } catch (const std::runtime_error& e) {
    RCLCPP_ERROR(this->get_logger(), "Configuration error: %s", e.what());
    throw;
  }
}

// PDF 3.3：简化运控状态查询
bool G1MotionControlRos::CheckHighLevelRunning() {
  // HC模式：不使用MotionSwitchClient，假设高层运控已经在运行
  // （用户启动HC模式前应确保机器人处于高层运控状态）
  if (control_mode_ == HC_MODE) {
    is_high_level_running_ = true;
    return true;
  }
  
  // LC模式：使用MotionSwitchClient检查
  if (!motion_switch_client_) return false;
  
  try {
    std::string form, name;
    int32_t result = motion_switch_client_->CheckMode(form, name);
    // result=0表示调用成功，通过name判断运控状态
    if (result == 0) {
      is_high_level_running_ = !name.empty();
      RCLCPP_DEBUG(this->get_logger(), "CheckMode: form=%s, name=%s", form.c_str(), name.c_str());
    } else {
      is_high_level_running_ = false;
    }
    return is_high_level_running_;
  } catch (const std::exception& e) {
    RCLCPP_ERROR(this->get_logger(), "CheckMode异常: %s", e.what());
    return false;
  }
}


// ============================================================================
// 速度裁剪（参考 teleop robot_arm.py clip_arm_q_target）
// ============================================================================
void G1MotionControlRos::ClipArmVelocity(
    std::array<float, G1_NUM_MOTOR>& q_target,
    const std::array<float, G1_NUM_MOTOR>& q_current,
    float velocity_limit,
    float dt) {
  
  // 只对双臂关节进行速度裁剪
  float max_delta = 0.0f;
  for (int idx : HC_ARM_JOINTS) {
    float delta = std::abs(q_target[idx] - q_current[idx]);
    max_delta = std::max(max_delta, delta);
  }
  
  float max_velocity = max_delta / dt;
  if (max_velocity > velocity_limit) {
    float scale = velocity_limit / max_velocity;
    for (int idx : HC_ARM_JOINTS) {
      float delta = q_target[idx] - q_current[idx];
      q_target[idx] = q_current[idx] + delta * scale;
    }
    RCLCPP_DEBUG_THROTTLE(this->get_logger(), *this->get_clock(), 500,
                          "Arm velocity clipped: %.2f -> %.2f rad/s",
                          max_velocity, velocity_limit);
  }
}

bool G1MotionControlRos::IsArmJoint(int motor_index) const {
  return motor_index >= 0 && motor_index < G1_NUM_MOTOR && is_arm_joint_[motor_index];
}

// ============================================================================
// HC_Mode 权重控制
// ============================================================================
void G1MotionControlRos::UpdateHcWeight() {
  if (!hc_weight_transitioning_) return;
  
  auto elapsed = (this->now() - hc_weight_transition_start_).seconds();
  float progress = std::min(static_cast<float>(elapsed / HC_WEIGHT_TRANSITION_TIME), 1.0f);
  
  hc_weight_ = hc_weight_enable_target_ ? progress : (1.0f - progress);
  
  if (progress >= 1.0f) {
    hc_weight_transitioning_ = false;
    RCLCPP_INFO(this->get_logger(), "HC weight transition complete: %.2f", hc_weight_);
  }
}

void G1MotionControlRos::StartHcWeightTransition(bool enable) {
  hc_weight_enable_target_ = enable;
  hc_weight_transitioning_ = true;
  hc_weight_transition_start_ = this->now();
  
  RCLCPP_INFO(this->get_logger(), "Starting HC weight transition: %s → %s",
              enable ? "0.0" : "1.0",
              enable ? "1.0" : "0.0");
}

// ============================================================================
// 命令发布（PDF 2.3：分离的publish循环）
// ============================================================================
void G1MotionControlRos::LowCommandPublisher() {
  // 检查并更新权重渐变
  if (hc_weight_transitioning_) {
    UpdateHcWeight();
  }
 
  // 获取当前 MotorCommand
  auto motor_cmd = motor_command_buffer_.GetData();
  if (!motor_cmd) {
    // 初始化期间会出现此情况（TrajectoryControl未生成指令）
    if (state_initialized_) {
      RCLCPP_WARN_THROTTLE(this->get_logger(), *this->get_clock(), 1000,
                           "No motor command available after initialization");
    }
    return;
  }
  
  unitree_hg::msg::LowCmd cmd;
  
  // PDF 1.2：使用输出裁剪层
  if (control_mode_ == HC_MODE) {
    BuildHcUpperCommand(cmd, *motor_cmd);
  } else {
    BuildLcFullBodyCommand(cmd, *motor_cmd);
    GetCrc(cmd);
  }
  
  // Debug: Publish final command
  PublishDebugJoints(debug_final_cmd_publisher_, motor_cmd->q_target);
  
  // Debug: 监控发送的指令（每1秒打印一次）
  static int cmd_counter = 0;
  if (++cmd_counter % 500 == 0 && control_mode_ == HC_MODE) {  // 500 * 2ms = 1秒
    RCLCPP_INFO(this->get_logger(), "[LowCmd] Sending arm cmd: L_shoulder=%.4f, L_elbow=%.4f, weight=%.2f",
                motor_cmd->q_target[15], motor_cmd->q_target[18], hc_weight_);
  }
  
  lowcmd_publisher_->publish(cmd);
}

void G1MotionControlRos::LowStateHandler(const unitree_hg::msg::LowState::SharedPtr msg) {
  MotorState state;
  for (int i = 0; i < G1_NUM_MOTOR; ++i) {
    state.q_meas[i] = msg->motor_state[i].q;
    state.dq_meas[i] = msg->motor_state[i].dq;
  }
  motor_state_buffer_.SetData(state);
  
  // Debug: 监控手臂关节实际位置（每1秒打印一次）
  static int lowstate_counter = 0;
  if (++lowstate_counter % 500 == 0 && state_initialized_) {  // 500 * 2ms = 1秒
    RCLCPP_INFO(this->get_logger(), "[LowState] Actual arm pos: L_shoulder=%.4f, L_elbow=%.4f, R_shoulder=%.4f, R_elbow=%.4f",
                state.q_meas[15], state.q_meas[18], state.q_meas[22], state.q_meas[25]);
  }
  
  ImuState imu;
  imu.rpy = {msg->imu_state.rpy[0], msg->imu_state.rpy[1], msg->imu_state.rpy[2]};
  imu.omega = {msg->imu_state.gyroscope[0], msg->imu_state.gyroscope[1], msg->imu_state.gyroscope[2]};
  imu_state_buffer_.SetData(imu);
  
  // 保存 mode_machine（用于 LowCmd 回传）
  mode_machine_ = msg->mode_machine;
  mode_pr_ = msg->mode_pr;
}

void G1MotionControlRos::PublishJointStates() {
  // PDF 1.3：joint_states永远使用q_meas，不使用LP
  auto motor_state = motor_state_buffer_.GetData();
  if (!motor_state) return;
  
  sensor_msgs::msg::JointState msg;
  msg.header.stamp = this->now();
  msg.name = joint_names_;
  msg.position.resize(joint_names_.size());
  msg.velocity.resize(joint_names_.size());
  
  for (size_t i = 0; i < joint_names_.size(); ++i) {
    try {
      int motor_idx = joint_to_motor_map_.at(joint_names_[i]);
      msg.position[i] = motor_state->q_meas[motor_idx];
      msg.velocity[i] = motor_state->dq_meas[motor_idx];
    } catch (const std::out_of_range& e) {
      RCLCPP_ERROR_THROTTLE(this->get_logger(), *this->get_clock(), 5000,
                            "Joint name '%s' not found in motor map", joint_names_[i].c_str());
      msg.position[i] = 0.0;
      msg.velocity[i] = 0.0;
    }
  }
  
  joint_state_publisher_->publish(msg);
}

void G1MotionControlRos::PublishLockedJointStates() {
  // 发布locked_positions_（命令目标值），供Executor监控
  sensor_msgs::msg::JointState msg;
  msg.header.stamp = this->now();
  msg.name = joint_names_;
  msg.position.resize(joint_names_.size());
  
  for (size_t i = 0; i < joint_names_.size(); ++i) {
    try {
      int motor_idx = joint_to_motor_map_.at(joint_names_[i]);
      msg.position[i] = locked_positions_[motor_idx];
    } catch (const std::out_of_range& e) {
      RCLCPP_ERROR_THROTTLE(this->get_logger(), *this->get_clock(), 5000,
                            "Joint name '%s' not found in motor map", joint_names_[i].c_str());
      msg.position[i] = 0.0;
    }
  }
  
  locked_joint_state_publisher_->publish(msg);

  PublishArmStates();
}

void G1MotionControlRos::PublishArmStates() {
  if (!arm_states_publisher_) {
    return;
  }

  g1_interfaces::msg::ArmStates msg;
  msg.header.stamp = this->now();

  if (robot_state_ != GRASP_PLACE_STATE) {
    msg.arm_model = "HOME_STATE";
  } else if (gp_sub_state_ == GP_TRANSITION) {
    msg.arm_model = "GP_TRANSITION";
  } else if (gp_sub_state_ == GP_PLANEXE) {
    msg.arm_model = "GP_EXECUTE";
  } else {
    msg.arm_model = "GP_HOLD";
  }

  msg.arm_status.left = IsLeftArmBusy() ? "Busy" : "Ready";
  msg.arm_status.right = IsRightArmBusy() ? "Busy" : "Ready";

  arm_states_publisher_->publish(msg);
}

bool G1MotionControlRos::IsLeftArmBusy() const {
  if (gp_sub_state_ == GP_TRANSITION) {
    return true;
  }
  if (gp_sub_state_ == GP_PLANEXE && (left_trajectory_executing_ || dual_arm_trajectory_executing_)) {
    return true;
  }
  return false;
}

bool G1MotionControlRos::IsRightArmBusy() const {
  if (gp_sub_state_ == GP_TRANSITION) {
    return true;
  }
  if (gp_sub_state_ == GP_PLANEXE && (right_trajectory_executing_ || dual_arm_trajectory_executing_)) {
    return true;
  }
  return false;
}

bool G1MotionControlRos::IsDualArmBusy() const {
  if (gp_sub_state_ == GP_TRANSITION) {
    return true;
  }
  if (gp_sub_state_ == GP_PLANEXE && dual_arm_trajectory_executing_) {
    return true;
  }
  return false;
}

g1_interfaces::msg::ArmStates G1MotionControlRos::BuildArmStates() const {
  g1_interfaces::msg::ArmStates msg;
  msg.header.stamp = this->now();

  if (robot_state_ != GRASP_PLACE_STATE) {
    msg.arm_model = "HOME_STATE";
  } else if (gp_sub_state_ == GP_TRANSITION) {
    msg.arm_model = "GP_TRANSITION";
  } else if (gp_sub_state_ == GP_PLANEXE) {
    msg.arm_model = "GP_EXECUTE";
  } else {
    msg.arm_model = "GP_HOLD";
  }

  msg.arm_status.left = IsLeftArmBusy() ? "Busy" : "Ready";
  msg.arm_status.right = IsRightArmBusy() ? "Busy" : "Ready";

  return msg;
}

void G1MotionControlRos::GetCrc(unitree_hg::msg::LowCmd& msg) {
  msg.crc = Crc32Core((uint32_t*)&msg, (sizeof(unitree_hg::msg::LowCmd) >> 2) - 1);
}

// ============================================================================
// 控制循环（固定2ms）
// ============================================================================
void G1MotionControlRos::TrajectoryControl() {
  if (!state_initialized_) {
    // 初始化期间不生成指令（等待InitializationThread完成）
    return;
  }
  
  // TODO: 状态机执行
  switch (robot_state_) {
    case HOME_STATE:
      ExecuteHomeState();
      break;
    case GRASP_PLACE_STATE:
      ExecuteGraspPlaceState();
      break;
  }
  
  // 生成 MotorCommand
  MotorCommand cmd;
  cmd.q_target = q_ref_;
  
  // HC模式：SDK示例不做速度裁剪，速度限制由 MoveTo 函数的插值实现
  // 我们的 ExecuteGraspPlaceState 已经通过时间插值实现了平滑过渡
  // 因此这里不需要额外的速度裁剪
  /*
  if (control_mode_ == HC_MODE) {
    auto motor_state = motor_state_buffer_.GetData();
    if (motor_state) {
      ClipArmVelocity(cmd.q_target, motor_state->q_meas, 
                      ARM_VELOCITY_LIMIT, static_cast<float>(CONTROL_DT));
    }
  }
  */
  
  cmd.dq_target.fill(0.0f);
  
  // PDF 1.3：根据模式设置gains
  if (control_mode_ == LC_MODE) {
    // LC：全身使用默认gains
    for (int i = 0; i < G1_NUM_MOTOR; ++i) {
      cmd.kp[i] = GetMotorKp(G1MotorType[i]);
      cmd.kd[i] = GetMotorKd(G1MotorType[i]);
    }
  } else {
    // HC：仅upper joints设置gains
    cmd.kp.fill(0.0f);
    cmd.kd.fill(0.0f);
    
    // SDK Example (g1_arm_sdk_dds_example.cpp) uses Kp=60, Kd=1.5 for arms
    const float HC_ARM_KP = 60.0f;
    const float HC_ARM_KD = 1.5f;

    // 用户要求：HCmode下只能是双臂的14dof，不包含腰部
    for (int idx : HC_ARM_JOINTS) {
      cmd.kp[idx] = HC_ARM_KP;
      cmd.kd[idx] = HC_ARM_KD;
    }
    // Waist关节使用更高的gains（参考SDK：kp=240 vs 默认80）
    // 用户要求：HCmode下不包含腰部，因此移除腰部增益设置
    /*
    for (int idx : WAIST_JOINTS) {
      cmd.kp[idx] *= WAIST_KP_MULTIPLIER;
    }
    */
  }
  
  cmd.tau_ff.fill(0.0f);
  motor_command_buffer_.SetData(cmd);
  
  // Debug: Publish q_ref
  PublishDebugJoints(debug_q_ref_publisher_, q_ref_);
}

void G1MotionControlRos::TransitionToState(RobotState new_state) {
  RCLCPP_INFO(this->get_logger(), "State transition: %d → %d", robot_state_, new_state);
  
  if (new_state == GRASP_PLACE_STATE && robot_state_ != GRASP_PLACE_STATE) {
    // 进入 GP_STATE 时，默认先进入 TRANSITION 状态以平滑过渡到 Ready Pose
    gp_sub_state_ = GP_TRANSITION;
    gp_transition_start_time_ = this->now();
    
    // 1. 记录当前姿态作为过渡起点
    auto motor_state = motor_state_buffer_.GetData();
    if (motor_state) {
      transition_start_positions_.assign(motor_state->q_meas.begin(), motor_state->q_meas.end()); // 使用当前实际位置作为起点
    } else {
      std::lock_guard<std::mutex> lock(control_state_mutex_);
      transition_start_positions_.assign(q_ref_.begin(), q_ref_.end()); // 降级方案
    }

    // 2. 设置目标姿态 (locked_positions_)
    {
      std::lock_guard<std::mutex> lock(control_state_mutex_);
      if (control_mode_ == HC_MODE) {
        // HC模式：目标是 YAML 定义的 GP_State_HC
        // 注意：非手臂关节保持当前位置（在 ExecuteGraspPlaceState 中处理）
        for (int idx : HC_ARM_JOINTS) {
          locked_positions_[idx] = grasp_place_positions_[idx];
        }
      } else {
        // LC模式：目标是 YAML 定义的 GP_State_LC
        locked_positions_ = grasp_place_positions_;
      }
    }
    
    RCLCPP_INFO(this->get_logger(), "Preparing transition to Ready Pose...");
  } else if (new_state == HOME_STATE && robot_state_ != HOME_STATE) {
    // 进入 HOME_STATE 时，也需要记录当前位置作为起点，避免跳变
    auto motor_state = motor_state_buffer_.GetData();
    if (motor_state) {
      transition_start_positions_.assign(motor_state->q_meas.begin(), motor_state->q_meas.end());
    } else {
      std::lock_guard<std::mutex> lock(control_state_mutex_);
      transition_start_positions_.assign(q_ref_.begin(), q_ref_.end());
    }
    
    // 重置 Home 状态机的计时（ExecuteHomeState 使用 static 变量，需要重置）
    home_transition_start_time_ = this->now();
    home_transition_started_ = false;  // 触发 ExecuteHomeState 重新初始化
    
    RCLCPP_INFO(this->get_logger(), "Preparing transition to HOME_STATE...");
  }
  
  robot_state_ = new_state;
}

void G1MotionControlRos::ExecuteHomeState() {
  auto motor_state = motor_state_buffer_.GetData();
  if (!motor_state) return;
  
  // 平滑插值到home位置 (1秒过渡时间)
  const float transition_time = 1.0f;
  const float wait_time = 5.0f;  // 到达home后等待5秒
  
  // 使用成员变量而非 static，避免多次切换时状态残留
  if (!home_transition_started_) {
    home_transition_start_time_ = this->now();
    home_transition_started_ = true;
    home_reached_ = false;
  }
  
  if (!home_reached_) {
    // 阶段1：插值到home位置
    float elapsed = (this->now() - home_transition_start_time_).seconds();
    float alpha = std::min(elapsed / transition_time, 1.0f);
    
    // 线性插值: 从 transition_start_positions_ (实际起点) 到 home_mode_positions_
    for (int i = 0; i < G1_NUM_MOTOR; ++i) {
      q_ref_[i] = transition_start_positions_[i] * (1.0f - alpha) + home_mode_positions_[i] * alpha;
    }
    
    // 检查是否到达home位置
    if (alpha >= 1.0f) {
      float max_error = 0.0f;
      for (int i = 0; i < G1_NUM_MOTOR; ++i) {
        float error = std::abs(motor_state->q_meas[i] - home_mode_positions_[i]);
        max_error = std::max(max_error, error);
      }
      
      // 到达判据：最大误差 < 0.05 rad (约3度)
      if (max_error < 0.05f) {
        home_reached_ = true;
        home_reached_time_ = this->now();
        
        // 到达Home后，保持目标值 home_mode_positions_（刚性保持）
        // 不同步到实际值，避免漂移
        locked_positions_ = home_mode_positions_;
        q_ref_ = locked_positions_;
        
        RCLCPP_INFO(this->get_logger(), "Reached HOME position, waiting 5 seconds before GRASP_PLACE...");
      }
    }
  } else {
    // 阶段2：到达home后，保持位置并等待5秒
    q_ref_ = locked_positions_;  // 保持 home_mode_positions_（刚性保持）
    
    float wait_elapsed = (this->now() - home_reached_time_).seconds();
    if (wait_elapsed >= wait_time) {
      RCLCPP_INFO(this->get_logger(), "Wait complete, loading GP_State_LC and transitioning to GRASP_PLACE_STATE");
      
      // LC模式：从 HOME_STATE 切换到 GRASP_PLACE_STATE 时，加载 GP_State_LC 配置
      // 1. 记录当前姿态 (Home) 作为过渡起点
      transition_start_positions_.assign(home_mode_positions_.begin(), home_mode_positions_.end());

      // 2. 设置目标姿态 (YAML)
      locked_positions_ = grasp_place_positions_;  
      // q_ref_ = locked_positions_; // 不要直接设置q_ref，交给GP_TRANSITION插值
      
      RCLCPP_INFO(this->get_logger(), "[LC] Loaded GP_State_LC (29 joints) for GRASP_PLACE_STATE, transitioning...");
      
      TransitionToState(GRASP_PLACE_STATE);
      
      // 3. 设置状态为 GP_TRANSITION
      gp_sub_state_ = GP_TRANSITION;
      gp_transition_start_time_ = this->now();

      home_transition_started_ = false;
      home_reached_ = false;
    }
  }
}

void G1MotionControlRos::ExecuteGraspPlaceState() {
  if (gp_sub_state_ == GP_TRANSITION) {
    // 插值过渡到 locked_positions_ (Target)
    const double duration = 2.0; // 2秒过渡
    double elapsed = (this->now() - gp_transition_start_time_).seconds();
    double t = std::clamp(elapsed / duration, 0.0, 1.0);
    
    // 线性插值: q_ref = start + (target - start) * t
    for(int i=0; i<G1_NUM_MOTOR; ++i) {
        q_ref_[i] = transition_start_positions_[i] + (locked_positions_[i] - transition_start_positions_[i]) * t;
    }
    
    // HC模式下，非手臂关节跟随 motor_state
    if (control_mode_ == HC_MODE) {
        auto motor_state = motor_state_buffer_.GetData();
        if(motor_state) {
           for(int i=0; i<G1_NUM_MOTOR; ++i) {
           if(!IsArmJoint(i)) {
                   q_ref_[i] = motor_state->q_meas[i];
                   locked_positions_[i] = motor_state->q_meas[i]; // 更新目标值，避免切换时跳变
               }
           }
        }
    }

    // Debug: 每0.5秒打印一次
    static int debug_counter = 0;
    if (++debug_counter % 250 == 0) {
      RCLCPP_INFO(this->get_logger(), "[GP_TRANSITION] t=%.2f, q_ref[15]=%.4f, q_ref[18]=%.4f, target[15]=%.4f, target[18]=%.4f",
                  t, q_ref_[15], q_ref_[18], locked_positions_[15], locked_positions_[18]);
    }

    if (t >= 1.0) {
        gp_sub_state_ = GP_HOLD;
        
        // 插值完成后，只同步非手臂关节到实际位置
        // 手臂关节保持目标值 (grasp_place_positions_ 或轨迹终点)，避免漂移
        auto motor_state = motor_state_buffer_.GetData();
        if (motor_state && control_mode_ == HC_MODE) {
            for (int i = 0; i < G1_NUM_MOTOR; ++i) {
                if (!IsArmJoint(i)) {
                    locked_positions_[i] = motor_state->q_meas[i];
                }
                // 手臂关节保持 locked_positions_ 不变（即目标值）
            }
        }
        q_ref_ = locked_positions_;
        
        RCLCPP_INFO(this->get_logger(), "Transition to GP_HOLD complete. Arm joints hold target, others synced to actual.");
    }
    
    // Debug: Publish transition start snapshot
    PublishDebugJoints(debug_transition_start_publisher_, transition_start_positions_);

  } else if (gp_sub_state_ == GP_HOLD) {
    // 正常HOLD模式：保持locked_positions_
    auto motor_state = motor_state_buffer_.GetData();
    if (motor_state) {
      if (control_mode_ == HC_MODE) {
        // HC模式：双臂LP保持不变（初始是yaml配置的GRASP_PLACE姿态，轨迹完成后是final point）
        //        腰部(12-14)和腿部(0-11)从motor_state更新
        for (int i = 0; i < G1_NUM_MOTOR; ++i) {
          if (!IsArmJoint(i)) {
            locked_positions_[i] = motor_state->q_meas[i];
          }
        }
      } else {
        // LC模式：
        // 用户要求：一直维持grasp_place_state的yaml文件定义的姿态 (Stiff Hold)
        // 因此不再从 motor_state 更新 locked_positions_
        // locked_positions_ 保持为 YAML 值 (或轨迹终点)
      }
    }
    q_ref_ = locked_positions_;
    
  } else if (gp_sub_state_ == GP_PLANEXE) {
    std::lock_guard<std::mutex> lock(trajectory_mutex_);
    
    // 执行轨迹
    bool left_finished = !left_trajectory_executing_;
    bool right_finished = !right_trajectory_executing_;
    bool dual_arm_finished = !dual_arm_trajectory_executing_;
    
    // 左臂轨迹执行
    if (left_trajectory_executing_) {
      if (InterpolateTrajectory(left_trajectory_, left_trajectory_start_time_, this->now(), q_ref_)) {
        // 轨迹完成
        left_trajectory_executing_ = false;
        if (left_goal_handle_) {
          auto result = std::make_shared<LeftArmAction::Result>();
          result->header.stamp = this->now();
          result->action_info = left_action_info_;
          result->action_comp = left_action_comp_;
          result->execute_status.success = true;
          result->execute_status.info = "Trajectory completed successfully";
          result->execute_status.retryable = "none";  // C1: 成功时 retryable = "none"
          result->execute_status.arm_states = BuildArmStates();  // C2: 填充 arm_states
          left_goal_handle_->succeed(result);
          RCLCPP_INFO(this->get_logger(), "Left arm trajectory completed");
        }
        // 更新LP为final position，并立即应用到q_ref_避免抖动
        for (const auto& joint_name : left_trajectory_.joint_names) {
          if (joint_to_motor_map_.count(joint_name)) {
            int motor_idx = joint_to_motor_map_[joint_name];
            locked_positions_[motor_idx] = q_ref_[motor_idx];
          }
        }
        // 立即发布更新后的状态
        PublishJointStates();
        PublishLockedJointStates();
        
        // 更新最后完成时间
        last_trajectory_end_time_ = this->now();
      } else {
        // 发送 Feedback
        if (left_goal_handle_) {
          auto feedback = std::make_shared<LeftArmAction::Feedback>();
          feedback->header.stamp = this->now();
          feedback->action_info = left_action_info_;
          feedback->action_comp = left_action_comp_;
          feedback->traj_status = BuildTrajStatus(left_trajectory_, left_trajectory_start_time_);
          left_goal_handle_->publish_feedback(feedback);
        }
        
        // 检查是否需要重规划
        if (CheckReplanRequired()) {
          RCLCPP_WARN(this->get_logger(), "Left arm trajectory deviation too large, aborting");
          left_trajectory_executing_ = false;
          if (left_goal_handle_) {
            auto result = std::make_shared<LeftArmAction::Result>();
            result->header.stamp = this->now();
            result->action_info = left_action_info_;
            result->action_comp = left_action_comp_;
            result->execute_status.success = false;
            result->execute_status.info = "PATH_TOLERANCE_VIOLATED";
            result->execute_status.retryable = "retryable";
            result->execute_status.arm_states = BuildArmStates();  // C2: 填充 arm_states
            left_goal_handle_->abort(result);
          }
          last_trajectory_end_time_ = this->now();
        }
      }
      left_finished = !left_trajectory_executing_;
    }
    
    // 右臂轨迹执行
    if (right_trajectory_executing_) {
      if (InterpolateTrajectory(right_trajectory_, right_trajectory_start_time_, this->now(), q_ref_)) {
        right_trajectory_executing_ = false;
        if (right_goal_handle_) {
          auto result = std::make_shared<RightArmAction::Result>();
          result->header.stamp = this->now();
          result->action_info = right_action_info_;
          result->action_comp = right_action_comp_;
          result->execute_status.success = true;
          result->execute_status.info = "Trajectory completed successfully";
          result->execute_status.retryable = "none";  // C1: 成功时 retryable = "none"
          result->execute_status.arm_states = BuildArmStates();  // C2: 填充 arm_states
          right_goal_handle_->succeed(result);
          RCLCPP_INFO(this->get_logger(), "Right arm trajectory completed");
        }
        // 更新LP为final position，并立即应用到q_ref_避免抖动
        for (const auto& joint_name : right_trajectory_.joint_names) {
          if (joint_to_motor_map_.count(joint_name)) {
            int motor_idx = joint_to_motor_map_[joint_name];
            locked_positions_[motor_idx] = q_ref_[motor_idx];
          }
        }
        // 立即发布更新后的状态
        PublishJointStates();
        PublishLockedJointStates();
        
        // 更新最后完成时间
        last_trajectory_end_time_ = this->now();
      } else {
        // 发送 Feedback
        if (right_goal_handle_) {
          auto feedback = std::make_shared<RightArmAction::Feedback>();
          feedback->header.stamp = this->now();
          feedback->action_info = right_action_info_;
          feedback->action_comp = right_action_comp_;
          feedback->traj_status = BuildTrajStatus(right_trajectory_, right_trajectory_start_time_);
          right_goal_handle_->publish_feedback(feedback);
        }
        
        if (CheckReplanRequired()) {
          RCLCPP_WARN(this->get_logger(), "Right arm trajectory deviation too large, aborting");
          right_trajectory_executing_ = false;
          if (right_goal_handle_) {
            auto result = std::make_shared<RightArmAction::Result>();
            result->header.stamp = this->now();
            result->action_info = right_action_info_;
            result->action_comp = right_action_comp_;
            result->execute_status.success = false;
            result->execute_status.info = "PATH_TOLERANCE_VIOLATED";
            result->execute_status.retryable = "retryable";
            result->execute_status.arm_states = BuildArmStates();  // C2: 填充 arm_states
            right_goal_handle_->abort(result);
          }
          last_trajectory_end_time_ = this->now();
        }
      }
      right_finished = !right_trajectory_executing_;
    }

    // 双臂轨迹执行
    if (dual_arm_trajectory_executing_) {
      // 同时插值左右臂轨迹
      bool left_done = InterpolateTrajectory(dual_arm_left_trajectory_, dual_arm_trajectory_start_time_, this->now(), q_ref_);
      bool right_done = InterpolateTrajectory(dual_arm_right_trajectory_, dual_arm_trajectory_start_time_, this->now(), q_ref_);
      
      if (left_done && right_done) {
        dual_arm_trajectory_executing_ = false;
        if (dual_arm_goal_handle_) {
          auto result = std::make_shared<DualArmAction::Result>();
          result->header.stamp = this->now();
          result->action_info = dual_arm_action_info_;
          result->action_comp = dual_arm_action_comp_;
          result->execute_status_left.success = true;
          result->execute_status_left.info = "Left trajectory completed";
          result->execute_status_left.retryable = "none";  // C1: 成功时 retryable = "none"
          result->execute_status_left.arm_states = BuildArmStates();  // C2: 填充 arm_states
          result->execute_status_right.success = true;
          result->execute_status_right.info = "Right trajectory completed";
          result->execute_status_right.retryable = "none";  // C3: 双臂成功时 retryable = "none"
          result->execute_status_right.arm_states = BuildArmStates();  // C2: 填充 arm_states
          dual_arm_goal_handle_->succeed(result);
          RCLCPP_INFO(this->get_logger(), "Dual arm trajectory completed");
        }
        // 更新LP为final position (左臂)
        for (const auto& joint_name : dual_arm_left_trajectory_.joint_names) {
          if (joint_to_motor_map_.count(joint_name)) {
            int motor_idx = joint_to_motor_map_[joint_name];
            locked_positions_[motor_idx] = q_ref_[motor_idx];
          }
        }
        // 更新LP为final position (右臂)
        for (const auto& joint_name : dual_arm_right_trajectory_.joint_names) {
          if (joint_to_motor_map_.count(joint_name)) {
            int motor_idx = joint_to_motor_map_[joint_name];
            locked_positions_[motor_idx] = q_ref_[motor_idx];
          }
        }
        PublishJointStates();
        PublishLockedJointStates();
        last_trajectory_end_time_ = this->now();
      } else {
        // 发送 Feedback
        if (dual_arm_goal_handle_) {
          auto feedback = std::make_shared<DualArmAction::Feedback>();
          feedback->header.stamp = this->now();
          feedback->action_info = dual_arm_action_info_;
          feedback->action_comp = dual_arm_action_comp_;
          feedback->traj_status_left = BuildTrajStatus(dual_arm_left_trajectory_, dual_arm_trajectory_start_time_);
          feedback->traj_status_right = BuildTrajStatus(dual_arm_right_trajectory_, dual_arm_trajectory_start_time_);
          dual_arm_goal_handle_->publish_feedback(feedback);
        }
        
        if (CheckReplanRequired()) {
          RCLCPP_WARN(this->get_logger(), "Dual arm trajectory deviation too large, aborting");
          dual_arm_trajectory_executing_ = false;
          if (dual_arm_goal_handle_) {
            auto result = std::make_shared<DualArmAction::Result>();
            result->header.stamp = this->now();
            result->action_info = dual_arm_action_info_;
            result->action_comp = dual_arm_action_comp_;
            result->execute_status_left.success = false;
            result->execute_status_left.info = "PATH_TOLERANCE_VIOLATED";
            result->execute_status_left.retryable = "retryable";
            result->execute_status_left.arm_states = BuildArmStates();  // C2: 填充 arm_states
            result->execute_status_right.success = false;
            result->execute_status_right.info = "PATH_TOLERANCE_VIOLATED";
            result->execute_status_right.retryable = "retryable";
            result->execute_status_right.arm_states = BuildArmStates();  // C2: 填充 arm_states
            dual_arm_goal_handle_->abort(result);
          }
          last_trajectory_end_time_ = this->now();
        }
      }
      dual_arm_finished = !dual_arm_trajectory_executing_;
    }
    
    // 如果所有轨迹执行完毕，保持在PLANEXE状态等待下一条指令或Back2GP_HOLD信号
    if (left_finished && right_finished && dual_arm_finished) {
      // 检查超时 (5分钟 = 300秒)
      double idle_time = (this->now() - last_trajectory_end_time_).seconds();
      if (idle_time > PLAN_EXECUTION_TIMEOUT) {
        RCLCPP_WARN(this->get_logger(), "PLAN_EXE timeout (%.1fs > %.1fs). Returning to GP_HOLD via GP_TRANSITION.", 
                    idle_time, PLAN_EXECUTION_TIMEOUT);
        
        // 超时后，通过 GP_TRANSITION 回到 Ready Pose (GP_State_HC)
        gp_sub_state_ = GP_TRANSITION;
        gp_transition_start_time_ = this->now();
        
        auto motor_state = motor_state_buffer_.GetData();
        if (motor_state) {
          transition_start_positions_.assign(motor_state->q_meas.begin(), motor_state->q_meas.end());
        } else {
          std::lock_guard<std::mutex> lock(control_state_mutex_);
          transition_start_positions_.assign(q_ref_.begin(), q_ref_.end());
        }
        
        // 重置目标为 Ready Pose
        {
          std::lock_guard<std::mutex> lock(control_state_mutex_);
          if (control_mode_ == HC_MODE) {
            for (int idx : HC_ARM_JOINTS) {
              locked_positions_[idx] = grasp_place_positions_[idx];
            }
          } else {
            locked_positions_ = grasp_place_positions_;
          }
        }
      } else {
        RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 5000, 
                             "Waiting for next goal... (Idle: %.1fs / %.1fs)", 
                             idle_time, PLAN_EXECUTION_TIMEOUT);
      }
    }
  }
}

bool G1MotionControlRos::CheckReplanRequired() {
  auto motor_state = motor_state_buffer_.GetData();
  if (!motor_state) return false;
  
  // PDF 1.4: 检查arm关节误差是否超过阈值 (3°/joint = 0.052 rad)
  const float error_threshold = 0.052f;  // 3度
  
  // 只检查upper joints (arms only for HC mode consistency)
  for (int idx : HC_ARM_JOINTS) {
    float error = std::abs(motor_state->q_meas[idx] - q_ref_[idx]);
    if (error > error_threshold) {
      RCLCPP_WARN(this->get_logger(), "Joint %d error %.3f rad exceeds threshold %.3f rad",
                  idx, error, error_threshold);
      return true;
    }
  }
  
  return false;
}

bool G1MotionControlRos::InterpolateTrajectory(
    const trajectory_msgs::msg::JointTrajectory& trajectory,
    const rclcpp::Time& start_time,
    const rclcpp::Time& current_time,
    std::array<float, G1_NUM_MOTOR>& q_ref) {
  
  if (trajectory.points.empty()) return true;
  
  double elapsed = (current_time - start_time).seconds();
  
  // 1. 找到第一个时间戳大于等于 elapsed 的点作为目标点
  size_t target_idx = 0;
  bool found = false;
  
  for (size_t i = 0; i < trajectory.points.size(); ++i) {
    double point_time = trajectory.points[i].time_from_start.sec + 
                        trajectory.points[i].time_from_start.nanosec * 1e-9;
    if (point_time >= elapsed) {
      target_idx = i;
      found = true;
      break;
    }
  }
  
  // 2. 如果所有点的时间都小于 elapsed，说明轨迹执行完了
  if (!found) {
    // 保持在最后一个点
    const auto& last_point = trajectory.points.back();
    for (size_t i = 0; i < trajectory.joint_names.size(); ++i) {
      const auto& joint_name = trajectory.joint_names[i];
      if (joint_to_motor_map_.count(joint_name)) {
        int motor_idx = joint_to_motor_map_[joint_name];
        q_ref[motor_idx] = last_point.positions[i];
      }
    }
    return true;  // 轨迹完成
  }
  
  // 3. 计算插值
  double t_end = trajectory.points[target_idx].time_from_start.sec + 
                 trajectory.points[target_idx].time_from_start.nanosec * 1e-9;
  
  if (target_idx == 0) {
    // 第一段：从 locked_positions_ 插值到第一个点
    
    // 检查起点偏差 (仅在轨迹开始时检查一次，避免刷屏)
    if (elapsed < 0.01) {
      float max_diff = 0.0f;
      for (size_t i = 0; i < trajectory.joint_names.size(); ++i) {
        const auto& joint_name = trajectory.joint_names[i];
        if (joint_to_motor_map_.count(joint_name)) {
          int motor_idx = joint_to_motor_map_[joint_name];
          float diff = std::abs(locked_positions_[motor_idx] - trajectory.points[0].positions[i]);
          max_diff = std::max(max_diff, diff);
        }
      }
      if (max_diff > 0.1f) { // 0.1 rad 阈值
        RCLCPP_WARN(this->get_logger(), "Large deviation (%.3f rad) between LP and Trajectory Start. Interpolating...", max_diff);
      }
    }

    // 特殊处理：如果第一个点就是 t=0 (MoveIt常见情况)，直接赋值避免除零
    if (t_end < 1e-6) {
      for (size_t i = 0; i < trajectory.joint_names.size(); ++i) {
        const auto& joint_name = trajectory.joint_names[i];
        if (joint_to_motor_map_.count(joint_name)) {
          int motor_idx = joint_to_motor_map_[joint_name];
          q_ref[motor_idx] = trajectory.points[target_idx].positions[i];
        }
      }
    } else {
      // 正常插值：从 locked_positions_ 到 points[0]
      double alpha = elapsed / t_end;
      for (size_t i = 0; i < trajectory.joint_names.size(); ++i) {
        const auto& joint_name = trajectory.joint_names[i];
        if (joint_to_motor_map_.count(joint_name)) {
          int motor_idx = joint_to_motor_map_[joint_name];
          float q_start = locked_positions_[motor_idx];
          float q_end = trajectory.points[target_idx].positions[i];
          q_ref[motor_idx] = q_start * (1.0f - alpha) + q_end * alpha;
        }
      }
    }
  } else {
    // 中间段：在 points[target_idx-1] 和 points[target_idx] 之间插值
    double t_start = trajectory.points[target_idx-1].time_from_start.sec + 
                     trajectory.points[target_idx-1].time_from_start.nanosec * 1e-9;
    
    double duration = t_end - t_start;
    double alpha = 0.0;
    if (duration > 1e-6) {
      alpha = (elapsed - t_start) / duration;
    } else {
      alpha = 1.0; // 时间重合，直接到终点
    }
    
    for (size_t i = 0; i < trajectory.joint_names.size(); ++i) {
      const auto& joint_name = trajectory.joint_names[i];
      if (joint_to_motor_map_.count(joint_name)) {
        int motor_idx = joint_to_motor_map_[joint_name];
        float q_start = trajectory.points[target_idx-1].positions[i];
        float q_end = trajectory.points[target_idx].positions[i];
        q_ref[motor_idx] = q_start * (1.0f - alpha) + q_end * alpha;
      }
    }
  }
  
  return false;  // 轨迹尚未完成
}

// ============================================================================
// TrajData 转换函数
// ============================================================================
trajectory_msgs::msg::JointTrajectory G1MotionControlRos::ConvertTrajData(
    const g1_interfaces::msg::TrajData& traj_data) {
  trajectory_msgs::msg::JointTrajectory traj;
  traj.joint_names = traj_data.joint_names;
  
  for (const auto& pt : traj_data.points) {
    trajectory_msgs::msg::JointTrajectoryPoint point;
    point.positions = pt.positions;
    point.velocities = pt.velocities;
    point.accelerations = pt.accelerations;
    point.time_from_start = pt.time_from_start;
    traj.points.push_back(point);
  }
  
  return traj;
}

g1_interfaces::msg::TrajStatus G1MotionControlRos::BuildTrajStatus(
    const trajectory_msgs::msg::JointTrajectory& trajectory,
    const rclcpp::Time& start_time) {
  g1_interfaces::msg::TrajStatus status;
  
  auto elapsed = (this->now() - start_time);
  status.time_use.sec = static_cast<int32_t>(elapsed.seconds());
  status.time_use.nanosec = static_cast<uint32_t>(
      (elapsed.seconds() - status.time_use.sec) * 1e9);
  
  status.joint_names = trajectory.joint_names;
  
  auto motor_state = motor_state_buffer_.GetData();
  if (motor_state) {
    for (const auto& joint_name : trajectory.joint_names) {
      if (joint_to_motor_map_.count(joint_name)) {
        int motor_idx = joint_to_motor_map_[joint_name];
        
        g1_interfaces::msg::JointQuantity actual, desired, error;
        actual.name = joint_name;
        actual.value = motor_state->q_meas[motor_idx];
        desired.name = joint_name;
        desired.value = q_ref_[motor_idx];
        error.name = joint_name;
        error.value = std::abs(motor_state->q_meas[motor_idx] - q_ref_[motor_idx]);
        
        status.joint_actual.push_back(actual);
        status.joint_desired.push_back(desired);
        status.joint_error.push_back(error);
      }
    }
  }
  
  return status;
}

// ============================================================================
// Action Server 回调 (g1_interfaces)
// ============================================================================
rclcpp_action::GoalResponse G1MotionControlRos::HandleLeftGoal(
    const rclcpp_action::GoalUUID & uuid,
    std::shared_ptr<const LeftArmAction::Goal> goal) {
  (void)uuid;
  (void)goal;
  
  // 状态检查：必须在 GRASP_PLACE_STATE 下才能接收轨迹
  if (robot_state_ != GRASP_PLACE_STATE) {
    RCLCPP_WARN(this->get_logger(), "Rejecting left goal: Robot not in GRASP_PLACE_STATE (Current: %d)", robot_state_);
    return rclcpp_action::GoalResponse::REJECT;
  }
  
  // 状态检查：不能在 TRANSITION 过程中接收轨迹
  if (gp_sub_state_ == GP_TRANSITION) {
    RCLCPP_WARN(this->get_logger(), "Rejecting left goal: Robot in GP_TRANSITION");
    return rclcpp_action::GoalResponse::REJECT;
  }

  // 互斥检查：如果双臂正在执行，拒绝单臂任务
  if (dual_arm_trajectory_executing_) {
    RCLCPP_WARN(this->get_logger(), "Rejecting left goal: Dual arm trajectory executing");
    return rclcpp_action::GoalResponse::REJECT;
  }

  RCLCPP_INFO(this->get_logger(), "Received left arm trajectory goal (scene=%d, stage=%d, op=%d)",
              goal->action_info.scene_id, goal->action_info.stage_id, goal->action_info.op_id);
  return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
}

rclcpp_action::CancelResponse G1MotionControlRos::HandleLeftCancel(
    const std::shared_ptr<GoalHandleLeftArm> goal_handle) {
  (void)goal_handle;
  RCLCPP_INFO(this->get_logger(), "Received left arm trajectory cancel request");
  
  std::lock_guard<std::mutex> lock(trajectory_mutex_);
  left_trajectory_executing_ = false;
  
  // 更新LP为当前位置
  auto motor_state = motor_state_buffer_.GetData();
  if (motor_state) {
    for (const auto& joint_name : left_trajectory_.joint_names) {
      try {
        int motor_idx = joint_to_motor_map_.at(joint_name);
        locked_positions_.at(motor_idx) = motor_state->q_meas.at(motor_idx);
      } catch (const std::out_of_range&) {
        RCLCPP_ERROR_THROTTLE(this->get_logger(), *this->get_clock(), 1000,
                              "Joint name '%s' not found in map during left cancel", joint_name.c_str());
      }
    }
  }
  
  return rclcpp_action::CancelResponse::ACCEPT;
}

void G1MotionControlRos::HandleLeftAccepted(
    const std::shared_ptr<GoalHandleLeftArm> goal_handle) {
  std::lock_guard<std::mutex> lock(trajectory_mutex_);
  
  left_goal_handle_ = goal_handle;
  auto goal = goal_handle->get_goal();
  
  // 保存 action_info 和 action_comp
  left_action_info_ = goal->action_info;
  left_action_comp_ = goal->action_comp;
  
  // 转换 TrajData 到 JointTrajectory
  left_trajectory_ = ConvertTrajData(goal->traj_data);
  
  // 验证轨迹中的关节名称
  bool valid = true;
  for (const auto& joint_name : left_trajectory_.joint_names) {
    if (!joint_to_motor_map_.count(joint_name)) {
      RCLCPP_ERROR(this->get_logger(), "Unknown joint in left trajectory: %s", joint_name.c_str());
      valid = false;
    }
  }
  
  if (!valid) {
    auto result = std::make_shared<LeftArmAction::Result>();
    result->header.stamp = this->now();
    result->action_info = left_action_info_;
    result->action_comp = left_action_comp_;
    result->execute_status.success = false;
    result->execute_status.info = "INVALID_JOINTS";
    goal_handle->abort(result);
    return;
  }
  
  left_trajectory_executing_ = true;
  left_trajectory_start_time_ = this->now();
  
  // 切换到PLANEXE模式
  gp_sub_state_ = GP_PLANEXE;
  
  RCLCPP_INFO(this->get_logger(), "Left arm trajectory execution started (%zu points, %zu joints)",
              left_trajectory_.points.size(), left_trajectory_.joint_names.size());
}

rclcpp_action::GoalResponse G1MotionControlRos::HandleRightGoal(
    const rclcpp_action::GoalUUID & uuid,
    std::shared_ptr<const RightArmAction::Goal> goal) {
  (void)uuid;
  (void)goal;
  
  // 状态检查
  if (robot_state_ != GRASP_PLACE_STATE) {
    RCLCPP_WARN(this->get_logger(), "Rejecting right goal: Robot not in GRASP_PLACE_STATE (Current: %d)", robot_state_);
    return rclcpp_action::GoalResponse::REJECT;
  }
  
  if (gp_sub_state_ == GP_TRANSITION) {
    RCLCPP_WARN(this->get_logger(), "Rejecting right goal: Robot in GP_TRANSITION");
    return rclcpp_action::GoalResponse::REJECT;
  }

  // 互斥检查：如果双臂正在执行，拒绝单臂任务
  if (dual_arm_trajectory_executing_) {
    RCLCPP_WARN(this->get_logger(), "Rejecting right goal: Dual arm trajectory executing");
    return rclcpp_action::GoalResponse::REJECT;
  }

  RCLCPP_INFO(this->get_logger(), "Received right arm trajectory goal (scene=%d, stage=%d, op=%d)",
              goal->action_info.scene_id, goal->action_info.stage_id, goal->action_info.op_id);
  return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
}

rclcpp_action::CancelResponse G1MotionControlRos::HandleRightCancel(
    const std::shared_ptr<GoalHandleRightArm> goal_handle) {
  (void)goal_handle;
  RCLCPP_INFO(this->get_logger(), "Received right arm trajectory cancel request");
  
  std::lock_guard<std::mutex> lock(trajectory_mutex_);
  right_trajectory_executing_ = false;
  
  // 更新LP为当前位置
  auto motor_state = motor_state_buffer_.GetData();
  if (motor_state) {
    for (const auto& joint_name : right_trajectory_.joint_names) {
      try {
        int motor_idx = joint_to_motor_map_.at(joint_name);
        locked_positions_.at(motor_idx) = motor_state->q_meas.at(motor_idx);
      } catch (const std::out_of_range&) {
        RCLCPP_ERROR_THROTTLE(this->get_logger(), *this->get_clock(), 1000,
                              "Joint name '%s' not found in map during right cancel", joint_name.c_str());
      }
    }
  }
  
  return rclcpp_action::CancelResponse::ACCEPT;
}

void G1MotionControlRos::HandleRightAccepted(
    const std::shared_ptr<GoalHandleRightArm> goal_handle) {
  std::lock_guard<std::mutex> lock(trajectory_mutex_);
  
  right_goal_handle_ = goal_handle;
  auto goal = goal_handle->get_goal();
  
  // 保存 action_info 和 action_comp
  right_action_info_ = goal->action_info;
  right_action_comp_ = goal->action_comp;
  
  // 转换 TrajData 到 JointTrajectory
  right_trajectory_ = ConvertTrajData(goal->traj_data);
  
  // 验证轨迹中的关节名称
  bool valid = true;
  for (const auto& joint_name : right_trajectory_.joint_names) {
    if (!joint_to_motor_map_.count(joint_name)) {
      RCLCPP_ERROR(this->get_logger(), "Unknown joint in right trajectory: %s", joint_name.c_str());
      valid = false;
    }
  }
  
  if (!valid) {
    auto result = std::make_shared<RightArmAction::Result>();
    result->header.stamp = this->now();
    result->action_info = right_action_info_;
    result->action_comp = right_action_comp_;
    result->execute_status.success = false;
    result->execute_status.info = "INVALID_JOINTS";
    goal_handle->abort(result);
    return;
  }
  
  right_trajectory_executing_ = true;
  right_trajectory_start_time_ = this->now();
  
  // 切换到PLANEXE模式
  gp_sub_state_ = GP_PLANEXE;
  
  RCLCPP_INFO(this->get_logger(), "Right arm trajectory execution started (%zu points, %zu joints)",
              right_trajectory_.points.size(), right_trajectory_.joint_names.size());
}

rclcpp_action::GoalResponse G1MotionControlRos::HandleDualArmGoal(
    const rclcpp_action::GoalUUID & uuid,
    std::shared_ptr<const DualArmAction::Goal> goal) {
  (void)uuid;
  (void)goal;
  
  // 状态检查
  if (robot_state_ != GRASP_PLACE_STATE) {
    RCLCPP_WARN(this->get_logger(), "Rejecting dual arm goal: Not in GRASP_PLACE_STATE");
    return rclcpp_action::GoalResponse::REJECT;
  }
  
  if (gp_sub_state_ == GP_TRANSITION) {
    RCLCPP_WARN(this->get_logger(), "Rejecting dual arm goal: In GP_TRANSITION");
    return rclcpp_action::GoalResponse::REJECT;
  }

  // 互斥检查：如果单臂正在执行，拒绝双臂任务
  if (left_trajectory_executing_ || right_trajectory_executing_) {
    RCLCPP_WARN(this->get_logger(), "Rejecting dual arm goal: Single arm trajectory executing");
    return rclcpp_action::GoalResponse::REJECT;
  }

  RCLCPP_INFO(this->get_logger(), "Received dual arm trajectory goal (scene=%d, stage=%d, op=%d)",
              goal->action_info.scene_id, goal->action_info.stage_id, goal->action_info.op_id);
  return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
}

rclcpp_action::CancelResponse G1MotionControlRos::HandleDualArmCancel(
    const std::shared_ptr<GoalHandleDualArm> goal_handle) {
  (void)goal_handle;
  RCLCPP_INFO(this->get_logger(), "Received dual arm trajectory cancel request");
  
  std::lock_guard<std::mutex> lock(trajectory_mutex_);
  dual_arm_trajectory_executing_ = false;
  
  // 更新LP为当前位置
  auto motor_state = motor_state_buffer_.GetData();
  if (motor_state) {
    // 左臂
    for (const auto& joint_name : dual_arm_left_trajectory_.joint_names) {
      try {
        int motor_idx = joint_to_motor_map_.at(joint_name);
        locked_positions_.at(motor_idx) = motor_state->q_meas.at(motor_idx);
      } catch (const std::out_of_range&) {
        RCLCPP_ERROR_THROTTLE(this->get_logger(), *this->get_clock(), 1000,
                              "Joint name '%s' not found in map during dual arm cancel", joint_name.c_str());
      }
    }
    // 右臂
    for (const auto& joint_name : dual_arm_right_trajectory_.joint_names) {
      try {
        int motor_idx = joint_to_motor_map_.at(joint_name);
        locked_positions_.at(motor_idx) = motor_state->q_meas.at(motor_idx);
      } catch (const std::out_of_range&) {
        RCLCPP_ERROR_THROTTLE(this->get_logger(), *this->get_clock(), 1000,
                              "Joint name '%s' not found in map during dual arm cancel", joint_name.c_str());
      }
    }
  }
  
  return rclcpp_action::CancelResponse::ACCEPT;
}

void G1MotionControlRos::HandleDualArmAccepted(
    const std::shared_ptr<GoalHandleDualArm> goal_handle) {
  std::lock_guard<std::mutex> lock(trajectory_mutex_);
  
  dual_arm_goal_handle_ = goal_handle;
  auto goal = goal_handle->get_goal();
  
  // 保存 action_info 和 action_comp
  dual_arm_action_info_ = goal->action_info;
  dual_arm_action_comp_ = goal->action_comp;
  
  // 转换 TrajData 到 JointTrajectory (左右臂分开)
  dual_arm_left_trajectory_ = ConvertTrajData(goal->traj_data_left);
  dual_arm_right_trajectory_ = ConvertTrajData(goal->traj_data_right);
  
  // 验证轨迹中的关节名称
  bool valid = true;
  for (const auto& joint_name : dual_arm_left_trajectory_.joint_names) {
    if (!joint_to_motor_map_.count(joint_name)) {
      RCLCPP_ERROR(this->get_logger(), "Unknown joint in dual arm left trajectory: %s", joint_name.c_str());
      valid = false;
    }
  }
  for (const auto& joint_name : dual_arm_right_trajectory_.joint_names) {
    if (!joint_to_motor_map_.count(joint_name)) {
      RCLCPP_ERROR(this->get_logger(), "Unknown joint in dual arm right trajectory: %s", joint_name.c_str());
      valid = false;
    }
  }
  
  if (!valid) {
    auto result = std::make_shared<DualArmAction::Result>();
    result->header.stamp = this->now();
    result->action_info = dual_arm_action_info_;
    result->action_comp = dual_arm_action_comp_;
    result->execute_status_left.success = false;
    result->execute_status_left.info = "INVALID_JOINTS";
    result->execute_status_right.success = false;
    result->execute_status_right.info = "INVALID_JOINTS";
    goal_handle->abort(result);
    return;
  }
  
  dual_arm_trajectory_executing_ = true;
  dual_arm_trajectory_start_time_ = this->now();
  
  // 切换到PLANEXE模式
  gp_sub_state_ = GP_PLANEXE;
  
  RCLCPP_INFO(this->get_logger(), "Dual arm trajectory execution started (left: %zu pts, right: %zu pts)",
              dual_arm_left_trajectory_.points.size(), dual_arm_right_trajectory_.points.size());
}

// ============================================================================
// 服务回调
// ============================================================================
void G1MotionControlRos::Back2HomeStateCallback(
    const std::shared_ptr<g1_interfaces::srv::Back2HomeState::Request> request,
    std::shared_ptr<g1_interfaces::srv::Back2HomeState::Response> response) {
  (void)request;
  
  // 如果已经在 HOME_STATE，只重置状态机，不切换状态
  if (robot_state_ == HOME_STATE) {
    home_transition_started_ = false;
    home_reached_ = false;
    response->success = true;
    response->message = "Already in HOME_STATE, restarting transition";
    RCLCPP_INFO(this->get_logger(), "Service: back_to_home_state (already in HOME, restarting)");
    return;
  }
  
  TransitionToState(HOME_STATE);
  response->success = true;
  response->message = "Transitioning to HOME_STATE";
  RCLCPP_INFO(this->get_logger(), "Service: back_to_home_state triggered");
}

void G1MotionControlRos::Back2GPStateCallback(
    const std::shared_ptr<g1_interfaces::srv::Back2GPState::Request> request,
    std::shared_ptr<g1_interfaces::srv::Back2GPState::Response> response) {
  (void)request;
  
  // 如果已经在 GP_STATE，也可以强制触发一次 Transition 回到 Ready Pose
  if (robot_state_ == GRASP_PLACE_STATE) {
      // 手动触发 Transition 逻辑
      gp_sub_state_ = GP_TRANSITION;
      gp_transition_start_time_ = this->now();
      
      auto motor_state = motor_state_buffer_.GetData();
      if (motor_state) {
        transition_start_positions_.assign(motor_state->q_meas.begin(), motor_state->q_meas.end());
      } else {
        std::lock_guard<std::mutex> lock(control_state_mutex_);
        transition_start_positions_.assign(q_ref_.begin(), q_ref_.end());
      }
      
      // 重置目标为 Ready Pose
      {
        std::lock_guard<std::mutex> lock(control_state_mutex_);
        if (control_mode_ == HC_MODE) {
          for (int idx : HC_ARM_JOINTS) {
            locked_positions_[idx] = grasp_place_positions_[idx];
          }
        } else {
          locked_positions_ = grasp_place_positions_;
        }
      }
      RCLCPP_INFO(this->get_logger(), "Service: Forced transition to Ready Pose");
  } else {
      TransitionToState(GRASP_PLACE_STATE);
  }

  response->success = true;
  response->message = "Transitioning to GRASP_PLACE_STATE (Ready Pose)";
  RCLCPP_INFO(this->get_logger(), "Service: Back2GP_State triggered");
}

// ============================================================================
// 主函数
// ============================================================================
int main(int argc, char **argv) {
  // 支持便捷启动参数：--HC / --LC / --config <path>
  // 目标：允许 `ros2 run ... g1_motion_controlros --HC` 这种用法
  std::string config_file = "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_rosControl/config/g1_joint_config.yaml";
  std::optional<std::string> mode_override;
  
  std::vector<std::string> filtered_args;
  filtered_args.reserve(static_cast<size_t>(argc));
  filtered_args.emplace_back(argv[0]);
  bool ros_args_seen = false;
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "--ros-args") {
      ros_args_seen = true;
    }
    if (arg == "--HC") {
      mode_override = "HC_MODE";
      continue;
    }
    if (arg == "--LC") {
      mode_override = "LC_MODE";
      continue;
    }
    if (arg == "--config" && i + 1 < argc) {
      config_file = argv[++i];
      continue;
    }
    // 兼容旧用法：第一个非flag参数作为config路径
    // 避免吞掉 ROS 参数 (检查 --ros-args 和 :=)
    if (!ros_args_seen && !arg.empty() && arg[0] != '-' && config_file == "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_rosControl/config/g1_joint_config.yaml" && arg.find(":=") == std::string::npos) {
      config_file = arg;
      continue;
    }
    filtered_args.push_back(arg);
  }

  std::vector<char*> c_argv;
  c_argv.reserve(filtered_args.size());
  for (auto& s : filtered_args) {
    c_argv.push_back(const_cast<char*>(s.c_str()));
  }
  int c_argc = static_cast<int>(c_argv.size());
  rclcpp::init(c_argc, c_argv.data());

  rclcpp::NodeOptions options;
  if (mode_override) {
    options.append_parameter_override("control_mode", *mode_override);
  }

  auto node = std::make_shared<G1MotionControlRos>(options, config_file);
  
  RCLCPP_INFO(node->get_logger(), "Starting G1 Motion Control Node with config: %s", config_file.c_str());
  
  rclcpp::spin(node);
  
  rclcpp::shutdown();
  return 0;
}