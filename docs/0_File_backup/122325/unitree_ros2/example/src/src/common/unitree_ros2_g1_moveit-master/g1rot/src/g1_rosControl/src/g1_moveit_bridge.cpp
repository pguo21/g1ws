#include <yaml-cpp/yaml.h>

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

  rclcpp::Publisher<unitree_hg::msg::LowCmd>::SharedPtr lowcmd_publisher_;
  rclcpp::Subscription<unitree_hg::msg::LowState>::SharedPtr lowstate_subscriber_;
  rclcpp::TimerBase::SharedPtr command_writer_timer_;
  rclcpp::TimerBase::SharedPtr control_timer_;
  std::string resource_dir_;
  std::shared_ptr<unitree::robot::g1::MotionSwitchClient> client_;
  std::thread thread_;
  
  // MoveIt2 Integration - NEW
  using FollowJointTrajectory = control_msgs::action::FollowJointTrajectory;
  using GoalHandleFollowJointTrajectory = rclcpp_action::ServerGoalHandle<FollowJointTrajectory>;
  
  rclcpp_action::Server<FollowJointTrajectory>::SharedPtr action_server_;
  rclcpp_action::Server<FollowJointTrajectory>::SharedPtr right_action_server_;
  std::shared_ptr<GoalHandleFollowJointTrajectory> current_goal_handle_;
  
  std::vector<std::string> joint_names_;
  std::map<std::string, int> joint_to_motor_map_;
  trajectory_msgs::msg::JointTrajectory current_trajectory_;
  bool current_trajectory_executing_{false};
  rclcpp::Time trajectory_start_time_;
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

    current_trajectory_executing_ = false;
    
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
      lowstate_subscriber_ =
          this->create_subscription<unitree_hg::msg::LowState>(
              "lowstate", 10,
              [this](const unitree_hg::msg::LowState::SharedPtr msg) {
                LowStateHandler(msg);
              });
              
      // NEW: Create Action Servers for MoveIt2 trajectory following
      action_server_ = rclcpp_action::create_server<FollowJointTrajectory>(
        this,
        "/left_arm_controller/follow_joint_trajectory",
        std::bind(&G1Example::handle_goal, this, std::placeholders::_1, std::placeholders::_2),
        std::bind(&G1Example::handle_cancel, this, std::placeholders::_1),
        std::bind(&G1Example::handle_accepted, this, std::placeholders::_1));
        
      right_action_server_ = rclcpp_action::create_server<FollowJointTrajectory>(
        this,
        "/right_arm_controller/follow_joint_trajectory", 
        std::bind(&G1Example::handle_goal, this, std::placeholders::_1, std::placeholders::_2),
        std::bind(&G1Example::handle_cancel, this, std::placeholders::_1),
        std::bind(&G1Example::handle_accepted, this, std::placeholders::_1));

      // Initialize timers (original + new)
      command_writer_timer_ =
          this->create_wall_timer(2ms, [this] { LowCommandWriter(); });
      control_timer_ = this->create_wall_timer(2ms, [this] { TrajectoryControl(); });

      RCLCPP_INFO(this->get_logger(), "G1 Example Node with MoveIt2 Bridge Initialized");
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

  void ReportRPY() {
    const std::shared_ptr<const ImuState> imu_tmp_ptr =
        imu_state_buffer_.GetData();
    if (imu_tmp_ptr) {
      RCLCPP_INFO(this->get_logger(), "rpy: [%f, %f, %f]",
                  imu_tmp_ptr->rpy.at(0), imu_tmp_ptr->rpy.at(1),
                  imu_tmp_ptr->rpy.at(2));
    }
  }

  void LowStateHandler(const unitree_hg::msg::LowState::SharedPtr msg) {
    // if (msg->crc != Crc32Core((uint32_t *)msg.get(),  // NOLINT
    //                           (sizeof(unitree_hg::msg::LowState) >> 2) - 1))
    //                           {
    //   RCLCPP_ERROR(this->get_logger(), "low_state CRC Error");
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
  }

  void LowCommandWriter() {
    auto dds_low_command = unitree_hg::msg::LowCmd();
    dds_low_command.mode_pr = mode_;
    dds_low_command.mode_machine = mode_machine_;

    const std::shared_ptr<const MotorCommand> mc =
        motor_command_buffer_.GetData();
    if (mc) {
      // Debug: Log occasionally to confirm publishing
      static int pub_counter = 0;
      if (++pub_counter % 1000 == 0) {
        RCLCPP_INFO(this->get_logger(), "LowCommandWriter publishing to /lowcmd");
      }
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

  void TrajectoryControl() {
    // CRITICAL: Always execute and always write to buffer (like dual arm example)
    MotorCommand motor_command_tmp;
    const std::shared_ptr<const MotorState> ms = motor_state_buffer_.GetData();

    // If no real hardware, create simulated motor state
    MotorState simulated_state;
    const MotorState* current_state = nullptr;
    
    if (ms) {
      current_state = ms.get();
      // Debug: Log occasionally to confirm this function runs
      static int debug_counter = 0;
      if (++debug_counter % 1000 == 0) {
        RCLCPP_INFO(this->get_logger(), "TrajectoryControl: using real motor state");
      }
    } else {
      // Simulation mode: use zero positions
      for (int i = 0; i < G1_NUM_MOTOR; ++i) {
        simulated_state.q.at(i) = 0.0f;  // All joints at zero
        simulated_state.dq.at(i) = 0.0f;
      }
      current_state = &simulated_state;
      
      static int sim_counter = 0;
      if (++sim_counter % 1000 == 0) {
        RCLCPP_WARN(this->get_logger(), "TrajectoryControl: using simulated motor state (no /lowstate data)");
      }
    }

    if (current_state) {
      // ALWAYS initialize all motors first (ensures continuous publishing)
      for (int i = 0; i < G1_NUM_MOTOR; ++i) {
        // Default: hold current position for all motors (real or simulated)
        motor_command_tmp.q_target.at(i) = current_state->q.at(i);
        motor_command_tmp.dq_target.at(i) = 0.0;
        motor_command_tmp.tau_ff.at(i) = 0.0;
        motor_command_tmp.kp.at(i) = GetMotorKp(G1MotorType[i]);
        motor_command_tmp.kd.at(i) = GetMotorKd(G1MotorType[i]);
      }

      // If MoveIt2 trajectory active, override arm joints only
      if (current_trajectory_executing_ && !current_trajectory_.points.empty()) {
        auto current_time = this->get_clock()->now();
        auto elapsed = (current_time - trajectory_start_time_).seconds();
        
        // Find current trajectory point
        size_t frame_index = 0;
        for (size_t i = 0; i < current_trajectory_.points.size(); ++i) {
          double point_time = current_trajectory_.points[i].time_from_start.sec + 
                             current_trajectory_.points[i].time_from_start.nanosec * 1e-9;
          if (elapsed <= point_time) {
            frame_index = i;
            break;
          }
        }
        
        // Handle trajectory completion
        if (frame_index >= current_trajectory_.points.size()) {
          frame_index = current_trajectory_.points.size() - 1;
          double last_time = current_trajectory_.points[frame_index].time_from_start.sec + 
                            current_trajectory_.points[frame_index].time_from_start.nanosec * 1e-9;
          if (elapsed > last_time) {
            current_trajectory_executing_ = false;
            if (current_goal_handle_) {
              auto result = std::make_shared<FollowJointTrajectory::Result>();
              current_goal_handle_->succeed(result);
              current_goal_handle_ = nullptr;
            }
            RCLCPP_INFO(this->get_logger(), "MoveIt2 trajectory completed");
          }
        }

        // Apply trajectory positions to arm motors only
        const auto& point = current_trajectory_.points[frame_index];
        for (size_t j = 0; j < current_trajectory_.joint_names.size() && j < point.positions.size(); ++j) {
          const std::string& joint_name = current_trajectory_.joint_names[j];
          
          auto it = joint_to_motor_map_.find(joint_name);
          if (it != joint_to_motor_map_.end()) {
            int motor_idx = it->second;
            if (motor_idx >= LEFT_SHOULDER_PITCH && motor_idx < G1_NUM_MOTOR) {
              motor_command_tmp.q_target.at(motor_idx) = static_cast<float>(point.positions[j]);
            }
          }
        }
        
        // Log progress occasionally
        if (frame_index % 100 == 0) {
          RCLCPP_INFO(this->get_logger(), "MoveIt2 trajectory frame: %zu/%zu", 
                      frame_index, current_trajectory_.points.size());
        }
      }

      // CRITICAL: Always write to buffer - ensures continuous /lowcmd publishing
      motor_command_buffer_.SetData(motor_command_tmp);
    }
    // Note: removed else case - we always have current_state now (real or simulated)
  }

  // Action Server callback functions
  rclcpp_action::GoalResponse handle_goal(
      const rclcpp_action::GoalUUID & uuid,
      std::shared_ptr<const FollowJointTrajectory::Goal> goal) {
    RCLCPP_INFO(this->get_logger(), "Received trajectory with %zu points", 
                goal->trajectory.points.size());
    (void)uuid;
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
  }

  rclcpp_action::CancelResponse handle_cancel(
      const std::shared_ptr<GoalHandleFollowJointTrajectory> goal_handle) {
    RCLCPP_INFO(this->get_logger(), "Received request to cancel trajectory");
    current_trajectory_executing_ = false;
    (void)goal_handle;
    return rclcpp_action::CancelResponse::ACCEPT;
  }

  void handle_accepted(const std::shared_ptr<GoalHandleFollowJointTrajectory> goal_handle) {
    // Stop any current trajectory
    current_trajectory_executing_ = false;
    
    // Store the new goal handle
    current_goal_handle_ = goal_handle;
    
    // Start executing the new trajectory
    const auto goal = goal_handle->get_goal();
    current_trajectory_ = goal->trajectory;
    current_trajectory_executing_ = true;
    trajectory_start_time_ = this->get_clock()->now();
    
    RCLCPP_INFO(this->get_logger(), "Starting trajectory execution with %zu points", 
                current_trajectory_.points.size());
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