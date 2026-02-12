/******************************************************************************
 * G1 Motion Executor - 底层轨迹规划层
 * 
 * 架构定位: 运动原语层 / 技能层
 * 
 * 核心功能：
 * 1. 面向决策层的上层接口 (API)
 * 2. 调度 MoveIt，发布轨迹，监控执行
 * 3. 评分系统: IK可行性、Manipulability、距离评估
 * 4. 提供 /execute_grasp, /move_to_home 等运动原语
 * 
 * 输入接口：
 *   - /grasp_point: 目标抓取位姿
 *   - /locked_joint_states: controlros的locked位置
 *   - /debug/test_device: 调试用器械类型
 * 
 * 输出接口：
 *   - 发送轨迹到 Action Server
 *   - 调用 Back2GP_State / Back2Home_State 服务
 *   - 调用 /set_gripper 夹爪服务
 *****************************************************************************/

#include "g1_motion_executor.hpp"
#include <chrono>
#include <iomanip>
#include <thread>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <Eigen/Geometry>
#include <moveit/robot_state/robot_state.h>
#include <trajectory_msgs/msg/joint_trajectory_point.hpp>

namespace g1_control {

/******************************************************************************
 * 构造函数与初始化
 *****************************************************************************/

G1MotionExecutor::G1MotionExecutor(const rclcpp::NodeOptions& options)
    : Node("g1_motion_executor", options),
      current_status_(ExecutionStatus::IDLE),
      has_valid_grasp_pose_(false)
{
    RCLCPP_INFO(this->get_logger(), "============================================================");
    RCLCPP_INFO(this->get_logger(), "G1 Motion Executor - 底层轨迹规划层 启动中...");
    RCLCPP_INFO(this->get_logger(), "============================================================");
    
    // 加载配置参数
    loadConfigFromParams();
    
    // 延迟初始化MoveIt（等待其他节点启动）
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Waiting for MoveIt initialization...");
    init_timer_ = this->create_wall_timer(
        std::chrono::milliseconds(100),
        std::bind(&G1MotionExecutor::initializeMoveIt, this));
}

void G1MotionExecutor::loadConfigFromParams() {
    // 声明并设置默认值
    this->declare_parameter<double>("execution.default_timeout", 30.0);
    this->declare_parameter<double>("execution.approach_timeout", 15.0);
    this->declare_parameter<double>("execution.final_grasp_timeout", 10.0);
    this->declare_parameter<double>("execution.home_timeout", 20.0);
    this->declare_parameter<double>("execution.approach_wait_time", 3.0);
    this->declare_parameter<double>("execution.trajectory_safety_margin", 0.5);
    
    this->declare_parameter<int>("retry.max_attempts", 3);
    this->declare_parameter<double>("retry.retry_delay", 2.0);
    
    this->declare_parameter<std::string>("action_servers.left_arm", 
        "/left_arm_controller/follow_joint_trajectory");
    this->declare_parameter<std::string>("action_servers.right_arm", 
        "/right_arm_controller/follow_joint_trajectory");
    this->declare_parameter<double>("action_servers.connection_timeout", 5.0);
    
    this->declare_parameter<double>("monitoring.feedback_rate", 10.0);
    this->declare_parameter<double>("monitoring.position_tolerance", 0.01);
    this->declare_parameter<double>("monitoring.velocity_tolerance", 0.05);
    
    this->declare_parameter<double>("scoring.weight_manipulability", 0.6);
    this->declare_parameter<double>("scoring.weight_distance", 0.4);
    
    // 读取参数
    config_.default_timeout = this->get_parameter("execution.default_timeout").as_double();
    config_.approach_timeout = this->get_parameter("execution.approach_timeout").as_double();
    config_.final_grasp_timeout = this->get_parameter("execution.final_grasp_timeout").as_double();
    config_.home_timeout = this->get_parameter("execution.home_timeout").as_double();
    config_.approach_wait_time = this->get_parameter("execution.approach_wait_time").as_double();
    config_.trajectory_safety_margin = this->get_parameter("execution.trajectory_safety_margin").as_double();
    
    config_.max_retry_attempts = this->get_parameter("retry.max_attempts").as_int();
    config_.retry_delay = this->get_parameter("retry.retry_delay").as_double();
    
    config_.left_arm_action_server = this->get_parameter("action_servers.left_arm").as_string();
    config_.right_arm_action_server = this->get_parameter("action_servers.right_arm").as_string();
    config_.action_connection_timeout = this->get_parameter("action_servers.connection_timeout").as_double();
    
    config_.feedback_rate = this->get_parameter("monitoring.feedback_rate").as_double();
    config_.position_tolerance = this->get_parameter("monitoring.position_tolerance").as_double();
    config_.velocity_tolerance = this->get_parameter("monitoring.velocity_tolerance").as_double();
    
    config_.score_weight_manipulability = this->get_parameter("scoring.weight_manipulability").as_double();
    config_.score_weight_distance = this->get_parameter("scoring.weight_distance").as_double();
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Configuration loaded");
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   Timeouts - default:%.1fs, approach:%.1fs, grasp:%.1fs",
                config_.default_timeout, config_.approach_timeout, config_.final_grasp_timeout);
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   Scoring weights - manipulability:%.2f, distance:%.2f",
                config_.score_weight_manipulability, config_.score_weight_distance);
}

void G1MotionExecutor::initializeMoveIt() {
    init_timer_->cancel();
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Initializing MoveIt interfaces...");
    
    try {
        // 创建左右臂MoveGroup接口
        left_arm_move_group_ = std::make_shared<moveit::planning_interface::MoveGroupInterface>(
            shared_from_this(), "left_arm");
        right_arm_move_group_ = std::make_shared<moveit::planning_interface::MoveGroupInterface>(
            shared_from_this(), "right_arm");
        
        left_arm_move_group_->setEndEffectorLink("L_gripper_tcp");
        right_arm_move_group_->setEndEffectorLink("R_gripper_tcp");
        
        RCLCPP_INFO(this->get_logger(), "Executor INFO:   MoveGroup interfaces created");
        RCLCPP_INFO(this->get_logger(), "Executor INFO:   Left arm EEF: L_gripper_tcp");
        RCLCPP_INFO(this->get_logger(), "Executor INFO:   Right arm EEF: R_gripper_tcp");
        
        // 创建G1MotionPlanner
        motion_planner_ = std::make_unique<G1MotionPlanner>(
            shared_from_this(), left_arm_move_group_, right_arm_move_group_);
        
        motion_planner_->loadConfigFromParams("g1_motion_planner");
        
        RCLCPP_INFO(this->get_logger(), "Executor INFO:   Motion planner initialized");
        
        // 初始化Action Clients
        initializeActionClients();
        
        // 设置服务和订阅
        setupServices();
        setupSubscriptions();
        
        updateExecutionStatus(ExecutionStatus::IDLE, "All modules initialized");
        RCLCPP_INFO(this->get_logger(), "============================================================");
        RCLCPP_INFO(this->get_logger(), "Executor INFO: Initialization complete, ready for commands");
        RCLCPP_INFO(this->get_logger(), "============================================================");
        
    } catch (const std::exception& e) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Initialization failed: %s", e.what());
        updateExecutionStatus(ExecutionStatus::FAILED, e.what());
    }
}

void G1MotionExecutor::initializeActionClients() {
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Initializing Action Clients...");
    
    left_arm_action_client_ = rclcpp_action::create_client<FollowJointTrajectory>(
        this, config_.left_arm_action_server);
    right_arm_action_client_ = rclcpp_action::create_client<FollowJointTrajectory>(
        this, config_.right_arm_action_server);
    
    auto timeout = std::chrono::seconds(static_cast<int>(config_.action_connection_timeout));
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   Waiting for left arm action server...");
    if (!left_arm_action_client_->wait_for_action_server(timeout)) {
        RCLCPP_WARN(this->get_logger(), "Executor WARN:   Left arm action server not available");
    } else {
        RCLCPP_INFO(this->get_logger(), "Executor INFO:   Left arm action server connected");
    }
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   Waiting for right arm action server...");
    if (!right_arm_action_client_->wait_for_action_server(timeout)) {
        RCLCPP_WARN(this->get_logger(), "Executor WARN:   Right arm action server not available");
    } else {
        RCLCPP_INFO(this->get_logger(), "Executor INFO:   Right arm action server connected");
    }
}

void G1MotionExecutor::setupServices() {
    // 提供给上层的服务
    execute_grasp_service_ = this->create_service<std_srvs::srv::Trigger>(
        "/execute_grasp",
        std::bind(&G1MotionExecutor::executeGraspService, this,
                  std::placeholders::_1, std::placeholders::_2));
    
    move_to_home_service_ = this->create_service<std_srvs::srv::Trigger>(
        "/move_to_home",
        std::bind(&G1MotionExecutor::moveToHomeService, this,
                  std::placeholders::_1, std::placeholders::_2));
    
    safe_return_service_ = this->create_service<std_srvs::srv::Trigger>(
        "/execute_return_to_pre_grasp",
        std::bind(&G1MotionExecutor::executeReturnToPreGraspService, this,
                  std::placeholders::_1, std::placeholders::_2));
    
    // 调用controlros的服务客户端
    back_to_gp_state_client_ = this->create_client<std_srvs::srv::Trigger>("Back2GP_State");
    back_to_home_state_client_ = this->create_client<std_srvs::srv::Trigger>("Back2Home_State");
    
    // 夹爪控制客户端（连接到G1内部PC的服务）
    gripper_client_ = this->create_client<std_srvs::srv::SetBool>("/set_gripper");
    
    // IK计算客户端 (连接MoveIt MoveGroup)
    compute_ik_client_ = this->create_client<moveit_msgs::srv::GetPositionIK>("compute_ik");
    
    RCLCPP_INFO(this->get_logger(), "============================================================");
    RCLCPP_INFO(this->get_logger(), "Executor INFO: 服务接口注册完成");
    RCLCPP_INFO(this->get_logger(), "------------------------------------------------------------");
    RCLCPP_INFO(this->get_logger(), "  提供服务 (供 g1_control_task.py 调用):");
    RCLCPP_INFO(this->get_logger(), "    /execute_grasp              - 执行抓取");
    RCLCPP_INFO(this->get_logger(), "    /move_to_home               - 返回Home位置");
    RCLCPP_INFO(this->get_logger(), "    /execute_return_to_pre_grasp - 回退并重置状态");
    RCLCPP_INFO(this->get_logger(), "------------------------------------------------------------");
    RCLCPP_INFO(this->get_logger(), "  调用客户端 (连接 g1_controlros):");
    RCLCPP_INFO(this->get_logger(), "    Back2GP_State               - 切换到GP状态");
    RCLCPP_INFO(this->get_logger(), "    Back2Home_State             - 切换到Home状态");
    RCLCPP_INFO(this->get_logger(), "    /set_gripper                - 夹爪控制 (G1内部PC)");
    RCLCPP_INFO(this->get_logger(), "============================================================");
}

void G1MotionExecutor::setupSubscriptions() {
    // 接收抓取目标位姿
    grasp_pose_sub_ = this->create_subscription<geometry_msgs::msg::PoseStamped>(
        "/grasp_point", 10,
        std::bind(&G1MotionExecutor::graspPoseCallback, this, std::placeholders::_1));
    
    // 接收controlros的locked位置
    locked_joint_states_sub_ = this->create_subscription<sensor_msgs::msg::JointState>(
        "/locked_joint_states", 10,
        std::bind(&G1MotionExecutor::lockedJointStatesCallback, this, std::placeholders::_1));
    
    // 调试: 接收测试器械类型
    test_device_sub_ = this->create_subscription<std_msgs::msg::String>(
        "/debug/test_device", 10,
        std::bind(&G1MotionExecutor::testDeviceCallback, this, std::placeholders::_1));
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Subscriptions registered:");
    RCLCPP_INFO(this->get_logger(), "  /grasp_point           - 接收抓取位姿");
    RCLCPP_INFO(this->get_logger(), "  /locked_joint_states   - 接收locked位置 (用于safe return)");
    RCLCPP_INFO(this->get_logger(), "  /debug/test_device     - 调试: 测试器械抓取评估");
}

/******************************************************************************
 * 服务回调
 *****************************************************************************/

void G1MotionExecutor::executeGraspService(
    const std::shared_ptr<std_srvs::srv::Trigger::Request> /*request*/,
    std::shared_ptr<std_srvs::srv::Trigger::Response> response)
{
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Execute grasp service called");
    
    if (!motion_planner_) {
        response->success = false;
        response->message = "Motion planner not initialized (MoveIt pending)";
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Motion planner not ready");
        return;
    }

    if (!has_valid_grasp_pose_) {
        response->success = false;
        response->message = "No valid grasp pose available";
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: No valid grasp pose");
        return;
    }
    
    bool success = executeGraspPlanning();
    
    response->success = success;
    response->message = success ? "Grasp execution completed" : "Grasp execution failed";
}

void G1MotionExecutor::moveToHomeService(
    const std::shared_ptr<std_srvs::srv::Trigger::Request> /*request*/,
    std::shared_ptr<std_srvs::srv::Trigger::Response> response)
{
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Move to home service called");
    
    if (!motion_planner_) {
        response->success = false;
        response->message = "Motion planner not initialized";
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Motion planner not ready");
        return;
    }

    bool success = executeHomePlanning();
    
    response->success = success;
    response->message = success ? "Home movement completed" : "Home movement failed";
}

void G1MotionExecutor::executeReturnToPreGraspService(
    const std::shared_ptr<std_srvs::srv::Trigger::Request> /*request*/,
    std::shared_ptr<std_srvs::srv::Trigger::Response> response)
{
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Execute return to pre-grasp service called");
    
    if (!motion_planner_) {
        response->success = false;
        response->message = "Motion planner not initialized";
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Motion planner not ready");
        return;
    }

    bool success = executeReturnToPreGraspPlanning();
    
    response->success = success;
    response->message = success ? "Return to pre-grasp completed" : "Return to pre-grasp failed";
}

/******************************************************************************
 * 话题回调
 ******************************************************************************/

void G1MotionExecutor::graspPoseCallback(const geometry_msgs::msg::PoseStamped::SharedPtr msg) {
    std::lock_guard<std::mutex> lock(grasp_pose_mutex_);
    
    last_grasp_pose_ = msg;
    has_valid_grasp_pose_ = true;
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Received grasp pose [%.3f, %.3f, %.3f] in %s",
                msg->pose.position.x, msg->pose.position.y, msg->pose.position.z,
                msg->header.frame_id.c_str());
}

void G1MotionExecutor::lockedJointStatesCallback(const sensor_msgs::msg::JointState::SharedPtr msg) {
    std::lock_guard<std::mutex> lock(locked_joint_state_mutex_);
    cached_locked_joint_state_ = msg;
}

void G1MotionExecutor::testDeviceCallback(const std_msgs::msg::String::SharedPtr msg) {
    RCLCPP_INFO(this->get_logger(), "============================================================");
    RCLCPP_INFO(this->get_logger(), "[DEBUG] Received test device: %s", msg->data.c_str());
    RCLCPP_INFO(this->get_logger(), "============================================================");
    
    testDeviceGrasp(msg->data);
}

/******************************************************************************
 * 核心执行流程
 *****************************************************************************/

bool G1MotionExecutor::executeGraspPlanning() {
    RCLCPP_INFO(this->get_logger(), "============================================================");
    RCLCPP_INFO(this->get_logger(), "[GRASP] Starting grasp execution...");
    RCLCPP_INFO(this->get_logger(), "============================================================");
    
    updateExecutionStatus(ExecutionStatus::PLANNING, "Planning grasp");
    
    std::shared_ptr<geometry_msgs::msg::PoseStamped> target_pose;
    {
        std::lock_guard<std::mutex> lock(grasp_pose_mutex_);
        target_pose = last_grasp_pose_;
    }
    
    if (!target_pose) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: No grasp pose available");
        updateExecutionStatus(ExecutionStatus::FAILED, "No grasp pose");
        return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "[GRASP] Target: [%.3f, %.3f, %.3f]",
                target_pose->pose.position.x, target_pose->pose.position.y, target_pose->pose.position.z);
    
    // Evaluate to select arm
    auto candidate = evaluateSingleCandidate(*target_pose);
    if (!candidate.ik_feasible) {
        RCLCPP_ERROR(this->get_logger(), "[GRASP] IK/Feasibility Check Failed: %s", candidate.error_message.c_str());
        updateExecutionStatus(ExecutionStatus::FAILED, "IK Check Failed");
        return false;
    }

    std::string arm_name = candidate.preferred_arm;
    RCLCPP_INFO(this->get_logger(), "[GRASP] Selected arm: %s (Score: %.2f)", arm_name.c_str(), candidate.score);

    // Plan directly to target
    auto report = motion_planner_->planJointSpace(arm_name, *target_pose);
    
    if (report.result != G1MotionPlanner::PlanningResult::SUCCESS) {
        RCLCPP_ERROR(this->get_logger(), "[GRASP] Planning FAILED: %s", report.error_message.c_str());
        updateExecutionStatus(ExecutionStatus::FAILED, report.error_message);
        return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "[GRASP] Planning SUCCESS");
    
    // Execute
    auto plan = motion_planner_->getLastSuccessfulPlan();
    RCLCPP_INFO(this->get_logger(), "[GRASP] Executing trajectory (%zu points)...",
                plan.trajectory_.joint_trajectory.points.size());
    
    if (!executeTrajectory(plan, arm_name, config_.default_timeout)) {
        RCLCPP_ERROR(this->get_logger(), "[GRASP] Execution FAILED");
        updateExecutionStatus(ExecutionStatus::FAILED, "Execution failed");
        return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "============================================================");
    RCLCPP_INFO(this->get_logger(), "[GRASP] ✓ Grasp movement completed successfully!");
    RCLCPP_INFO(this->get_logger(), "============================================================");
    
    updateExecutionStatus(ExecutionStatus::SUCCESS, "Grasp completed");
    return true;
}

bool G1MotionExecutor::executeHomePlanning() {
    RCLCPP_INFO(this->get_logger(), "============================================================");
    RCLCPP_INFO(this->get_logger(), "[HOME] Starting home movement...");
    RCLCPP_INFO(this->get_logger(), "============================================================");
    
    updateExecutionStatus(ExecutionStatus::PLANNING, "Planning home movement");
    
    auto report = motion_planner_->planToNamedTarget("home");
    
    if (report.result != G1MotionPlanner::PlanningResult::SUCCESS) {
        RCLCPP_ERROR(this->get_logger(), "[HOME] Planning FAILED: %s", report.error_message.c_str());
        updateExecutionStatus(ExecutionStatus::FAILED, report.error_message);
        return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "[HOME] Planning SUCCESS");
    
    auto plan = motion_planner_->getLastSuccessfulPlan();
    std::string arm_name = motion_planner_->getLastSuccessfulArm();
    
    if (!executeTrajectory(plan, arm_name, config_.home_timeout)) {
        RCLCPP_ERROR(this->get_logger(), "[HOME] Execution FAILED");
        return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "============================================================");
    RCLCPP_INFO(this->get_logger(), "[HOME] ✓ Movement completed successfully!");
    RCLCPP_INFO(this->get_logger(), "============================================================");
    
    updateExecutionStatus(ExecutionStatus::SUCCESS, "Home completed");
    return true;
}

bool G1MotionExecutor::executeReturnToPreGraspPlanning() {
    RCLCPP_INFO(this->get_logger(), "============================================================");
    RCLCPP_INFO(this->get_logger(), "[RETURN] Starting return to pre-grasp...");
    RCLCPP_INFO(this->get_logger(), "============================================================");
    
    updateExecutionStatus(ExecutionStatus::PLANNING, "Planning return to pre-grasp");
    
    // 检查locked_joint_states
    sensor_msgs::msg::JointState::SharedPtr locked_joint_state;
    bool has_locked_state = false;
    {
        std::lock_guard<std::mutex> lock(locked_joint_state_mutex_);
        if (cached_locked_joint_state_) {
            locked_joint_state = cached_locked_joint_state_;
            has_locked_state = true;
        }
    }
    
    // ========== Step 1: Cartesian Lift ==========
    if (has_locked_state) {
        RCLCPP_INFO(this->get_logger(), "[RETURN] Planning Cartesian lift (30mm)...");
        
        auto report = motion_planner_->planReturnToPreGraspTask(locked_joint_state, 0.030);
        
        if (report.result != G1MotionPlanner::PlanningResult::SUCCESS) {
            RCLCPP_ERROR(this->get_logger(), "[RETURN] Lift Planning FAILED: %s", report.error_message.c_str());
            updateExecutionStatus(ExecutionStatus::FAILED, report.error_message);
            return false;
        }
        
        RCLCPP_INFO(this->get_logger(), "[RETURN] Lift Planning SUCCESS");
        
        auto lift_plan = motion_planner_->getLastSuccessfulPlan();
        std::string active_arm = report.successful_arm;
        
        if (!executeTrajectory(lift_plan, active_arm, config_.default_timeout)) {
            RCLCPP_ERROR(this->get_logger(), "[RETURN] Lift Execution FAILED");
            updateExecutionStatus(ExecutionStatus::FAILED, "Lift execution failed");
            return false;
        }
        
        RCLCPP_INFO(this->get_logger(), "[RETURN] ✓ Cartesian lift completed");
        rclcpp::sleep_for(std::chrono::seconds(1));
    } else {
        RCLCPP_WARN(this->get_logger(), "[RETURN] Skipped lift (no locked_joint_states)");
    }
    
    // ========== Step 2: Trigger controlros joint interpolation ==========
    RCLCPP_INFO(this->get_logger(), "[RETURN] Triggering joint interpolation to PRE_GRASP_MODE...");
    
    if (!back_to_gp_state_client_->wait_for_service(std::chrono::seconds(2))) {
        RCLCPP_ERROR(this->get_logger(), "[RETURN] Back2GP_State service not available");
        updateExecutionStatus(ExecutionStatus::FAILED, "Service unavailable");
        return false;
    }
    
    auto reset_request = std::make_shared<std_srvs::srv::Trigger::Request>();
    back_to_gp_state_client_->async_send_request(reset_request);
    
    RCLCPP_INFO(this->get_logger(), "============================================================");
    RCLCPP_INFO(this->get_logger(), "[RETURN] ✓ Return to pre-grasp triggered!");
    RCLCPP_INFO(this->get_logger(), "============================================================");
    
    updateExecutionStatus(ExecutionStatus::SUCCESS, "Return to pre-grasp triggered");
    return true;
}

/******************************************************************************
 * 评分系统 (Scoring System)
 *****************************************************************************/

GraspCandidate G1MotionExecutor::evaluateSingleCandidate(const geometry_msgs::msg::PoseStamped& pose) {
    GraspCandidate candidate;
    candidate.pose = pose;
    candidate.score = 0.0;
    candidate.ik_feasible = false;
    candidate.manipulability = 0.0;
    candidate.distance_to_current = 0.0;
    candidate.preferred_arm = "none";
    candidate.error_message = "";
    
    // 尝试两个手臂的IK
    double left_manip = computeManipulability("left_arm", pose);
    double right_manip = computeManipulability("right_arm", pose);
    
    // 选择可操作度更高的手臂
    if (left_manip > 0 || right_manip > 0) {
        candidate.ik_feasible = true;
        
        if (left_manip >= right_manip) {
            candidate.preferred_arm = "left_arm";
            candidate.manipulability = left_manip;
        } else {
            candidate.preferred_arm = "right_arm";
            candidate.manipulability = right_manip;
        }
        
        // 计算距离（简化：使用位置到原点的距离）
        candidate.distance_to_current = std::sqrt(
            pose.pose.position.x * pose.pose.position.x +
            pose.pose.position.y * pose.pose.position.y +
            pose.pose.position.z * pose.pose.position.z
        );
        
        // 计算综合评分
        // 归一化可操作度 (假设最大值约0.1)
        double norm_manip = std::min(candidate.manipulability / 0.1, 1.0);
        // 归一化距离 (假设最大距离0.8m，距离越近越好)
        double norm_dist = 1.0 - std::min(candidate.distance_to_current / 0.8, 1.0);
        
        candidate.score = config_.score_weight_manipulability * norm_manip +
                          config_.score_weight_distance * norm_dist;
    } else {
        candidate.error_message = "IK failed for both arms";
    }
    
    return candidate;
}

std::vector<GraspCandidate> G1MotionExecutor::evaluateGraspCandidates(
    const std::vector<geometry_msgs::msg::PoseStamped>& poses) {
    
    std::vector<GraspCandidate> candidates;
    candidates.reserve(poses.size());
    
    for (const auto& pose : poses) {
        candidates.push_back(evaluateSingleCandidate(pose));
    }
    
    // 按分数降序排列
    std::sort(candidates.begin(), candidates.end(),
              [](const GraspCandidate& a, const GraspCandidate& b) {
                  return a.score > b.score;
              });
    
    return candidates;
}

double G1MotionExecutor::computeManipulability(const std::string& arm_name,
                                                const geometry_msgs::msg::PoseStamped& pose) {
    // 使用MoveIt服务计算IK
    auto request = std::make_shared<moveit_msgs::srv::GetPositionIK::Request>();
    request->ik_request.group_name = arm_name;
    request->ik_request.pose_stamped = pose;
    request->ik_request.timeout = rclcpp::Duration::from_seconds(0.1);
    request->ik_request.avoid_collisions = true;
    
    // 检查服务是否可用 (非阻塞检查)
    if (!compute_ik_client_->service_is_ready()) {
        // 尝试等待一小段时间，但在回调中不能长时间阻塞
        if (!compute_ik_client_->wait_for_service(std::chrono::milliseconds(200))) {
            RCLCPP_DEBUG(this->get_logger(), "IK service not ready");
            return 0.0;
        }
    }

    // 异步调用并等待结果 (注意: 在回调中阻塞等待可能存在风险，但MultiThreadedExecutor通常可以处理)
    // 更好的方式是纯异步回调，但这会破坏当前的顺序评估逻辑
    auto result_future = compute_ik_client_->async_send_request(request);
    
    if (result_future.wait_for(std::chrono::seconds(1)) != std::future_status::ready) {
        RCLCPP_WARN(this->get_logger(), "IK service call timeout");
        return 0.0;
    }
    
    auto response = result_future.get();
    if (response->error_code.val != moveit_msgs::msg::MoveItErrorCodes::SUCCESS) {
        // IK无解
        return 0.0;
    }

    // 更新 RobotState 以计算可操作度
    auto& move_group = (arm_name == "left_arm") ? *left_arm_move_group_ : *right_arm_move_group_;
    auto robot_state = move_group.getCurrentState(); 
    if (!robot_state) return 0.0;

    // 应用IK解到RobotState
    for(size_t i=0; i<response->solution.joint_state.name.size(); ++i) {
        const auto& name = response->solution.joint_state.name[i];
        double value = response->solution.joint_state.position[i];
        robot_state->setJointPositions(name, &value);
    }
    robot_state->update();

    // 计算可操作度 (Yoshikawa's manipulability)
    const moveit::core::JointModelGroup* joint_model_group = robot_state->getJointModelGroup(arm_name);
    if (!joint_model_group) return 0.0;

    Eigen::MatrixXd jacobian;
    if (!robot_state->getJacobian(joint_model_group, 
                                   robot_state->getLinkModel(move_group.getEndEffectorLink()),
                                   Eigen::Vector3d::Zero(), jacobian)) {
        return 0.0;
    }
    
    Eigen::MatrixXd JJt = jacobian * jacobian.transpose();
    return std::sqrt(JJt.determinant());
}

void G1MotionExecutor::printEvaluationReport(const std::vector<GraspCandidate>& candidates,
                                              const std::string& device_name) {
    RCLCPP_INFO(this->get_logger(), "");
    RCLCPP_INFO(this->get_logger(), "╔════════════════════════════════════════════════════════════╗");
    RCLCPP_INFO(this->get_logger(), "║        GRASP CANDIDATE EVALUATION REPORT                   ║");
    RCLCPP_INFO(this->get_logger(), "╠════════════════════════════════════════════════════════════╣");
    RCLCPP_INFO(this->get_logger(), "║  Device: %-48s ║", device_name.c_str());
    RCLCPP_INFO(this->get_logger(), "║  Candidates evaluated: %-35zu ║", candidates.size());
    RCLCPP_INFO(this->get_logger(), "╠════════════════════════════════════════════════════════════╣");
    RCLCPP_INFO(this->get_logger(), "║  #  │ Score │  IK  │ Manip  │ Dist  │   Arm   │  Position  ║");
    RCLCPP_INFO(this->get_logger(), "╠════════════════════════════════════════════════════════════╣");
    
    int best_idx = -1;
    double best_score = -1.0;
    
    for (size_t i = 0; i < candidates.size(); ++i) {
        const auto& c = candidates[i];
        
        std::string ik_status = c.ik_feasible ? " ✓ " : " ✗ ";
        std::string arm_short = c.preferred_arm == "left_arm" ? "LEFT" : 
                                (c.preferred_arm == "right_arm" ? "RIGHT" : "N/A");
        
        char pos_str[32];
        snprintf(pos_str, sizeof(pos_str), "[%.2f,%.2f,%.2f]",
                 c.pose.pose.position.x, c.pose.pose.position.y, c.pose.pose.position.z);
        
        // 标记最佳候选
        std::string marker = "";
        if (c.ik_feasible && c.score > best_score) {
            best_score = c.score;
            best_idx = static_cast<int>(i);
        }
        
        RCLCPP_INFO(this->get_logger(), "║  %zu  │ %.3f │ %s │ %.4f │ %.3f │ %-5s   │ %-10s ║",
                    i + 1, c.score, ik_status.c_str(), c.manipulability, 
                    c.distance_to_current, arm_short.c_str(), pos_str);
        
        if (!c.ik_feasible) {
            RCLCPP_INFO(this->get_logger(), "║      └─ Error: %-41s ║", c.error_message.c_str());
        }
    }
    
    RCLCPP_INFO(this->get_logger(), "╠════════════════════════════════════════════════════════════╣");
    
    if (best_idx >= 0) {
        const auto& best = candidates[best_idx];
        RCLCPP_INFO(this->get_logger(), "║  ★ BEST CANDIDATE: #%d                                     ║", best_idx + 1);
        RCLCPP_INFO(this->get_logger(), "║    Score: %.3f | Arm: %-5s | Manipulability: %.4f       ║",
                    best.score, best.preferred_arm.c_str(), best.manipulability);
    } else {
        RCLCPP_INFO(this->get_logger(), "║  ✗ NO FEASIBLE CANDIDATES FOUND                            ║");
    }
    
    RCLCPP_INFO(this->get_logger(), "╚════════════════════════════════════════════════════════════╝");
    RCLCPP_INFO(this->get_logger(), "");
}

/******************************************************************************
 * 调试功能
 *****************************************************************************/

void G1MotionExecutor::testDeviceGrasp(const std::string& device_name) {
    RCLCPP_INFO(this->get_logger(), "[DEBUG] Testing device: %s", device_name.c_str());
    
    // 生成模拟抓取点
    auto mock_poses = generateMockGraspPoses(device_name);
    
    if (mock_poses.empty()) {
        RCLCPP_WARN(this->get_logger(), "[DEBUG] No mock poses generated for device: %s", device_name.c_str());
        return;
    }
    
    RCLCPP_INFO(this->get_logger(), "[DEBUG] Generated %zu mock grasp poses", mock_poses.size());
    
    // 评估所有候选点
    auto candidates = evaluateGraspCandidates(mock_poses);
    
    // 打印评估报告
    printEvaluationReport(candidates, device_name);
    
    // 如果有可行候选，尝试规划到最佳点（不执行）
    if (!candidates.empty() && candidates[0].ik_feasible) {
        RCLCPP_INFO(this->get_logger(), "[DEBUG] Attempting planning to best candidate...");
        
        // 保存最佳候选点到grasp_pose（供后续execute_grasp使用）
        {
            std::lock_guard<std::mutex> lock(grasp_pose_mutex_);
            last_grasp_pose_ = std::make_shared<geometry_msgs::msg::PoseStamped>(candidates[0].pose);
            has_valid_grasp_pose_ = true;
        }
        
        RCLCPP_INFO(this->get_logger(), "[DEBUG] Best candidate saved to /grasp_point cache");
        RCLCPP_INFO(this->get_logger(), "[DEBUG] You can now call /execute_grasp to execute");
    }
}

std::vector<geometry_msgs::msg::PoseStamped> G1MotionExecutor::generateMockGraspPoses(
    const std::string& device_name) {
    
    std::vector<geometry_msgs::msg::PoseStamped> poses;
    
    // 基础位姿模板
    geometry_msgs::msg::PoseStamped base_pose;
    base_pose.header.frame_id = "torso_link";
    base_pose.header.stamp = this->now();
    
    // 默认姿态（手掌朝下）
    base_pose.pose.orientation.x = 0.0;
    base_pose.pose.orientation.y = 0.707;
    base_pose.pose.orientation.z = 0.0;
    base_pose.pose.orientation.w = 0.707;
    
    // 根据器械类型生成不同的候选点
    if (device_name == "beaker" || device_name == "烧杯") {
        // 烧杯：桌面物体，5个候选点（不同角度）
        std::vector<std::array<double, 3>> positions = {
            {0.35, 0.15, 0.10},   // 前方偏左
            {0.35, 0.10, 0.10},   // 前方中间偏左
            {0.35, 0.05, 0.10},   // 前方中间
            {0.35, -0.05, 0.10},  // 前方中间偏右
            {0.35, -0.15, 0.10},  // 前方偏右
        };
        
        for (const auto& pos : positions) {
            geometry_msgs::msg::PoseStamped pose = base_pose;
            pose.pose.position.x = pos[0];
            pose.pose.position.y = pos[1];
            pose.pose.position.z = pos[2];
            poses.push_back(pose);
        }
    }
    else if (device_name == "bottle" || device_name == "试剂瓶") {
        // 试剂瓶：较高的物体
        std::vector<std::array<double, 3>> positions = {
            {0.30, 0.20, 0.15},
            {0.30, 0.10, 0.15},
            {0.30, 0.00, 0.15},
            {0.30, -0.10, 0.15},
            {0.30, -0.20, 0.15},
        };
        
        for (const auto& pos : positions) {
            geometry_msgs::msg::PoseStamped pose = base_pose;
            pose.pose.position.x = pos[0];
            pose.pose.position.y = pos[1];
            pose.pose.position.z = pos[2];
            poses.push_back(pose);
        }
    }
    else if (device_name == "pipette" || device_name == "移液枪") {
        // 移液枪：需要特定抓取角度
        std::vector<std::array<double, 3>> positions = {
            {0.28, 0.25, 0.12},
            {0.28, 0.15, 0.12},
            {0.28, 0.05, 0.12},
            {0.28, -0.05, 0.12},
            {0.28, -0.15, 0.12},
        };
        
        // 倾斜姿态（绕X轴旋转）
        base_pose.pose.orientation.x = 0.383;
        base_pose.pose.orientation.y = 0.924;
        base_pose.pose.orientation.z = 0.0;
        base_pose.pose.orientation.w = 0.0;
        
        for (const auto& pos : positions) {
            geometry_msgs::msg::PoseStamped pose = base_pose;
            pose.pose.position.x = pos[0];
            pose.pose.position.y = pos[1];
            pose.pose.position.z = pos[2];
            poses.push_back(pose);
        }
    }
    else {
        // 默认：生成5个通用候选点
        RCLCPP_WARN(this->get_logger(), "[DEBUG] Unknown device '%s', generating default poses", device_name.c_str());
        
        std::vector<std::array<double, 3>> positions = {
            {0.32, 0.15, 0.10},
            {0.32, 0.08, 0.10},
            {0.32, 0.00, 0.10},
            {0.32, -0.08, 0.10},
            {0.32, -0.15, 0.10},
        };
        
        for (const auto& pos : positions) {
            geometry_msgs::msg::PoseStamped pose = base_pose;
            pose.pose.position.x = pos[0];
            pose.pose.position.y = pos[1];
            pose.pose.position.z = pos[2];
            poses.push_back(pose);
        }
    }
    
    return poses;
}

/******************************************************************************
 * 轨迹执行
 *****************************************************************************/

bool G1MotionExecutor::executeTrajectory(
    const moveit::planning_interface::MoveGroupInterface::Plan& plan,
    const std::string& arm_name,
    double /* timeout */)
{
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Executing %s trajectory", arm_name.c_str());
    
    const auto& joint_trajectory = plan.trajectory_.joint_trajectory;
    
    if (!validateTrajectory(joint_trajectory)) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Invalid trajectory");
        updateExecutionStatus(ExecutionStatus::FAILED, "Invalid trajectory");
        return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Trajectory has %zu points, %zu joints",
                joint_trajectory.points.size(), joint_trajectory.joint_names.size());
    
    auto action_client = (arm_name == "left_arm") ? 
        left_arm_action_client_ : right_arm_action_client_;
    
    if (!action_client) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Action client not initialized");
        return false;
    }
    
    if (!action_client->wait_for_action_server(std::chrono::seconds(5))) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: %s action server not available", arm_name.c_str());
        updateExecutionStatus(ExecutionStatus::FAILED, arm_name + " action server timeout");
        return false;
    }
    
    auto goal_msg = FollowJointTrajectory::Goal();
    goal_msg.trajectory = joint_trajectory;
    
    auto send_goal_options = rclcpp_action::Client<FollowJointTrajectory>::SendGoalOptions();
    
    send_goal_options.goal_response_callback = 
        [this, arm_name](std::shared_ptr<GoalHandleFollowJointTrajectory> goal_handle) {
            this->onGoalResponse(arm_name, goal_handle);
        };
    
    send_goal_options.feedback_callback = 
        [this](std::shared_ptr<GoalHandleFollowJointTrajectory> goal_handle,
               const std::shared_ptr<const FollowJointTrajectory::Feedback> feedback) {
            this->onFeedback(goal_handle, feedback);
        };
    
    send_goal_options.result_callback = 
        [this, arm_name](const GoalHandleFollowJointTrajectory::WrappedResult& result) {
            this->onResult(arm_name, result);
        };
    
    updateExecutionStatus(ExecutionStatus::EXECUTING, "Sending trajectory to " + arm_name);
    action_client->async_send_goal(goal_msg, send_goal_options);
    
    // 计算等待时间
    const auto& points = plan.trajectory_.joint_trajectory.points;
    double trajectory_duration = 0.0;
    if (!points.empty()) {
        const auto& last_point = points.back();
        trajectory_duration = last_point.time_from_start.sec + 
                             last_point.time_from_start.nanosec * 1e-9;
    }
    
    double total_wait = trajectory_duration + config_.trajectory_safety_margin;
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Trajectory duration %.2fs, waiting %.2fs",
                trajectory_duration, total_wait);
    
    rclcpp::sleep_for(std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::duration<double>(total_wait)));
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Trajectory execution completed");
    return true;
}

bool G1MotionExecutor::validateTrajectory(const trajectory_msgs::msg::JointTrajectory& trajectory) {
    if (trajectory.points.empty()) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Trajectory has no points");
        return false;
    }
    
    if (trajectory.joint_names.empty()) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Trajectory has no joint names");
        return false;
    }
    
    return true;
}

/******************************************************************************
 * Action Client 回调
 *****************************************************************************/

void G1MotionExecutor::onGoalResponse(
    const std::string& arm_name,
    std::shared_ptr<GoalHandleFollowJointTrajectory> goal_handle)
{
    if (!goal_handle) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: %s goal rejected", arm_name.c_str());
        updateExecutionStatus(ExecutionStatus::FAILED, arm_name + " goal rejected");
    } else {
        RCLCPP_INFO(this->get_logger(), "Executor INFO: %s goal accepted", arm_name.c_str());
    }
}

void G1MotionExecutor::onFeedback(
    std::shared_ptr<GoalHandleFollowJointTrajectory> /*goal_handle*/,
    const std::shared_ptr<const FollowJointTrajectory::Feedback> /*feedback*/)
{
    // 可选：打印执行进度
}

void G1MotionExecutor::onResult(
    const std::string& arm_name,
    const GoalHandleFollowJointTrajectory::WrappedResult& result)
{
    if (result.code == rclcpp_action::ResultCode::SUCCEEDED) {
        RCLCPP_INFO(this->get_logger(), "Executor INFO: %s trajectory succeeded", arm_name.c_str());
        updateExecutionStatus(ExecutionStatus::SUCCESS, arm_name + " trajectory completed");
    } else {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: %s trajectory failed", arm_name.c_str());
        updateExecutionStatus(ExecutionStatus::FAILED, arm_name + " trajectory failed");
    }
}

/******************************************************************************
 * 状态管理
 *****************************************************************************/

void G1MotionExecutor::updateExecutionStatus(ExecutionStatus status, const std::string& message) {
    std::lock_guard<std::mutex> lock(status_mutex_);
    current_status_ = status;
    last_error_message_ = message;
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Status changed to %s: %s",
                statusToString(status).c_str(), message.c_str());
}

std::string G1MotionExecutor::statusToString(ExecutionStatus status) const {
    switch (status) {
        case ExecutionStatus::IDLE: return "IDLE";
        case ExecutionStatus::PLANNING: return "PLANNING";
        case ExecutionStatus::EXECUTING: return "EXECUTING";
        case ExecutionStatus::SUCCESS: return "SUCCESS";
        case ExecutionStatus::FAILED: return "FAILED";
        case ExecutionStatus::TIMEOUT: return "TIMEOUT";
        default: return "UNKNOWN";
    }
}

} // namespace g1_control

/******************************************************************************
 * 主函数
 *****************************************************************************/

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    
    auto node = std::make_shared<g1_control::G1MotionExecutor>();
    
    rclcpp::executors::MultiThreadedExecutor executor;
    executor.add_node(node);
    
    RCLCPP_INFO(node->get_logger(), "");
    RCLCPP_INFO(node->get_logger(), "╔════════════════════════════════════════════════════════════╗");
    RCLCPP_INFO(node->get_logger(), "║     G1 Motion Executor - 底层轨迹规划层                     ║");
    RCLCPP_INFO(node->get_logger(), "╠════════════════════════════════════════════════════════════╣");
    RCLCPP_INFO(node->get_logger(), "║  服务接口 (供 g1_control_task.py 调用):                     ║");
    RCLCPP_INFO(node->get_logger(), "║    /execute_grasp              执行两阶段抓取             ║");
    RCLCPP_INFO(node->get_logger(), "║    /move_to_home               返回Home位置              ║");
    RCLCPP_INFO(node->get_logger(), "║    /execute_return_to_pre_grasp 两阶段安全回收            ║");
    RCLCPP_INFO(node->get_logger(), "╠════════════════════════════════════════════════════════════╣");
    RCLCPP_INFO(node->get_logger(), "║  订阅话题:                                                 ║");
    RCLCPP_INFO(node->get_logger(), "║    /grasp_point                接收抓取位姿               ║");
    RCLCPP_INFO(node->get_logger(), "║    /locked_joint_states        缓存locked位置             ║");
    RCLCPP_INFO(node->get_logger(), "║    /debug/test_device          测试器械抓取评估           ║");
    RCLCPP_INFO(node->get_logger(), "╠════════════════════════════════════════════════════════════╣");
    RCLCPP_INFO(node->get_logger(), "║  调试命令:                                                 ║");
    RCLCPP_INFO(node->get_logger(), "║    ros2 topic pub --once /debug/test_device \\             ║");
    RCLCPP_INFO(node->get_logger(), "║      std_msgs/String \"data: 'beaker'\"                     ║");
    RCLCPP_INFO(node->get_logger(), "╚════════════════════════════════════════════════════════════╝");
    RCLCPP_INFO(node->get_logger(), "");
    
    executor.spin();
    
    rclcpp::shutdown();
    return 0;
}
