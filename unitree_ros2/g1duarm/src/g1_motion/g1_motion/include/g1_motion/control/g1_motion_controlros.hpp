#ifndef G1_MOTION_CONTROLROS_HPP
#define G1_MOTION_CONTROLROS_HPP

#include <yaml-cpp/yaml.h>
#include <array>
#include <atomic>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <thread>
#include <map>
#include <vector>

// ROS2
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>

// Messages
#include <unitree_hg/msg/low_cmd.hpp>
#include <unitree_hg/msg/low_state.hpp>
#include <trajectory_msgs/msg/joint_trajectory.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <std_srvs/srv/trigger.hpp>
#include <g1_interfaces/msg/arm_states.hpp>
#include <g1_interfaces/msg/arm_status.hpp>

// g1_interfaces Services
#include <g1_interfaces/srv/back2_gp_state.hpp>
#include <g1_interfaces/srv/back2_home_state.hpp>

// g1_interfaces Actions (Executor-Controlros interface)
#include <g1_interfaces/action/left_arm.hpp>
#include <g1_interfaces/action/right_arm.hpp>
#include <g1_interfaces/action/dual_arm.hpp>

// G1 Motion Switch Client
#include "g1/g1_motion_switch_client.hpp"

namespace g1_control {

// ============================================================================
// 硬件常量（不可配置）
// ============================================================================
constexpr int G1_NUM_MOTOR = 29;
constexpr int WEIGHT_GATE_INDEX = 29;  // HC_Mode 权重通道（NOT_USED_JOINT）

// HC模式的Upper Body关节定义（arm + waist）
constexpr std::array<int, 17> HC_UPPER_JOINTS = {
  15, 16, 17, 18, 19, 20, 21,  // Left arm (7)
  22, 23, 24, 25, 26, 27, 28,  // Right arm (7)
  12, 13, 14                   // Waist (3)
};

// HC模式的双臂关节定义（仅arm，不含waist）
constexpr std::array<int, 14> HC_ARM_JOINTS = {
  15, 16, 17, 18, 19, 20, 21,  // Left arm (7)
  22, 23, 24, 25, 26, 27, 28   // Right arm (7)
};

// Waist关节索引（用于增强gains）
constexpr std::array<int, 3> WAIST_JOINTS = {12, 13, 14};

// ============================================================================
// 数据结构
// ============================================================================

/**
 * @brief 线程安全的数据缓冲区
 */
template <typename T>
class DataBuffer {
 public:
  void SetData(const T &new_data) {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    data_ = std::make_shared<T>(new_data);
  }

  std::shared_ptr<const T> GetData() {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    return data_ ? data_ : nullptr;
  }

  void Clear() {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    data_ = nullptr;
  }

 private:
  std::shared_ptr<T> data_;
  std::shared_mutex mutex_;
};

struct ImuState {
  std::array<float, 3> rpy = {};
  std::array<float, 3> omega = {};
};

struct MotorCommand {
  std::array<float, G1_NUM_MOTOR> q_target = {};
  std::array<float, G1_NUM_MOTOR> dq_target = {};
  std::array<float, G1_NUM_MOTOR> kp = {};
  std::array<float, G1_NUM_MOTOR> kd = {};
  std::array<float, G1_NUM_MOTOR> tau_ff = {};
};

struct MotorState {
  std::array<float, G1_NUM_MOTOR> q_meas = {};
  std::array<float, G1_NUM_MOTOR> dq_meas = {};
};

enum MotorType { GEARBOX_S = 0, GEARBOX_M = 1, GEARBOX_L = 2 };

extern const std::array<MotorType, G1_NUM_MOTOR> G1MotorType;

enum G1JointIndex {
  LEFT_HIP_PITCH = 0, LEFT_HIP_ROLL, LEFT_HIP_YAW, LEFT_KNEE, LEFT_ANKLE_PITCH, LEFT_ANKLE_ROLL,
  RIGHT_HIP_PITCH, RIGHT_HIP_ROLL, RIGHT_HIP_YAW, RIGHT_KNEE, RIGHT_ANKLE_PITCH, RIGHT_ANKLE_ROLL,
  WAIST_YAW = 12, WAIST_ROLL, WAIST_PITCH,
  LEFT_SHOULDER_PITCH = 15, LEFT_SHOULDER_ROLL, LEFT_SHOULDER_YAW,
  LEFT_ELBOW, LEFT_WRIST_ROLL, LEFT_WRIST_PITCH, LEFT_WRIST_YAW,
  RIGHT_SHOULDER_PITCH = 22, RIGHT_SHOULDER_ROLL, RIGHT_SHOULDER_YAW,
  RIGHT_ELBOW, RIGHT_WRIST_ROLL, RIGHT_WRIST_PITCH, RIGHT_WRIST_YAW
};

// ============================================================================
// 辅助函数
// ============================================================================
uint32_t Crc32Core(const uint32_t *ptr, uint32_t len);
float GetMotorKp(MotorType type);
float GetMotorKd(MotorType type);

// ============================================================================
// 主节点类
// ============================================================================

class G1MotionControlRos : public rclcpp::Node {
 public:
  explicit G1MotionControlRos(const rclcpp::NodeOptions& options, std::string config_file_path);
  ~G1MotionControlRos();
  
  /**
   * @brief 优雅关闭 - 将机器人手臂移回初始位置并释放权重
   * 应在 rclcpp::shutdown() 之前调用
   */
  void GracefulShutdown();

 private:
  // ========================================================================
  // 枚举定义
  // ========================================================================
  enum ControlMode { LC_MODE, HC_MODE };
  
  // 模式切换状态机（PDF 1.1）
  enum ModeTransitionState {
    MODE_STABLE,       // 稳定运行中
    MODE_SWITCHING     // 切换中（互斥输出、weight ramp）
  };
  
  enum RobotState { HOME_STATE, GRASP_PLACE_STATE };
  enum GraspPlaceSubState { GP_TRANSITION, GP_HOLD, GP_PLANEXE };

  // ========================================================================
  // 成员变量
  // ========================================================================
  std::string config_file_path_;
  ControlMode control_mode_;
  ControlMode target_control_mode_;  // 目标模式（用于切换）
  ModeTransitionState mode_transition_state_{MODE_STABLE};
  rclcpp::Time mode_transition_start_time_;
  
  RobotState robot_state_;
  GraspPlaceSubState gp_sub_state_;
  rclcpp::Time gp_transition_start_time_; // GP_TRANSITION 开始时间
  std::vector<double> transition_start_positions_; // 过渡起始姿态
  bool state_initialized_{false};
  
  // HOME_STATE 状态机变量（使用成员变量而非static，支持多次切换）
  rclcpp::Time home_transition_start_time_;
  rclcpp::Time home_reached_time_;
  bool home_transition_started_{false};
  bool home_reached_{false};
  
  DataBuffer<MotorState> motor_state_buffer_;
  DataBuffer<MotorCommand> motor_command_buffer_;
  DataBuffer<ImuState> imu_state_buffer_;
  
  std::array<float, G1_NUM_MOTOR> home_mode_positions_;
  std::array<float, G1_NUM_MOTOR> grasp_place_positions_; // Added for HC_MODE
  std::array<float, G1_NUM_MOTOR> locked_positions_;
  std::array<float, G1_NUM_MOTOR> q_ref_;
  std::array<float, G1_NUM_MOTOR> initial_arm_positions_;  // 保存启动时的初始位置，用于shutdown时返回
  std::atomic<bool> shutdown_executed_{false};  // 防止 GracefulShutdown 重复执行

  // Precomputed lookup to avoid per-cycle scanning of HC_ARM_JOINTS
  std::array<bool, G1_NUM_MOTOR> is_arm_joint_{};
  
  // Action interfaces: g1_interfaces::action::LeftArm/RightArm/DualArm
  using LeftArmAction = g1_interfaces::action::LeftArm;
  using RightArmAction = g1_interfaces::action::RightArm;
  using DualArmAction = g1_interfaces::action::DualArm;
  using GoalHandleLeftArm = rclcpp_action::ServerGoalHandle<LeftArmAction>;
  using GoalHandleRightArm = rclcpp_action::ServerGoalHandle<RightArmAction>;
  using GoalHandleDualArm = rclcpp_action::ServerGoalHandle<DualArmAction>;
  
  rclcpp_action::Server<LeftArmAction>::SharedPtr left_action_server_;
  rclcpp_action::Server<RightArmAction>::SharedPtr right_action_server_;
  rclcpp_action::Server<DualArmAction>::SharedPtr dual_arm_action_server_;
  
  std::shared_ptr<GoalHandleLeftArm> left_goal_handle_;
  trajectory_msgs::msg::JointTrajectory left_trajectory_;
  g1_interfaces::msg::ActionInfo left_action_info_;
  g1_interfaces::msg::ActionComp left_action_comp_;
  bool left_trajectory_executing_{false};
  bool left_trajectory_settling_{false};     // V3.3: 等待稳定状态
  rclcpp::Time left_trajectory_start_time_;
  rclcpp::Time left_trajectory_settle_time_; // V3.3: 开始稳定的时间
  
  std::shared_ptr<GoalHandleRightArm> right_goal_handle_;
  trajectory_msgs::msg::JointTrajectory right_trajectory_;
  g1_interfaces::msg::ActionInfo right_action_info_;
  g1_interfaces::msg::ActionComp right_action_comp_;
  bool right_trajectory_executing_{false};
  bool right_trajectory_settling_{false};    // V3.3: 等待稳定状态
  rclcpp::Time right_trajectory_start_time_;
  rclcpp::Time right_trajectory_settle_time_;// V3.3: 开始稳定的时间

  // DualArm V2.4: 14DOF 融合轨迹
  std::shared_ptr<GoalHandleDualArm> dual_arm_goal_handle_;
  trajectory_msgs::msg::JointTrajectory dual_arm_trajectory_;  // 14DOF 融合轨迹
  g1_interfaces::msg::ActionInfo dual_arm_action_info_a_;  // 物体 A 信息
  g1_interfaces::msg::ActionInfo dual_arm_action_info_b_;  // 物体 B 信息
  g1_interfaces::msg::ActionComp dual_arm_action_comp_;
  bool dual_arm_trajectory_executing_{false};
  bool dual_arm_trajectory_settling_{false}; // V3.3: 等待稳定状态
  rclcpp::Time dual_arm_trajectory_start_time_;
  rclcpp::Time dual_arm_trajectory_settle_time_;// V3.3: 开始稳定的时间
  rclcpp::Time left_exec_start_time_;
  rclcpp::Time right_exec_start_time_;
  rclcpp::Time dual_exec_start_time_;

  // Trajectory boundary caches (from TrajData q_traj_start/q_traj_end)
  std::map<std::string, double> left_traj_start_map_;
  std::map<std::string, double> left_traj_end_map_;
  std::map<std::string, double> right_traj_start_map_;
  std::map<std::string, double> right_traj_end_map_;
  // DualArm V2.4: 14DOF 融合轨迹边界
  std::map<std::string, double> dual_traj_start_map_;  // 14DOF 起点
  std::map<std::string, double> dual_traj_end_map_;    // 14DOF 终点
  
  // Mutex for trajectory execution (protects goal handles and executing flags)
  std::mutex trajectory_mutex_;
  
  // Mutex for control state (protects locked_positions_ and q_ref_)
  std::mutex control_state_mutex_;
  
  // ========================================================================
  // 可配置参数（从 g1_motion_controlros.yaml 加载）
  // ========================================================================
  // --- timing ---
  double cfg_control_dt_ = 0.002;
  double cfg_publish_dt_hc_ = 0.020;
  double cfg_publish_dt_lc_ = 0.002;
  int cfg_joint_state_rate_ms_ = 20;
  int cfg_locked_state_rate_ms_ = 50;
  int cfg_arm_states_rate_ms_ = 50;
  // --- gains ---
  float cfg_hc_arm_kp_ = 100.0f;
  float cfg_hc_arm_kd_ = 2.5f;
  float cfg_waist_kd_ = 6.0f;
  float cfg_waist_kp_multiplier_ = 3.0f;
  float cfg_arm_velocity_limit_ = 20.0f;
  // --- deviation ---
  double cfg_start_deviation_warn_ = 0.10;
  double cfg_end_deviation_error_ = 0.10;
  float cfg_replan_error_threshold_ = 0.20f;
  // --- trajectory ---
  double cfg_traj_settle_time_ = 0.5;
  double cfg_plan_execution_timeout_ = 300.0;
  // --- transition ---
  double cfg_gp_transition_duration_ = 2.0;
  float cfg_home_transition_time_ = 1.0f;
  float cfg_home_wait_time_ = 5.0f;
  float cfg_home_reached_threshold_ = 0.05f;
  // --- hc weight ---
  double cfg_hc_weight_transition_time_ = 1.5;
  double cfg_hc_weight_ramp_duration_init_ = 1.5;
  double cfg_hc_weight_ramp_duration_shutdown_ = 2.0;

  // Timeout for auto-return to GP_HOLD
  rclcpp::Time last_trajectory_end_time_;
  
  std::map<std::string, int> joint_to_motor_map_;
  std::vector<std::string> joint_names_;
  
  // HC_Mode 权重控制（参考 g1_arm_sdk_dds_example.cpp）
  float hc_weight_{0.0f};
  bool hc_weight_transitioning_{false};
  bool hc_weight_enable_target_{false};
  rclcpp::Time hc_weight_transition_start_;
  
  // ROS2 通讯
  rclcpp::Publisher<unitree_hg::msg::LowCmd>::SharedPtr lowcmd_publisher_;
  rclcpp::Subscription<unitree_hg::msg::LowState>::SharedPtr lowstate_subscriber_;
  rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr joint_state_publisher_;
  rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr locked_joint_state_publisher_;
  rclcpp::Publisher<g1_interfaces::msg::ArmStates>::SharedPtr arm_states_publisher_;
  
  // Debug Publishers
  rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr debug_transition_start_publisher_;
  rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr debug_q_ref_publisher_;
  rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr debug_final_cmd_publisher_;
  
  // PDF 2.3：分离控制和发布频率
  rclcpp::TimerBase::SharedPtr control_timer_;        // 2ms 内部控制周期
  rclcpp::TimerBase::SharedPtr publish_timer_;        // LC:2ms / HC:20ms 发布周期
  rclcpp::TimerBase::SharedPtr joint_state_timer_;    // 50Hz 关节状态发布
  rclcpp::TimerBase::SharedPtr locked_joint_state_timer_;  // 20Hz locked positions发布
  rclcpp::TimerBase::SharedPtr arm_states_timer_;     // 20Hz ArmStates 发布
  
  // Services (使用 g1_interfaces::srv 类型)
  rclcpp::Service<g1_interfaces::srv::Back2HomeState>::SharedPtr back_to_home_state_service_;
  rclcpp::Service<g1_interfaces::srv::Back2GPState>::SharedPtr back_to_gp_state_service_;
  
  // PDF 1.1：模式切换统一入口
  // rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr switch_to_lc_mode_service_;
  // rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr switch_to_hc_mode_service_;
  
  std::shared_ptr<unitree::robot::g1::MotionSwitchClient> motion_switch_client_;
  std::thread init_thread_;
  
  uint8_t mode_pr_{0};
  uint8_t mode_machine_{0};
  
  // 简化运控状态查询（PDF 3.3）
  bool is_high_level_running_{false};

  // ========================================================================
  // 私有方法
  // ========================================================================
  void InitializationThread();
  void LoadControlrosConfig();  // 加载 g1_motion_controlros.yaml
  void LoadJointConfig();
  bool CheckHighLevelRunning();  // 简化为单一查询
  
  // PDF 1.1：模式切换统一入口
  // void StartModeTransition(ControlMode target_mode);
  // void ExecuteModeTransition();
  
  void TransitionToState(RobotState new_state);
  void ExecuteHomeState();
  void ExecuteGraspPlaceState();
  bool CheckReplanRequired();
  
  // 轨迹调试：导出轨迹点到 CSV
  void ExportTrajectoryToCSV(
      const trajectory_msgs::msg::JointTrajectory& traj,
      const std::string& arm_name);
  
  // V4.1: CSV 序号计数器 (区分同一 session 的多个轨迹文件)
  int csv_traj_counter_ = 0;
  
  void TrajectoryControl();
  bool InterpolateTrajectory(
    const trajectory_msgs::msg::JointTrajectory& trajectory,
    const rclcpp::Time& start_time,
    const rclcpp::Time& current_time,
    std::array<float, G1_NUM_MOTOR>& q_ref,
    const std::map<std::string, double>* start_map = nullptr);
  
  // PDF 1.2：HC输出裁剪层（MotorCommand29 → HcUpperCmd → LowCmd）
  void BuildHcUpperCommand(unitree_hg::msg::LowCmd& cmd, const MotorCommand& mc);
  void BuildLcFullBodyCommand(unitree_hg::msg::LowCmd& cmd, const MotorCommand& mc);
  
  void LowCommandPublisher();  // 更名为Publisher以体现职责
  void LowStateHandler(const unitree_hg::msg::LowState::SharedPtr msg);
  void PublishJointStates();
  void PublishLockedJointStates();  // 发布locked positions
  void PublishArmStates();
  void GetCrc(unitree_hg::msg::LowCmd& msg);
  
  // Action Server 回调 (g1_interfaces)
  rclcpp_action::GoalResponse HandleLeftGoal(
      const rclcpp_action::GoalUUID & uuid,
      std::shared_ptr<const LeftArmAction::Goal> goal);
  rclcpp_action::CancelResponse HandleLeftCancel(
      const std::shared_ptr<GoalHandleLeftArm> goal_handle);
  void HandleLeftAccepted(
      const std::shared_ptr<GoalHandleLeftArm> goal_handle);
  
  rclcpp_action::GoalResponse HandleRightGoal(
      const rclcpp_action::GoalUUID & uuid,
      std::shared_ptr<const RightArmAction::Goal> goal);
  rclcpp_action::CancelResponse HandleRightCancel(
      const std::shared_ptr<GoalHandleRightArm> goal_handle);
  void HandleRightAccepted(
      const std::shared_ptr<GoalHandleRightArm> goal_handle);

  rclcpp_action::GoalResponse HandleDualArmGoal(
      const rclcpp_action::GoalUUID & uuid,
      std::shared_ptr<const DualArmAction::Goal> goal);
  rclcpp_action::CancelResponse HandleDualArmCancel(
      const std::shared_ptr<GoalHandleDualArm> goal_handle);
  void HandleDualArmAccepted(
      const std::shared_ptr<GoalHandleDualArm> goal_handle);
  
  // TrajData 转换函数
  trajectory_msgs::msg::JointTrajectory ConvertTrajData(
      const g1_interfaces::msg::TrajData& traj_data);
  g1_interfaces::msg::TrajStatus BuildTrajStatus(
      const trajectory_msgs::msg::JointTrajectory& trajectory,
      const rclcpp::Time& start_time);
  
  // ROS2 服务回调
  void Back2HomeStateCallback(
      const std::shared_ptr<g1_interfaces::srv::Back2HomeState::Request> request,
      std::shared_ptr<g1_interfaces::srv::Back2HomeState::Response> response);
  void Back2GPStateCallback(
      const std::shared_ptr<g1_interfaces::srv::Back2GPState::Request> request,
      std::shared_ptr<g1_interfaces::srv::Back2GPState::Response> response);
  
  // PDF 1.1：模式切换服务回调
  // void SwitchToLcModeCallback(
  //     const std::shared_ptr<std_srvs::srv::Trigger::Request> request,
  //     std::shared_ptr<std_srvs::srv::Trigger::Response> response);
  // void SwitchToHcModeCallback(
  //     const std::shared_ptr<std_srvs::srv::Trigger::Request> request,
  //     std::shared_ptr<std_srvs::srv::Trigger::Response> response);
  
  // HC_Mode 权重控制（参考 g1_arm_sdk_dds_example.cpp）
  void UpdateHcWeight();
  void StartHcWeightTransition(bool enable);
  
  // 速度裁剪（参考 teleop robot_arm.py clip_arm_q_target）
  void ClipArmVelocity(std::array<float, G1_NUM_MOTOR>& q_target,
                       const std::array<float, G1_NUM_MOTOR>& q_current,
                       float velocity_limit, float dt);

  bool IsArmJoint(int motor_index) const;
  bool IsLeftArmBusy() const;
  bool IsRightArmBusy() const;
  bool IsDualArmBusy() const;
  g1_interfaces::msg::ArmStates BuildArmStates() const;  // C2: 构建 arm_states 消息

  g1_interfaces::msg::ExecuteStatus BuildExecuteStatus(
      bool success,
      const std::string& info,
      int err_code,
      const g1_interfaces::msg::ArmStates& arm_states,
      rclcpp::Time start_time = rclcpp::Time(0, 0),
      g1_interfaces::msg::ExecuteStatus::_current_phase_type phase = g1_interfaces::msg::ExecuteStatus::PHASE_IDLE) const;

  // Debug Helpers
  std::string GetStateString();
  void PublishDebugJoints(
      rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr pub,
      const std::array<float, G1_NUM_MOTOR>& joints);
  void PublishDebugJoints(
      rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr pub,
      const std::vector<double>& joints);
};

}  // namespace g1_control

#endif  // G1_MOTION_CONTROLROS_HPP
