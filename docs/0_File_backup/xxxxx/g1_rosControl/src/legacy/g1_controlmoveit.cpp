#include "g1_controlmoveit.hpp"
#include "g1_motion_planner.hpp"
#include "g1_moveitcomm.hpp"
#include <cmath>

namespace g1_control {

G1ControlMoveIt::G1ControlMoveIt(const rclcpp::NodeOptions& options)
  : Node("g1_controlmoveit", options)
{
  // ========== 参数声明（从YAML加载）==========
  this->declare_parameter<std::string>("active_arm", "left_arm");
  this->declare_parameter<double>("velocity_scaling", 0.5);
  this->declare_parameter<double>("acceleration_scaling", 0.5);
  this->declare_parameter<double>("planning_time", 10.0);
  this->declare_parameter<int>("planning_attempts", 5);
  this->declare_parameter<double>("orientation_tolerance", 0.05);
  this->declare_parameter<double>("approach_offset", 0.1);
  this->declare_parameter<double>("approach_wait_time", 3.0);
  this->declare_parameter<double>("final_approach_velocity", 0.1);
  
  active_arm_ = this->get_parameter("active_arm").as_string();

  RCLCPP_INFO(this->get_logger(), "🤖 G1 MoveIt Bridge Initializing...");
  RCLCPP_INFO(this->get_logger(), "  🦾 Active arm: %s", active_arm_.c_str());

  // ========== 延迟初始化MoveIt ==========
  RCLCPP_INFO(this->get_logger(), "⏳ Waiting for MoveIt initialization...");
  init_timer_ = this->create_wall_timer(
    std::chrono::milliseconds(100),
    std::bind(&G1ControlMoveIt::initializeMoveIt, this));
}

// ========== MoveIt初始化 ==========

void G1ControlMoveIt::initializeMoveIt()
{
  init_timer_->cancel();
  
  RCLCPP_INFO(this->get_logger(), "⚙️  Initializing MoveIt interfaces...");
  
  try {
    // 初始化MoveGroup接口
    left_arm_move_group_ = std::make_shared<moveit::planning_interface::MoveGroupInterface>(
      shared_from_this(), "left_arm");
    right_arm_move_group_ = std::make_shared<moveit::planning_interface::MoveGroupInterface>(
      shared_from_this(), "right_arm");

    left_arm_move_group_->setEndEffectorLink("L_gripper_tcp");
    right_arm_move_group_->setEndEffectorLink("R_gripper_tcp");
    
    RCLCPP_INFO(this->get_logger(), "  🔧 End effector links: L_gripper_tcp, R_gripper_tcp");

    // 初始化规划策略模块
    arm_planning_ = std::make_unique<G1MotionPlanner>(
      shared_from_this(), left_arm_move_group_, right_arm_move_group_);
    
    // 配置规划参数（从YAML加载）
    G1MotionPlanner::PlanningConfig planning_config;
    planning_config.velocity_scaling = this->get_parameter("velocity_scaling").as_double();
    planning_config.acceleration_scaling = this->get_parameter("acceleration_scaling").as_double();
    planning_config.planning_time = this->get_parameter("planning_time").as_double();
    planning_config.planning_attempts = this->get_parameter("planning_attempts").as_int();
    planning_config.orientation_tolerance = this->get_parameter("orientation_tolerance").as_double();
    planning_config.approach_offset = this->get_parameter("approach_offset").as_double();
    planning_config.approach_wait_time = this->get_parameter("approach_wait_time").as_double();
    planning_config.final_approach_velocity = this->get_parameter("final_approach_velocity").as_double();
    
    arm_planning_->setPlanningConfig(planning_config);
    arm_planning_->setPreferredArm(active_arm_);

    // 初始化通讯模块
    moveit_comm_ = std::make_unique<G1MoveItComm>(shared_from_this());
    moveit_comm_->setupServices();
    moveit_comm_->setupSubscriptions();
    
    // 设置通讯模块回调
    moveit_comm_->setExecutionCallback(
      std::bind(&G1ControlMoveIt::onExecutionStatusChanged, this, 
                std::placeholders::_1, std::placeholders::_2));

    RCLCPP_INFO(this->get_logger(), "✅ All modules initialized successfully!");
    
  } catch (const std::exception& e) {
    RCLCPP_ERROR(this->get_logger(), "❌ MoveIt init failed: %s", e.what());
  }
}

// ========== 回调函数 ==========

void G1ControlMoveIt::onExecutionStatusChanged(G1MoveItComm::ExecutionStatus status, const std::string& message) {
  // 转换状态枚举
  G1MoveItComm::ExecutionStatus exec_status = static_cast<G1MoveItComm::ExecutionStatus>(status);
  
  switch (exec_status) {
    case G1MoveItComm::ExecutionStatus::PLANNING:
      if (message.find("grasp") != std::string::npos) {
        executeGraspPlanning();
      } else if (message.find("home") != std::string::npos) {
        executeHomePlanning();
      }
      break;
    
    case G1MoveItComm::ExecutionStatus::SUCCESS:
      RCLCPP_INFO(this->get_logger(), "✅ Execution completed: %s", message.c_str());
      break;
    
    case G1MoveItComm::ExecutionStatus::FAILED:
      RCLCPP_ERROR(this->get_logger(), "❌ Execution failed: %s", message.c_str());
      break;
    
    default:
      break;
  }
}

// ========== 核心协调功能 ==========

bool G1ControlMoveIt::executeGraspPlanning() {
  if (!arm_planning_ || !moveit_comm_) {
    RCLCPP_ERROR(this->get_logger(), "❌ Modules not initialized!");
    return false;
  }
  
  RCLCPP_INFO(this->get_logger(), "🎯 Starting APPROACH-GRASP planning...");
  
  // 获取最新的抓取位姿
  auto target_pose = moveit_comm_->getLastGraspPose();
  if (!target_pose) {
    RCLCPP_ERROR(this->get_logger(), "❌ No grasp pose available!");
    return false;
  }
  
  RCLCPP_INFO(this->get_logger(), "📍 Target grasp pose: [%.3f, %.3f, %.3f] in %s",
              target_pose->pose.position.x, target_pose->pose.position.y, target_pose->pose.position.z,
              target_pose->header.frame_id.c_str());
  
  // 使用接近-抓取策略规划
  auto report = arm_planning_->planApproachAndGrasp(*target_pose);
  
  if (report.result == G1MotionPlanner::PlanningResult::SUCCESS) {
    RCLCPP_INFO(this->get_logger(), "✅ Approach-Grasp planning successful with %s", 
                report.successful_arm.c_str());
    
    // 1. 发布并执行接近轨迹 (Phase 1: 到approach位置)
    auto approach_plan = arm_planning_->getApproachPlan();
    size_t approach_points = approach_plan.trajectory_.joint_trajectory.points.size();
    RCLCPP_INFO(this->get_logger(), "📊 Phase 1 trajectory: %zu points", approach_points);
    
    if (approach_points == 0) {
      RCLCPP_ERROR(this->get_logger(), "❌ Phase 1 trajectory is empty!");
      return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "🚀 Phase 1: Sending approach trajectory...");
    bool success = moveit_comm_->publishTrajectory(approach_plan.trajectory_);
    
    if (!success) {
      RCLCPP_ERROR(this->get_logger(), "❌ Failed to publish Phase 1 trajectory - publishTrajectory returned false");
      return false;
    }
    
    // 2. 计算Phase 1轨迹的执行时间并等待其完成
    const auto& traj_points = approach_plan.trajectory_.joint_trajectory.points;
    if (traj_points.empty()) {
      RCLCPP_ERROR(this->get_logger(), "❌ Phase 1 trajectory has no points!");
      return false;
    }
    
    // 获取最后一个点的时间（轨迹总时长）
    const auto& last_point = traj_points.back();
    double trajectory_duration = last_point.time_from_start.sec + 
                                 last_point.time_from_start.nanosec * 1e-9;
    
    // 加上安全余量，确保轨迹完全执行完成
    double safety_margin = 0.5;  // 0.5秒余量
    double total_wait = trajectory_duration + safety_margin;
    
    RCLCPP_INFO(this->get_logger(), "⏳ Phase 1: Trajectory duration %.2fs, waiting %.2fs (with %.1fs margin) for execution to complete...", 
                trajectory_duration, total_wait, safety_margin);
    rclcpp::sleep_for(std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::duration<double>(total_wait)));
    
    RCLCPP_INFO(this->get_logger(), "✅ Phase 1: Trajectory execution completed (arrived at POST2)");
    
    // 3. 在approach位置等待设定的时间
    double approach_wait_time = this->get_parameter("approach_wait_time").as_double();
    RCLCPP_INFO(this->get_logger(), "⏳ Waiting %.1fs at approach position (POST2) before descending to POST1...", approach_wait_time);
    rclcpp::sleep_for(std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::duration<double>(approach_wait_time)));
    
    RCLCPP_INFO(this->get_logger(), "🚀 Phase 2: Starting final approach to grasp position...");
    
    // 3. 发布并执行最终接近轨迹 (Phase 2: 从approach下降到final grasp)
    auto final_plan = arm_planning_->getFinalApproachPlan();
    size_t final_points = final_plan.trajectory_.joint_trajectory.points.size();
    RCLCPP_INFO(this->get_logger(), "📊 Phase 2 trajectory: %zu points", final_points);
    
    // Debug: Print Phase 2 first point positions
    if (final_points > 0) {
      const auto& first_point = final_plan.trajectory_.joint_trajectory.points[0];
      RCLCPP_INFO(this->get_logger(), "   Phase 2 trajectory first point (starting position):");
      for (size_t i = 0; i < final_plan.trajectory_.joint_trajectory.joint_names.size() && i < first_point.positions.size(); ++i) {
        RCLCPP_INFO(this->get_logger(), "      %s: %.3f", 
                   final_plan.trajectory_.joint_trajectory.joint_names[i].c_str(),
                   first_point.positions[i]);
      }
    }
    
    if (final_points == 0) {
      RCLCPP_ERROR(this->get_logger(), "❌ Phase 2 trajectory is empty!");
      return false;
    }
    
    success = moveit_comm_->publishTrajectory(final_plan.trajectory_);
    
    if (!success) {
      RCLCPP_ERROR(this->get_logger(), "❌ Failed to publish Phase 2 trajectory");
      return false;
    }
    
    // 4. 计算Phase 2轨迹的执行时间并等待其完成
    const auto& final_traj_points = final_plan.trajectory_.joint_trajectory.points;
    if (!final_traj_points.empty()) {
      const auto& final_last_point = final_traj_points.back();
      double final_trajectory_duration = final_last_point.time_from_start.sec + 
                                         final_last_point.time_from_start.nanosec * 1e-9;
      
      double final_safety_margin = 0.5;
      double final_total_wait = final_trajectory_duration + final_safety_margin;
      
      RCLCPP_INFO(this->get_logger(), "⏳ Phase 2: Trajectory duration %.2fs, waiting %.2fs for execution to complete...", 
                  final_trajectory_duration, final_total_wait);
      rclcpp::sleep_for(std::chrono::duration_cast<std::chrono::nanoseconds>(
          std::chrono::duration<double>(final_total_wait)));
      
      RCLCPP_INFO(this->get_logger(), "✅ Phase 2: Final grasp trajectory execution completed (arrived at POST1)");
    }
    
    return true;
  } else {
    RCLCPP_ERROR(this->get_logger(), "❌ Approach-Grasp planning failed: %s", report.error_message.c_str());
    return false;
  }
}

bool G1ControlMoveIt::executeHomePlanning() {
  if (!arm_planning_ || !moveit_comm_) {
    RCLCPP_ERROR(this->get_logger(), "❌ Modules not initialized!");
    return false;
  }

  RCLCPP_INFO(this->get_logger(), "🏠 Starting home planning...");
  
  auto report = arm_planning_->planToNamedTarget("home");
  
  if (report.result == G1MotionPlanner::PlanningResult::SUCCESS) {
    // TODO: 处理双臂轨迹发布
    RCLCPP_INFO(this->get_logger(), "✅ Home planning successful!");
    return true;
  } else {
    RCLCPP_ERROR(this->get_logger(), "❌ Home planning failed: %s", report.error_message.c_str());
    return false;
  }
}



} // namespace g1_control

// ========== 主函数 ==========

int main(int argc, char** argv)
{
  rclcpp::init(argc, argv);

  auto node = std::make_shared<g1_control::G1ControlMoveIt>();

  rclcpp::executors::MultiThreadedExecutor executor;
  executor.add_node(node);

  RCLCPP_INFO(node->get_logger(), "🚀 G1 MoveIt Bridge running...");

  executor.spin();

  rclcpp::shutdown();
  return 0;
}
