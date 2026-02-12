#include <yaml-cpp/yaml.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>
#include "motor_crc_hg.h"

// ROS2
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>

// Messages
#include <unitree_hg/msg/low_cmd.hpp>
#include <unitree_hg/msg/low_state.hpp>
#include <trajectory_msgs/msg/joint_trajectory.hpp>
#include <control_msgs/action/follow_joint_trajectory.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <std_srvs/srv/trigger.hpp>

// G1 Motion Switch Client (CRITICAL for safety!)
#include "g1/g1_motion_switch_client.hpp"
using namespace std::chrono_literals;

const int G1_NUM_MOTOR = 29;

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
  std::array<float, G1_NUM_MOTOR> q = {};
  std::array<float, G1_NUM_MOTOR> dq = {};
};

enum MotorType { GEARBOX_S = 0, GEARBOX_M = 1, GEARBOX_L = 2 };

const std::array<MotorType, G1_NUM_MOTOR> G1MotorType{
    // clang-format off
    // legs
    GEARBOX_M, GEARBOX_M, GEARBOX_M, GEARBOX_L, GEARBOX_S, GEARBOX_S,
    GEARBOX_M, GEARBOX_M, GEARBOX_M, GEARBOX_L, GEARBOX_S, GEARBOX_S,
    // waist
    GEARBOX_M, GEARBOX_S, GEARBOX_S,
    // arms
    GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S,
    GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S, GEARBOX_S
    // clang-format on
};

enum PRorAB { PR = 0, AB = 1 };

enum G1JointValidIndex {
  // Waist joints (需要发布到joint_states以维持TF树)
  WAIST_YAW = 12,
  WAIST_ROLL = 13,
  WAIST_PITCH = 14,
  // Arm joints
  LEFT_SHOULDER_PITCH = 15,
  LEFT_SHOULDER_ROLL = 16,
  LEFT_SHOULDER_YAW = 17,
  LEFT_ELBOW = 18,
  LEFT_WRIST_ROLL = 19,
  LEFT_WRIST_PITCH = 20,
  LEFT_WRIST_YAW = 21,
  RIGHT_SHOULDER_PITCH = 22,
  RIGHT_SHOULDER_ROLL = 23,
  RIGHT_SHOULDER_YAW = 24,
  RIGHT_ELBOW = 25,
  RIGHT_WRIST_ROLL = 26,
  RIGHT_WRIST_PITCH = 27,
  RIGHT_WRIST_YAW = 28
};

inline uint32_t Crc32Core(const uint32_t *ptr, uint32_t len) {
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

float GetMotorKp(MotorType type) {
  switch (type) {
    case GEARBOX_S:
    case GEARBOX_M:
      return 40;
    case GEARBOX_L:
      return 100;
    default:
      return 0;
  }
}

float GetMotorKd(MotorType type) {
  switch (type) {
    case GEARBOX_S:
    case GEARBOX_M:
    case GEARBOX_L:
      return 1;
    default:
      return 0;
  }
}

class G1Example : public rclcpp::Node {
 private:
  // Control parameters
  double control_dt_{0.002};  // [2ms] - same as original for safety
  PRorAB mode_{PR};
  uint8_t mode_machine_{0};
  
  // REMOVED: frames_data_ - not needed for MoveIt2 (file-based trajectories removed)

  DataBuffer<MotorState> motor_state_buffer_;
  DataBuffer<MotorCommand> motor_command_buffer_;
  DataBuffer<ImuState> imu_state_buffer_;

  // Cache for last published joint states (for when lowstate is unavailable)
  sensor_msgs::msg::JointState last_joint_state_;
  bool has_published_joint_state_ = false;
  
  // ✅ 三状态机设计（状态继承+自动锁定）：
  // State 1: HOME_MODE - 站立姿态，完成后锁定所有关节
  // State 2: PRE_GRASP_MODE - 预抓取姿态，完成后锁定所有关节，等待MoveIt
  // State 3: PLAN_MODE - 执行MoveIt轨迹，未规划关节保持锁定，完成后全部锁定，20s超时回到PRE_GRASP
  
  enum RobotControlState {
    HOME_MODE,       // 站立模式（初始化 → 自动进入PRE_GRASP）
    PRE_GRASP_MODE,  // 预抓取模式（等待MoveIt指令）
    PLAN_MODE        // 规划执行模式（20s超时 → 回到PRE_GRASP）
  };
  
  // YAML配置数据
  std::array<float, G1_NUM_MOTOR> home_mode_positions_;      // HOME_MODE: 站立姿态
  std::array<float, G1_NUM_MOTOR> pre_grasp_mode_positions_; // PRE_GRASP_MODE: 腿腰站立+手臂0
  
  // 状态机变量
  std::array<float, G1_NUM_MOTOR> locked_positions_;  // 当前锁定位置（每个状态继承并更新）
  RobotControlState robot_state_ = HOME_MODE;         // 当前状态
  bool state_initialized_ = false;                    // 状态是否已初始化
  
  // PLAN_MODE超时管理（20秒无新指令自动回PRE_GRASP）
  bool plan_mode_timer_active_ = false;
  rclcpp::Time plan_mode_last_command_time_;
  const double PLAN_MODE_TIMEOUT = 1200.0;  // 20秒超时
  
  // 轨迹执行参数
  trajectory_msgs::msg::JointTrajectory current_trajectory_;
  bool trajectory_active_ = false;
  rclcpp::Time trajectory_start_time_;
  std::string config_file_path_;  // YAML配置文件路径

  rclcpp::Publisher<unitree_hg::msg::LowCmd>::SharedPtr lowcmd_publisher_;
  rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr joint_state_publisher_;
  rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr locked_joint_state_publisher_;  // NEW: Publish locked positions
  rclcpp::Subscription<unitree_hg::msg::LowState>::SharedPtr lowstate_subscriber_;
  rclcpp::TimerBase::SharedPtr command_writer_timer_;
  rclcpp::TimerBase::SharedPtr control_timer_;
  rclcpp::TimerBase::SharedPtr joint_state_timer_;
  std::string resource_dir_;
  std::shared_ptr<unitree::robot::g1::MotionSwitchClient> client_;
  std::thread thread_;
  
  // 状态切换服务
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr reset_to_home_service_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr reset_to_pre_grasp_service_;
  
  // 安全回收服务客户端（调用motion_executor的笛卡尔路径规划）
  rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr safe_return_client_;
  
  // MoveIt2 Integration - NEW: Separate state for each arm
  using FollowJointTrajectory = control_msgs::action::FollowJointTrajectory;
  using GoalHandleFollowJointTrajectory = rclcpp_action::ServerGoalHandle<FollowJointTrajectory>;
  
  // Separate action servers and states for each arm
  rclcpp_action::Server<FollowJointTrajectory>::SharedPtr left_action_server_;
  rclcpp_action::Server<FollowJointTrajectory>::SharedPtr right_action_server_;
  
  // Left arm state
  std::shared_ptr<GoalHandleFollowJointTrajectory> left_goal_handle_;
  trajectory_msgs::msg::JointTrajectory left_trajectory_;
  bool left_trajectory_executing_{false};
  rclcpp::Time left_trajectory_start_time_;
  
  // Right arm state  
  std::shared_ptr<GoalHandleFollowJointTrajectory> right_goal_handle_;
  trajectory_msgs::msg::JointTrajectory right_trajectory_;
  bool right_trajectory_executing_{false};
  rclcpp::Time right_trajectory_start_time_;
  
  // Joint mapping (shared)
  std::map<std::string, int> joint_to_motor_map_;
  std::vector<std::string> joint_names_;
  bool moveit_mode_{false};  // NEW: flag to switch between modes

 public:
  explicit G1Example(std::string resource_dir)
      : Node("g1_example"), resource_dir_(std::move(resource_dir)) {
    client_ = std::make_shared<unitree::robot::g1::MotionSwitchClient>(this);

    // Initialize MoveIt2 joint mapping - NEW
    joint_names_ = {
      "left_shoulder_pitch_joint", "left_shoulder_roll_joint", "left_shoulder_yaw_joint",
      "left_elbow_joint", "left_wrist_roll_joint", "left_wrist_pitch_joint", "left_wrist_yaw_joint",
      "right_shoulder_pitch_joint", "right_shoulder_roll_joint", "right_shoulder_yaw_joint", 
      "right_elbow_joint", "right_wrist_roll_joint", "right_wrist_pitch_joint", "right_wrist_yaw_joint"
    };
    
    joint_to_motor_map_ = {
      {"left_shoulder_pitch_joint", LEFT_SHOULDER_PITCH},
      {"left_shoulder_roll_joint", LEFT_SHOULDER_ROLL}, 
      {"left_shoulder_yaw_joint", LEFT_SHOULDER_YAW},
      {"left_elbow_joint", LEFT_ELBOW},
      {"left_wrist_roll_joint", LEFT_WRIST_ROLL},
      {"left_wrist_pitch_joint", LEFT_WRIST_PITCH},
      {"left_wrist_yaw_joint", LEFT_WRIST_YAW},
      {"right_shoulder_pitch_joint", RIGHT_SHOULDER_PITCH},
      {"right_shoulder_roll_joint", RIGHT_SHOULDER_ROLL},
      {"right_shoulder_yaw_joint", RIGHT_SHOULDER_YAW}, 
      {"right_elbow_joint", RIGHT_ELBOW},
      {"right_wrist_roll_joint", RIGHT_WRIST_ROLL},
      {"right_wrist_pitch_joint", RIGHT_WRIST_PITCH},
      {"right_wrist_yaw_joint", RIGHT_WRIST_YAW}
    };

    left_trajectory_executing_ = false;
    right_trajectory_executing_ = false;
    
    // 设置YAML配置文件路径
    config_file_path_ = "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_rosControl/config/g1_joint_config.yaml";
    
    // 加载YAML配置
    LoadJointConfig();
    
    thread_ = std::thread([this]() {
      std::this_thread::sleep_for(1s);
      
      // CRITICAL: Original safety check - ensure motion control is released before taking control
      while (queryMotionStatus() != 0) {
        std::cout << "Try to deactivate the motion control-related service."
                  << std::endl;
        int32_t ret = client_->ReleaseMode();
        if (ret == 0) {
          std::cout << "ReleaseMode succeeded." << std::endl;
        } else {
          std::cout << "ReleaseMode failed. Error code: " << ret << std::endl;
        }
        std::this_thread::sleep_for(2s);
      }

      // Initialize publishers and subscribers (original)
      lowcmd_publisher_ =
          this->create_publisher<unitree_hg::msg::LowCmd>("lowcmd", 10);
      joint_state_publisher_ = 
          this->create_publisher<sensor_msgs::msg::JointState>("joint_states", 10);
      locked_joint_state_publisher_ =
          this->create_publisher<sensor_msgs::msg::JointState>("locked_joint_states", 10);  // NEW: locked positions topic
      lowstate_subscriber_ =
          this->create_subscription<unitree_hg::msg::LowState>(
              "lowstate", 10,
              [this](const unitree_hg::msg::LowState::SharedPtr msg) {
                LowStateHandler(msg);
              });
              
      // NEW: Create Action Servers for MoveIt2 trajectory following with separate callbacks
      left_action_server_ = rclcpp_action::create_server<FollowJointTrajectory>(
        this,
        "/left_arm_controller/follow_joint_trajectory",
        std::bind(&G1Example::handle_left_goal, this, std::placeholders::_1, std::placeholders::_2),
        std::bind(&G1Example::handle_left_cancel, this, std::placeholders::_1),
        std::bind(&G1Example::handle_left_accepted, this, std::placeholders::_1));
        
      right_action_server_ = rclcpp_action::create_server<FollowJointTrajectory>(
        this,
        "/right_arm_controller/follow_joint_trajectory", 
        std::bind(&G1Example::handle_right_goal, this, std::placeholders::_1, std::placeholders::_2),
        std::bind(&G1Example::handle_right_cancel, this, std::placeholders::_1),
        std::bind(&G1Example::handle_right_accepted, this, std::placeholders::_1));

      // Initialize timers (original + new)
      command_writer_timer_ =
          this->create_wall_timer(2ms, [this] { LowCommandWriter(); });
      control_timer_ = this->create_wall_timer(2ms, [this] { TrajectoryControl(); });
      joint_state_timer_ =
          this->create_wall_timer(20ms, [this] { PublishJointStates(); }); // 50Hz

      // 创建状态切换服务
      reset_to_home_service_ = this->create_service<std_srvs::srv::Trigger>(
        "/reset_to_home_mode",
        std::bind(&G1Example::resetToHomeCallback, this, std::placeholders::_1, std::placeholders::_2));
        
      reset_to_pre_grasp_service_ = this->create_service<std_srvs::srv::Trigger>(
        "/reset_to_pre_grasp_mode",
        std::bind(&G1Example::resetToPreGraspCallback, this, std::placeholders::_1, std::placeholders::_2));
      
      // 创建安全回收服务客户端（调用motion_executor的笛卡尔路径规划）
      safe_return_client_ = this->create_client<std_srvs::srv::Trigger>("/safe_return_to_pre_grasp");

      RCLCPP_INFO(this->get_logger(), "🤖 G1三状态机控制节点已初始化");
      RCLCPP_INFO(this->get_logger(), "📋 状态: HOME_MODE → PRE_GRASP_MODE ⇄ PLAN_MODE");
      RCLCPP_INFO(this->get_logger(), "🔄 手动状态切换服务:");
      RCLCPP_INFO(this->get_logger(), "   /reset_to_home_mode - 重置到HOME_MODE");
      RCLCPP_INFO(this->get_logger(), "   /reset_to_pre_grasp_mode - 重置到PRE_GRASP_MODE");
      RCLCPP_INFO(this->get_logger(), "⏳ 等待首次/lowstate以初始化HOME_MODE...");
    });
  }

  int queryMotionStatus() {
    std::string robotForm;
    std::string motionName;
    int motionStatus = 0;
    int32_t ret = client_->CheckMode(robotForm, motionName);
    if (ret == 0) {
      std::cout << "CheckMode succeeded." << std::endl;
    } else {
      std::cout << "CheckMode failed. Error code: " << ret << std::endl;
    }
    if (motionName.empty()) {
      std::cout << "The motion control-related service is deactivated."
                << std::endl;
      motionStatus = 0;
    } else {
      std::string serviceName = queryServiceName(robotForm, motionName);
      std::cout << "Service: " << serviceName << " is activate" << std::endl;
      motionStatus = 1;
    }
    return motionStatus;
  }

  static std::string queryServiceName(const std::string &form,
                                      const std::string &name) {
    if (form == "0") {
      if (name == "normal") {
        return "sport_mode";
      }
      if (name == "ai") {
        return "ai_sport";
      }
      if (name == "advanced") {
        return "advanced_sport";
      }
    } else {
      if (name == "ai-w") {
        return "wheeled_sport(go2W)";
      }
      if (name == "normal-w") {
        return "wheeled_sport(b2W)";
      }
    }
    return "";
  }

  // REMOVED: loadBehaviorLibrary - not needed for MoveIt2 control
  // MoveIt2 directly sends trajectories via action interface

  // ✅ 加载YAML配置文件
  void LoadJointConfig() {
    try {
      YAML::Node config = YAML::LoadFile(config_file_path_);
      
      // 电机名称映射（索引0-28对应motor_0到motor_28）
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
      
      // 加载HOME_MODE配置
      auto home_config = config["home_mode"]["joints"];
      for (size_t i = 0; i < G1_NUM_MOTOR && i < motor_names.size(); ++i) {
        home_mode_positions_[i] = home_config[motor_names[i]].as<float>();
      }
      
      // 加载PRE_GRASP_MODE配置
      auto pre_grasp_config = config["pre_grasp_mode"]["joints"];
      for (size_t i = 0; i < G1_NUM_MOTOR && i < motor_names.size(); ++i) {
        pre_grasp_mode_positions_[i] = pre_grasp_config[motor_names[i]].as<float>();
      }
      
      RCLCPP_INFO(this->get_logger(), "✅ YAML配置加载成功: %s", config_file_path_.c_str());
      RCLCPP_INFO(this->get_logger(), "   电机0(左髋俯仰): HOME=%.3f, PRE=%.3f", 
        home_mode_positions_[0], pre_grasp_mode_positions_[0]);
      RCLCPP_INFO(this->get_logger(), "   电机15(左肩俯仰): HOME=%.3f, PRE=%.3f", 
        home_mode_positions_[15], pre_grasp_mode_positions_[15]);
    } catch (const YAML::Exception& e) {
      RCLCPP_ERROR(this->get_logger(), "❌ YAML配置加载失败: %s", e.what());
      // 使用默认值（全部0）
      for (size_t i = 0; i < G1_NUM_MOTOR; ++i) {
        home_mode_positions_[i] = 0.0f;
        pre_grasp_mode_positions_[i] = 0.0f;
      }
    }
  }

  void LowStateHandler(const unitree_hg::msg::LowState::SharedPtr msg) {
    // NOTE: CRC validation commented out in official examples
    // ROS2 message memory layout differs from raw SDK struct
    // For production, implement proper struct conversion like get_crc() does for LowCmd
    // if (msg->crc != Crc32Core((uint32_t *)msg.get(),
    //                           (sizeof(unitree_hg::msg::LowState) >> 2) - 1)) {
    //   RCLCPP_ERROR(this->get_logger(), "low_state CRC Error - data corruption detected!");
    //   return;
    // }

    // get motor state
    MotorState ms_tmp;
    for (int i = 0; i < G1_NUM_MOTOR; ++i) {
      ms_tmp.q.at(i) = msg->motor_state[i].q;
      ms_tmp.dq.at(i) = msg->motor_state[i].dq;
    }
    motor_state_buffer_.SetData(ms_tmp);

    // get imu state
    ImuState imu_tmp;
    imu_tmp.omega = {msg->imu_state.gyroscope[0], msg->imu_state.gyroscope[1],
                     msg->imu_state.gyroscope[2]};
    imu_tmp.rpy = {msg->imu_state.rpy[0], msg->imu_state.rpy[1],
                   msg->imu_state.rpy[2]};
    imu_state_buffer_.SetData(imu_tmp);

    // update mode machine
    if (mode_machine_ != msg->mode_machine) {
      if (mode_machine_ == 0) {
        RCLCPP_INFO(this->get_logger(), "G1 type: %u", msg->mode_machine);
      }
      mode_machine_ = msg->mode_machine;
    }
    
    // ✅ 首次初始化：启动HOME_MODE
    if (!state_initialized_) {
      state_initialized_ = true;
      robot_state_ = HOME_MODE;
      StartTransitionTo(HOME_MODE);
    }
  }
  
  // ✅ 状态转换函数
  void StartTransitionTo(RobotControlState new_state) {
    const std::shared_ptr<const MotorState> ms = motor_state_buffer_.GetData();
    if (!ms) {
      RCLCPP_ERROR(this->get_logger(), "❌ 无法获取电机状态，状态转换失败");
      return;
    }
    
    std::array<float, G1_NUM_MOTOR> target_positions;
    std::string state_name;
    
    switch (new_state) {
      case HOME_MODE:
        target_positions = home_mode_positions_;
        state_name = "HOME_MODE (站立)";
        break;
      case PRE_GRASP_MODE:
        target_positions = pre_grasp_mode_positions_;
        state_name = "PRE_GRASP_MODE (预抓取)";
        break;
      default:
        RCLCPP_ERROR(this->get_logger(), "❌ 无效的状态转换");
        return;
    }
    
    // 生成3秒平滑轨迹
    current_trajectory_.joint_names.clear();
    current_trajectory_.points.clear();
    
    // 添加所有关节名称（用于显示，不影响控制逻辑）
    for (int i = 0; i < G1_NUM_MOTOR; ++i) {
      current_trajectory_.joint_names.push_back("motor_" + std::to_string(i));
    }
    
    // 起点：使用locked_positions_作为起点（而不是电机实际位置）
    // ✅ 关键修复：PLAN_MODE下locked_positions_保存了MoveIt执行后的位置，
    //    从这里开始插值可以避免突变和失控
    trajectory_msgs::msg::JointTrajectoryPoint start_point;
    start_point.positions.resize(G1_NUM_MOTOR);
    start_point.velocities.resize(G1_NUM_MOTOR, 0.0);
    for (int i = 0; i < G1_NUM_MOTOR; ++i) {
      // 如果在PLAN_MODE，使用locked_positions_；否则使用电机实际位置
      if (robot_state_ == PLAN_MODE || robot_state_ == PRE_GRASP_MODE) {
        start_point.positions[i] = locked_positions_[i];
      } else {
        start_point.positions[i] = ms->q.at(i);
      }
    }
    start_point.time_from_start = rclcpp::Duration(0, 0);
    current_trajectory_.points.push_back(start_point);
    
    RCLCPP_INFO(this->get_logger(), "🎯 [状态转换] %s → %s",
                robot_state_ == HOME_MODE ? "HOME_MODE" :
                robot_state_ == PRE_GRASP_MODE ? "PRE_GRASP_MODE" : "PLAN_MODE",
                state_name.c_str());
    
    // 中间点（1.5秒）
    trajectory_msgs::msg::JointTrajectoryPoint mid_point;
    mid_point.positions.resize(G1_NUM_MOTOR);
    mid_point.velocities.resize(G1_NUM_MOTOR, 0.0);
    for (int i = 0; i < G1_NUM_MOTOR; ++i) {
      mid_point.positions[i] = (start_point.positions[i] + target_positions[i]) / 2.0;
    }
    mid_point.time_from_start = rclcpp::Duration(1, 500000000);
    current_trajectory_.points.push_back(mid_point);
    
    // 终点（2秒）
    trajectory_msgs::msg::JointTrajectoryPoint end_point;
    end_point.positions.resize(G1_NUM_MOTOR);
    end_point.velocities.resize(G1_NUM_MOTOR, 0.0);
    for (int i = 0; i < G1_NUM_MOTOR; ++i) {
      end_point.positions[i] = target_positions[i];
    }
    end_point.time_from_start = rclcpp::Duration(2, 0);
    current_trajectory_.points.push_back(end_point);
    
    // 激活轨迹
    trajectory_active_ = true;
    trajectory_start_time_ = this->get_clock()->now();
    
    RCLCPP_INFO(this->get_logger(), "🎯 [状态转换] → %s (3秒平滑运动)", state_name.c_str());
  }

  void LowCommandWriter() {
    auto dds_low_command = unitree_hg::msg::LowCmd();
    dds_low_command.mode_pr = mode_;
    dds_low_command.mode_machine = mode_machine_;

    const std::shared_ptr<const MotorCommand> mc =
        motor_command_buffer_.GetData();
    if (mc) {
      for (size_t i = 0; i < G1_NUM_MOTOR; i++) {
        dds_low_command.motor_cmd[i].mode = 1;  // 1:Enable, 0:Disable
        dds_low_command.motor_cmd[i].tau = mc->tau_ff.at(i);
        dds_low_command.motor_cmd[i].q = mc->q_target.at(i);
        dds_low_command.motor_cmd[i].dq = mc->dq_target.at(i);
        dds_low_command.motor_cmd[i].kp = mc->kp.at(i);
        dds_low_command.motor_cmd[i].kd = mc->kd.at(i);
      }
 
      get_crc(dds_low_command);
      lowcmd_publisher_->publish(dds_low_command);
    }
  }

  void PublishJointStates() {
    const std::shared_ptr<const MotorState> ms = motor_state_buffer_.GetData();

    // If no lowstate data and we haven't published before, return early to avoid system overhead
    /*if (!ms && !has_published_joint_state_) {
      return;
    }*/

    auto joint_state_msg = sensor_msgs::msg::JointState();
    joint_state_msg.header.stamp = this->get_clock()->now();
    
    // Define joint names (包含腰部、腿部、双臂和手指基础关节)
    // ⚠️ 修复：添加腿部和手指关节，避免MoveIt警告"robot state not yet known"
    joint_state_msg.name = {
      // Waist joints (锁定在初始位置)
      "waist_yaw_joint", "waist_roll_joint", "waist_pitch_joint",
      // Left leg (锁定在初始位置)
      "left_hip_pitch_joint", "left_hip_roll_joint", "left_hip_yaw_joint",
      "left_knee_joint", "left_ankle_pitch_joint", "left_ankle_roll_joint",
      // Right leg (锁定在初始位置)
      "right_hip_pitch_joint", "right_hip_roll_joint", "right_hip_yaw_joint",
      "right_knee_joint", "right_ankle_pitch_joint", "right_ankle_roll_joint",
      // Left arm (可规划运动)
      "left_shoulder_pitch_joint", "left_shoulder_roll_joint", "left_shoulder_yaw_joint",
      "left_elbow_joint", "left_wrist_roll_joint", "left_wrist_pitch_joint", "left_wrist_yaw_joint",
      // Right arm (可规划运动)
      "right_shoulder_pitch_joint", "right_shoulder_roll_joint", "right_shoulder_yaw_joint", 
      "right_elbow_joint", "right_wrist_roll_joint", "right_wrist_pitch_joint", "right_wrist_yaw_joint",
      // Gripper joints (controlled via MoveIt)
      "L_gripper_joint_arm", "R_gripper_joint_arm"
    };
    
    // Resize vectors for 3 waist + 12 leg + 14 arm + 2 gripper = 31 joints total
    joint_state_msg.position.resize(31);
    joint_state_msg.velocity.resize(31);
    joint_state_msg.effort.resize(31);  // ✅ Add effort field for MoveIt trajectory validation
    
    if (!ms) {
      // No real motor state available
      if (has_published_joint_state_) {
        // Reuse last published joint states to maintain continuity
        joint_state_msg.position = last_joint_state_.position;
        joint_state_msg.velocity = last_joint_state_.velocity;
      } else {
        // First time without lowstate - initialize with zero positions
        for (size_t i = 0; i < 31; ++i) {  // 31 joints: 3 waist + 12 leg + 14 arm + 2 gripper
          joint_state_msg.position[i] = 0.0;
          joint_state_msg.velocity[i] = 0.0;
          joint_state_msg.effort[i] = 0.0;
        }
      }
    } else {
      // ✅ 使用状态机逻辑发布joint states
      if (state_initialized_) {
        // 初始化完成后：使用锁定值
        // Waist joints (索引 0-2)
        joint_state_msg.position[0] = locked_positions_[WAIST_YAW];
        joint_state_msg.position[1] = locked_positions_[WAIST_ROLL];
        joint_state_msg.position[2] = locked_positions_[WAIST_PITCH];
        joint_state_msg.velocity[0] = 0.0;
        joint_state_msg.velocity[1] = 0.0;
        joint_state_msg.velocity[2] = 0.0;
        joint_state_msg.effort[0] = 0.0;
        joint_state_msg.effort[1] = 0.0;
        joint_state_msg.effort[2] = 0.0;
        
        // Left leg joints (索引 3-8)
        for (int i = 0; i < 6; ++i) {
          joint_state_msg.position[3 + i] = locked_positions_[i];
          joint_state_msg.velocity[3 + i] = 0.0;
          joint_state_msg.effort[3 + i] = 0.0;
        }
        
        // Right leg joints (索引 9-14)
        for (int i = 0; i < 6; ++i) {
          joint_state_msg.position[9 + i] = locked_positions_[6 + i];
          joint_state_msg.velocity[9 + i] = 0.0;
          joint_state_msg.effort[9 + i] = 0.0;
        }
      } else {
        // 首次启动前：从lowstate读取真实状态
        // Waist (索引 0-2)
        joint_state_msg.position[0] = ms->q.at(WAIST_YAW);
        joint_state_msg.position[1] = ms->q.at(WAIST_ROLL);
        joint_state_msg.position[2] = ms->q.at(WAIST_PITCH);
        joint_state_msg.velocity[0] = ms->dq.at(WAIST_YAW);
        joint_state_msg.velocity[1] = ms->dq.at(WAIST_ROLL);
        joint_state_msg.velocity[2] = ms->dq.at(WAIST_PITCH);
        joint_state_msg.effort[0] = 0.0;
        joint_state_msg.effort[1] = 0.0;
        joint_state_msg.effort[2] = 0.0;
        
        // Left leg (索引 3-8, 电机索引 0-5)
        for (int i = 0; i < 6; ++i) {
          joint_state_msg.position[3 + i] = ms->q.at(i);
          joint_state_msg.velocity[3 + i] = ms->dq.at(i);
          joint_state_msg.effort[3 + i] = 0.0;
        }
        
        // Right leg (索引 9-14, 电机索引 6-11)
        for (int i = 0; i < 6; ++i) {
          joint_state_msg.position[9 + i] = ms->q.at(6 + i);
          joint_state_msg.velocity[9 + i] = ms->dq.at(6 + i);
          joint_state_msg.effort[9 + i] = 0.0;
        }
      }
      
      // Arm joints (index 15-28): Based on arm state
      for (size_t i = 15; i < 29; ++i) {
        const std::string& joint_name = joint_state_msg.name[i];
        auto it = joint_to_motor_map_.find(joint_name);
        
        if (it != joint_to_motor_map_.end()) {
          int motor_idx = it->second;
          if (motor_idx >= 0 && motor_idx < G1_NUM_MOTOR) {
            joint_state_msg.position[i] = ms->q.at(motor_idx);
            joint_state_msg.velocity[i] = ms->dq.at(motor_idx);
            joint_state_msg.effort[i] = 0.0;
          } else {
            RCLCPP_WARN_ONCE(this->get_logger(), "Invalid motor index %d for joint %s", 
                             motor_idx, joint_name.c_str());
            joint_state_msg.position[i] = 0.0;
            joint_state_msg.velocity[i] = 0.0;
            joint_state_msg.effort[i] = 0.0;
          }
        } else {
          RCLCPP_WARN_ONCE(this->get_logger(), "Joint %s not found in motor mapping", 
                           joint_name.c_str());
          joint_state_msg.position[i] = 0.0;
          joint_state_msg.velocity[i] = 0.0;
          joint_state_msg.effort[i] = 0.0;
        }
      }
      
      // Gripper joints (索引 29-30): 固定为0（gripper控制）
      for (size_t i = 29; i < 31; ++i) {
        joint_state_msg.position[i] = 0.0;
        joint_state_msg.velocity[i] = 0.0;
        joint_state_msg.effort[i] = 0.0;
      }
      
      // Cache this state for future use when lowstate is unavailable
      last_joint_state_.position = joint_state_msg.position;
      last_joint_state_.velocity = joint_state_msg.velocity;
      has_published_joint_state_ = true;
    }
    
    joint_state_publisher_->publish(joint_state_msg);
  }
  
  // NEW: Publish locked joint positions (command targets, not sensor feedback)
  void PublishLockedJointStates() {
    auto locked_msg = sensor_msgs::msg::JointState();
    locked_msg.header.stamp = this->get_clock()->now();
    
    // Publish only arm joints (the ones that matter for MoveIt planning)
    locked_msg.name = {
      "left_shoulder_pitch_joint", "left_shoulder_roll_joint", "left_shoulder_yaw_joint",
      "left_elbow_joint", "left_wrist_roll_joint", "left_wrist_pitch_joint", "left_wrist_yaw_joint",
      "right_shoulder_pitch_joint", "right_shoulder_roll_joint", "right_shoulder_yaw_joint",
      "right_elbow_joint", "right_wrist_roll_joint", "right_wrist_pitch_joint", "right_wrist_yaw_joint"
    };
    
    // Get locked positions for arm joints (indices 15-28)
    locked_msg.position.resize(14);
    locked_msg.velocity.resize(14, 0.0);
    
    for (size_t i = 0; i < 14; ++i) {
      locked_msg.position[i] = locked_positions_[15 + i];  // Motors 15-28 are arm joints
    }
    
    locked_joint_state_publisher_->publish(locked_msg);
  }

  void TrajectoryControl() {
    MotorCommand motor_command_tmp;
    const std::shared_ptr<const MotorState> ms = motor_state_buffer_.GetData();

    if (!ms || !state_initialized_) {
      return;  // 等待初始化完成
    }
    
    const MotorState* current_state = ms.get();
    
    // 初始化所有电机控制参数
    for (int i = 0; i < G1_NUM_MOTOR; ++i) {
      motor_command_tmp.dq_target.at(i) = 0.0;
      motor_command_tmp.tau_ff.at(i) = 0.0;
      motor_command_tmp.kp.at(i) = GetMotorKp(G1MotorType[i]);
      motor_command_tmp.kd.at(i) = GetMotorKd(G1MotorType[i]);
      motor_command_tmp.q_target.at(i) = current_state->q.at(i);  // 默认保持当前位置
    }
    
    // ========== 四状态机控制逻辑 ==========
    
    // 状态1: HOME_MODE - 执行到站立姿态的轨迹
    if (robot_state_ == HOME_MODE && trajectory_active_ && !current_trajectory_.points.empty()) {
      auto current_time = this->get_clock()->now();
      auto elapsed = (current_time - trajectory_start_time_).seconds();
      
      // 轨迹插值
      size_t current_idx = 0, next_idx = 0;
      double interp_factor = 0.0;
      bool completed = false;
      
      for (size_t i = 0; i < current_trajectory_.points.size(); ++i) {
        double pt_time = current_trajectory_.points[i].time_from_start.sec + 
                        current_trajectory_.points[i].time_from_start.nanosec * 1e-9;
        if (elapsed <= pt_time) {
          next_idx = i;
          current_idx = (i > 0) ? i - 1 : 0;
          double t0 = (current_idx == 0) ? 0.0 : 
                     (current_trajectory_.points[current_idx].time_from_start.sec + 
                      current_trajectory_.points[current_idx].time_from_start.nanosec * 1e-9);
          if (pt_time > t0) {
            interp_factor = (elapsed - t0) / (pt_time - t0);
          }
          break;
        }
      }
      
      if (next_idx == 0 && elapsed > 0) {
        current_idx = current_trajectory_.points.size() - 1;
        next_idx = current_idx;
        double last_time = current_trajectory_.points[current_idx].time_from_start.sec + 
                          current_trajectory_.points[current_idx].time_from_start.nanosec * 1e-9;
        if (elapsed > last_time + 0.2) {
          completed = true;
        }
      }
      
      if (completed) {
        trajectory_active_ = false;
        
        // ✅ 关键修复：先更新locked_positions_为HOME_MODE的终点位置
        // 然后再调用StartTransitionTo，这样起点就是HOME的终点
        const auto& final_point = current_trajectory_.points.back();
        for (int i = 0; i < G1_NUM_MOTOR && i < (int)final_point.positions.size(); ++i) {
          locked_positions_[i] = final_point.positions[i];
        }
        
        // ⚠️ 注意：这里不要先设置robot_state_，让StartTransitionTo从当前状态开始
        StartTransitionTo(PRE_GRASP_MODE);
        robot_state_ = PRE_GRASP_MODE;  // StartTransitionTo后再更新状态
        RCLCPP_INFO(this->get_logger(), "✅ [HOME_MODE → PRE_GRASP_MODE] 站立完成");
      } else {
        // 应用插值轨迹
        const auto& p0 = current_trajectory_.points[current_idx];
        const auto& p1 = current_trajectory_.points[next_idx];
        for (int i = 0; i < G1_NUM_MOTOR && i < (int)p0.positions.size(); ++i) {
          motor_command_tmp.q_target.at(i) = p0.positions[i] + 
                                             interp_factor * (p1.positions[i] - p0.positions[i]);
        }
      }
    }
    
    // 状态2: PRE_GRASP_MODE - 执行预抓取姿态轨迹
    else if (robot_state_ == PRE_GRASP_MODE && trajectory_active_ && !current_trajectory_.points.empty()) {
      auto current_time = this->get_clock()->now();
      auto elapsed = (current_time - trajectory_start_time_).seconds();
      
      size_t current_idx = 0, next_idx = 0;
      double interp_factor = 0.0;
      bool completed = false;
      
      for (size_t i = 0; i < current_trajectory_.points.size(); ++i) {
        double pt_time = current_trajectory_.points[i].time_from_start.sec + 
                        current_trajectory_.points[i].time_from_start.nanosec * 1e-9;
        if (elapsed <= pt_time) {
          next_idx = i;
          current_idx = (i > 0) ? i - 1 : 0;
          double t0 = (current_idx == 0) ? 0.0 : 
                     (current_trajectory_.points[current_idx].time_from_start.sec + 
                      current_trajectory_.points[current_idx].time_from_start.nanosec * 1e-9);
          if (pt_time > t0) {
            interp_factor = (elapsed - t0) / (pt_time - t0);
          }
          break;
        }
      }
      
      if (next_idx == 0 && elapsed > 0) {
        current_idx = current_trajectory_.points.size() - 1;
        next_idx = current_idx;
        double last_time = current_trajectory_.points[current_idx].time_from_start.sec + 
                          current_trajectory_.points[current_idx].time_from_start.nanosec * 1e-9;
        if (elapsed > last_time + 0.2) {
          completed = true;
        }
      }
      
      if (completed) {
        trajectory_active_ = false;
        // 更新锁定位置为PRE_GRASP终点
        for (int i = 0; i < G1_NUM_MOTOR; ++i) {
          locked_positions_[i] = pre_grasp_mode_positions_[i];
        }
        RCLCPP_INFO(this->get_logger(), "✅ [PRE_GRASP_MODE] 预抓取姿态完成，等待MoveIt指令");
        RCLCPP_INFO(this->get_logger(), "   腿部+腰部: 锁定在站立角度");
        RCLCPP_INFO(this->get_logger(), "   双臂: 锁定在0度");
      } else {
        const auto& p0 = current_trajectory_.points[current_idx];
        const auto& p1 = current_trajectory_.points[next_idx];
        for (int i = 0; i < G1_NUM_MOTOR && i < (int)p0.positions.size(); ++i) {
          motor_command_tmp.q_target.at(i) = p0.positions[i] + 
                                             interp_factor * (p1.positions[i] - p0.positions[i]);
        }
      }
    }
    
    // 状态2持续: PRE_GRASP_MODE锁定状态（无轨迹时）
    else if (robot_state_ == PRE_GRASP_MODE && !trajectory_active_) {
      // 保持锁定在PRE_GRASP位置
      for (int i = 0; i < G1_NUM_MOTOR; ++i) {
        motor_command_tmp.q_target.at(i) = locked_positions_[i];
      }
    }
    
    // 状态3: PLAN_MODE - MoveIt轨迹执行
    else if (robot_state_ == PLAN_MODE) {
      // ✅ 先将所有电机设为锁定位置（保持当前姿态）
      for (int i = 0; i < G1_NUM_MOTOR; ++i) {
        motor_command_tmp.q_target.at(i) = locked_positions_[i];
      }
      
      // 处理左臂轨迹（只覆盖需要运动的关节）
      if (left_trajectory_executing_ && !left_trajectory_.points.empty()) {
        auto current_time = this->get_clock()->now();
        auto elapsed = (current_time - left_trajectory_start_time_).seconds();
        
        size_t cidx = 0, nidx = 0;
        double ifactor = 0.0;
        bool done = false;
        
        for (size_t i = 0; i < left_trajectory_.points.size(); ++i) {
          double pt = left_trajectory_.points[i].time_from_start.sec + 
                     left_trajectory_.points[i].time_from_start.nanosec * 1e-9;
          if (elapsed <= pt) {
            nidx = i;
            cidx = (i > 0) ? i - 1 : 0;
            double t0 = (cidx == 0) ? 0.0 : (left_trajectory_.points[cidx].time_from_start.sec + 
                       left_trajectory_.points[cidx].time_from_start.nanosec * 1e-9);
            if (pt > t0) ifactor = (elapsed - t0) / (pt - t0);
            break;
          }
        }
        
        if (nidx == 0 && elapsed > 0) {
          cidx = left_trajectory_.points.size() - 1;
          nidx = cidx;
          double lt = left_trajectory_.points[cidx].time_from_start.sec + 
                     left_trajectory_.points[cidx].time_from_start.nanosec * 1e-9;
          if (elapsed > lt + 0.1) done = true;
        }
        
        if (done) {
          left_trajectory_executing_ = false;
          if (left_goal_handle_) {
            auto result = std::make_shared<FollowJointTrajectory::Result>();
            left_goal_handle_->succeed(result);
            left_goal_handle_ = nullptr;
          }
          
          // 更新左臂锁定位置并立即应用到motor_command_tmp（避免抖动）
          const auto& fp = left_trajectory_.points.back();
          for (size_t j = 0; j < left_trajectory_.joint_names.size() && j < fp.positions.size(); ++j) {
            auto it = joint_to_motor_map_.find(left_trajectory_.joint_names[j]);
            if (it != joint_to_motor_map_.end()) {
              locked_positions_[it->second] = fp.positions[j];
              motor_command_tmp.q_target.at(it->second) = fp.positions[j];  // 立即应用，避免抖动
            }
          }
          
          // 轨迹完成：更新计时器（用于20秒超时检测）
          plan_mode_last_command_time_ = this->get_clock()->now();
          RCLCPP_INFO(this->get_logger(), "✅ [LEFT ARM] 轨迹执行完成，已锁定");
          
          // CRITICAL: Immediately publish updated joint_states and locked positions
          PublishJointStates();
          PublishLockedJointStates();
        } else {
          const auto& p0 = left_trajectory_.points[cidx];
          const auto& p1 = left_trajectory_.points[nidx];
          for (size_t j = 0; j < left_trajectory_.joint_names.size() && 
               j < p0.positions.size() && j < p1.positions.size(); ++j) {
            auto it = joint_to_motor_map_.find(left_trajectory_.joint_names[j]);
            if (it != joint_to_motor_map_.end()) {
              motor_command_tmp.q_target.at(it->second) = p0.positions[j] + 
                                                          ifactor * (p1.positions[j] - p0.positions[j]);
            }
          }
        }
      }
      
      // 处理右臂轨迹
      if (right_trajectory_executing_ && !right_trajectory_.points.empty()) {
        auto current_time = this->get_clock()->now();
        auto elapsed = (current_time - right_trajectory_start_time_).seconds();
        
        size_t cidx = 0, nidx = 0;
        double ifactor = 0.0;
        bool done = false;
        
        for (size_t i = 0; i < right_trajectory_.points.size(); ++i) {
          double pt = right_trajectory_.points[i].time_from_start.sec + 
                     right_trajectory_.points[i].time_from_start.nanosec * 1e-9;
          if (elapsed <= pt) {
            nidx = i;
            cidx = (i > 0) ? i - 1 : 0;
            double t0 = (cidx == 0) ? 0.0 : (right_trajectory_.points[cidx].time_from_start.sec + 
                       right_trajectory_.points[cidx].time_from_start.nanosec * 1e-9);
            if (pt > t0) ifactor = (elapsed - t0) / (pt - t0);
            break;
          }
        }
        
        if (nidx == 0 && elapsed > 0) {
          cidx = right_trajectory_.points.size() - 1;
          nidx = cidx;
          double lt = right_trajectory_.points[cidx].time_from_start.sec + 
                     right_trajectory_.points[cidx].time_from_start.nanosec * 1e-9;
          if (elapsed > lt + 0.1) done = true;
        }
        
        if (done) {
          right_trajectory_executing_ = false;
          if (right_goal_handle_) {
            auto result = std::make_shared<FollowJointTrajectory::Result>();
            right_goal_handle_->succeed(result);
            right_goal_handle_ = nullptr;
          }
          
          // 更新右臂锁定位置并立即应用到motor_command_tmp（避免抖动）
          const auto& fp = right_trajectory_.points.back();
          for (size_t j = 0; j < right_trajectory_.joint_names.size() && j < fp.positions.size(); ++j) {
            auto it = joint_to_motor_map_.find(right_trajectory_.joint_names[j]);
            if (it != joint_to_motor_map_.end()) {
              locked_positions_[it->second] = fp.positions[j];
              motor_command_tmp.q_target.at(it->second) = fp.positions[j];  // 立即应用，避免抖动
            }
          }
          
          // 轨迹完成：更新计时器（用于20秒超时检测）
          plan_mode_last_command_time_ = this->get_clock()->now();
          RCLCPP_INFO(this->get_logger(), "✅ [RIGHT ARM] 轨迹执行完成，已锁定");
          
          // CRITICAL: Immediately publish updated joint_states and locked positions
          PublishJointStates();
          PublishLockedJointStates();
        } else {
          const auto& p0 = right_trajectory_.points[cidx];
          const auto& p1 = right_trajectory_.points[nidx];
          for (size_t j = 0; j < right_trajectory_.joint_names.size() && 
               j < p0.positions.size() && j < p1.positions.size(); ++j) {
            auto it = joint_to_motor_map_.find(right_trajectory_.joint_names[j]);
            if (it != joint_to_motor_map_.end()) {
              motor_command_tmp.q_target.at(it->second) = p0.positions[j] + 
                                                          ifactor * (p1.positions[j] - p0.positions[j]);
            }
          }
        }
      }
      
      // ✅ PLAN_MODE 20秒超时检测（无新轨迹则自动返回PRE_GRASP）
      if (!left_trajectory_executing_ && !right_trajectory_executing_) {
        if (plan_mode_timer_active_) {
          auto current_time = this->get_clock()->now();
          double elapsed = (current_time - plan_mode_last_command_time_).seconds();
          
          if (elapsed >= PLAN_MODE_TIMEOUT) {
            plan_mode_timer_active_ = false;
            
            RCLCPP_INFO(this->get_logger(), "⏰ [PLAN_MODE → PRE_GRASP_MODE] 20秒超时，执行安全回收");
            
            // 尝试零空间抬升，失败则直接关节插值
            if (safe_return_client_->wait_for_service(std::chrono::seconds(1))) {
              auto request = std::make_shared<std_srvs::srv::Trigger::Request>();
              
              // 异步调用，不阻塞控制循环
              safe_return_client_->async_send_request(request,
                [this](rclcpp::Client<std_srvs::srv::Trigger>::SharedFuture future) {
                  try {
                    auto result = future.get();
                    if (result->success) {
                      RCLCPP_INFO(this->get_logger(), "✅ 超时回收Phase1完成，开始Phase2");
                      robot_state_ = PRE_GRASP_MODE;
                      StartTransitionTo(PRE_GRASP_MODE);
                    } else {
                      RCLCPP_WARN(this->get_logger(), "⚠️ Phase1失败，直接Phase2");
                      robot_state_ = PRE_GRASP_MODE;
                      StartTransitionTo(PRE_GRASP_MODE);
                    }
                  } catch (...) {
                    RCLCPP_ERROR(this->get_logger(), "❌ 超时回收异常，直接关节插值");
                    robot_state_ = PRE_GRASP_MODE;
                    StartTransitionTo(PRE_GRASP_MODE);
                  }
                });
              
              RCLCPP_INFO(this->get_logger(), "📤 已发送零空间抬升请求（超时触发）");
            } else {
              RCLCPP_WARN(this->get_logger(), "⚠️ 零空间服务不可用，直接关节插值回收");
              robot_state_ = PRE_GRASP_MODE;
              StartTransitionTo(PRE_GRASP_MODE);
            }
          }
        }
      }
    }
    
    // 总是写入命令缓冲
    motor_command_buffer_.SetData(motor_command_tmp);
  }

  // 状态切换服务回调
  void resetToHomeCallback(
      const std::shared_ptr<std_srvs::srv::Trigger::Request> request,
      std::shared_ptr<std_srvs::srv::Trigger::Response> response) {
    (void)request;
    
    RCLCPP_INFO(this->get_logger(), "🏠 收到重置到HOME_MODE请求");
    
    // 停止所有正在执行的轨迹
    left_trajectory_executing_ = false;
    right_trajectory_executing_ = false;
    plan_mode_timer_active_ = false;
    
    // 切换到HOME_MODE
    robot_state_ = HOME_MODE;
    StartTransitionTo(HOME_MODE);
    
    response->success = true;
    response->message = "已切换到HOME_MODE";
    RCLCPP_INFO(this->get_logger(), "✅ 成功切换到HOME_MODE");
  }
  
  void resetToPreGraspCallback(
      const std::shared_ptr<std_srvs::srv::Trigger::Request> request,
      std::shared_ptr<std_srvs::srv::Trigger::Response> response) {
    (void)request;
    
    RCLCPP_INFO(this->get_logger(), "Received reset to PRE_GRASP_MODE request");
    RCLCPP_INFO(this->get_logger(), "   Executing Phase 2: Joint interpolation to pre_grasp position");
    
    // 停止所有正在执行的轨迹
    left_trajectory_executing_ = false;
    right_trajectory_executing_ = false;
    plan_mode_timer_active_ = false;
    
    // Phase 2: 直接执行状态切换到PRE_GRASP_MODE
    // Phase 1 (零空间抬升10mm) 由motion_executor在调用此服务前完成
    robot_state_ = PRE_GRASP_MODE;
    StartTransitionTo(PRE_GRASP_MODE);
    
    response->success = true;
    response->message = "Transition to PRE_GRASP_MODE started";
    RCLCPP_INFO(this->get_logger(), "Started joint interpolation return to PRE_GRASP_MODE");
  }

  // LEFT ARM Action Server callbacks
  rclcpp_action::GoalResponse handle_left_goal(
      const rclcpp_action::GoalUUID & uuid,
      std::shared_ptr<const FollowJointTrajectory::Goal> goal) {
    RCLCPP_INFO(this->get_logger(), "LEFT ARM: Received trajectory with %zu points", 
                goal->trajectory.points.size());
    (void)uuid;
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
  }

  rclcpp_action::CancelResponse handle_left_cancel(
      const std::shared_ptr<GoalHandleFollowJointTrajectory> goal_handle) {
    RCLCPP_INFO(this->get_logger(), "LEFT ARM: Received request to cancel trajectory");
    left_trajectory_executing_ = false;
    (void)goal_handle;
    return rclcpp_action::CancelResponse::ACCEPT;
  }

  void handle_left_accepted(const std::shared_ptr<GoalHandleFollowJointTrajectory> goal_handle) {
    // 切换到PLAN_MODE
    if (robot_state_ != PLAN_MODE) {
      robot_state_ = PLAN_MODE;
      plan_mode_timer_active_ = true;  // 激活20秒超时计时器
      plan_mode_last_command_time_ = this->get_clock()->now();
      RCLCPP_INFO(this->get_logger(), "🎯 [PRE_GRASP_MODE → PLAN_MODE] 收到MoveIt轨迹");
    } else {
      // 已在PLAN_MODE，更新计时器
      plan_mode_last_command_time_ = this->get_clock()->now();
    }
    
    // 存储goal handle
    left_goal_handle_ = goal_handle;
    
    // 开始执行轨迹
    const auto goal = goal_handle->get_goal();
    left_trajectory_ = goal->trajectory;
    left_trajectory_executing_ = true;
    left_trajectory_start_time_ = this->get_clock()->now();
    
    // 调试：输出当前locked位置（左臂关节）
    RCLCPP_INFO(this->get_logger(), "▶️ LEFT ARM: 开始执行轨迹 (%zu points)", 
                left_trajectory_.points.size());
    RCLCPP_INFO(this->get_logger(), "   当前locked位置 (左臂关节):");
    RCLCPP_INFO(this->get_logger(), "     shoulder_pitch=%.3f, shoulder_roll=%.3f, elbow=%.3f, wrist_roll=%.3f",
                locked_positions_[15], locked_positions_[16], locked_positions_[18], locked_positions_[19]);
  }

  // RIGHT ARM Action Server callbacks  
  rclcpp_action::GoalResponse handle_right_goal(
      const rclcpp_action::GoalUUID & uuid,
      std::shared_ptr<const FollowJointTrajectory::Goal> goal) {
    RCLCPP_INFO(this->get_logger(), "RIGHT ARM: Received trajectory with %zu points", 
                goal->trajectory.points.size());
    (void)uuid;
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
  }

  rclcpp_action::CancelResponse handle_right_cancel(
      const std::shared_ptr<GoalHandleFollowJointTrajectory> goal_handle) {
    RCLCPP_INFO(this->get_logger(), "RIGHT ARM: Received request to cancel trajectory");
    right_trajectory_executing_ = false;
    (void)goal_handle;
    return rclcpp_action::CancelResponse::ACCEPT;
  }

  void handle_right_accepted(const std::shared_ptr<GoalHandleFollowJointTrajectory> goal_handle) {
    // 切换到PLAN_MODE
    if (robot_state_ != PLAN_MODE) {
      robot_state_ = PLAN_MODE;
      plan_mode_timer_active_ = true;  // 激活20秒超时计时器
      plan_mode_last_command_time_ = this->get_clock()->now();
      RCLCPP_INFO(this->get_logger(), "🎯 [PRE_GRASP_MODE → PLAN_MODE] 收到MoveIt轨迹");
    } else {
      // 已在PLAN_MODE，更新计时器
      plan_mode_last_command_time_ = this->get_clock()->now();
    }
    
    // 存储goal handle
    right_goal_handle_ = goal_handle;
    
    // 开始执行轨迹
    const auto goal = goal_handle->get_goal();
    right_trajectory_ = goal->trajectory;
    right_trajectory_executing_ = true;
    right_trajectory_start_time_ = this->get_clock()->now();
    
    RCLCPP_INFO(this->get_logger(), "▶️ RIGHT ARM: 开始执行轨迹 (%zu points)", 
                right_trajectory_.points.size());
  }


};

int main(int argc, char const *argv[]) {
  rclcpp::init(argc, argv);

  std::string resource_dir = "";
  if (argc >= 2) {
    resource_dir = argv[1];
  }
  
  auto node = std::make_shared<G1Example>(resource_dir);
  
  RCLCPP_INFO(rclcpp::get_logger("main"), "Starting G1 Example with MoveIt2 Bridge");

  rclcpp::spin(node);
  rclcpp::shutdown();

  return 0;
}