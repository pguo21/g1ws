/******************************************************************************
 * G1 Motion Executor - Task Orchestration and Execution Module
 * 
 * 职责: 大脑 - 任务编排器
 *   • 调用 G1MotionPlanner 获取规划
 *   • 发布轨迹到 Action Server
 *   • 监控执行状态
 *   • 提供高层服务接口
 *****************************************************************************/

#include "g1_motion_executor.hpp"
#include <chrono>
#include <Eigen/Geometry>
#include <moveit/robot_state/robot_state.h>
#include <trajectory_msgs/msg/joint_trajectory_point.hpp>

namespace g1_control {

/******************************************************************************
 * 构造函数与初始化
 *****************************************************************************/

// 构造函数：初始化节点并加载配置
G1MotionExecutor::G1MotionExecutor(const rclcpp::NodeOptions& options)
    : Node("g1_motion_executor", options),
      current_status_(ExecutionStatus::IDLE),
      has_valid_grasp_pose_(false)
{
    RCLCPP_INFO(this->get_logger(), "Executor INFO: G1 Motion Executor initializing...");
    
    // 加载配置参数
    loadConfigFromParams();
    
    // 延迟初始化MoveIt（等待其他节点启动）
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Waiting for MoveIt initialization...");
    init_timer_ = this->create_wall_timer(
        std::chrono::milliseconds(100),
        std::bind(&G1MotionExecutor::initializeMoveIt, this));
}

// 从YAML加载所有配置参数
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
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Configuration loaded");
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   Timeouts - default:%.1fs, approach:%.1fs, grasp:%.1fs",
                config_.default_timeout, config_.approach_timeout, config_.final_grasp_timeout);
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   Retry - max:%d attempts, delay:%.1fs",
                config_.max_retry_attempts, config_.retry_delay);
}

// 延迟初始化MoveIt（等待move_group节点启动）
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
        
        RCLCPP_INFO(this->get_logger(), "Executor INFO:   End effector links set");
        
        // 创建G1MotionPlanner
        motion_planner_ = std::make_unique<G1MotionPlanner>(
            shared_from_this(), left_arm_move_group_, right_arm_move_group_);
        
        // 从YAML加载规划器配置
        motion_planner_->loadConfigFromParams("g1_motion_planner");
        
        RCLCPP_INFO(this->get_logger(), "Executor INFO:   Motion planner initialized");
        
        // 初始化Action Clients
        initializeActionClients();
        
        // 设置服务和订阅
        setupServices();
        setupSubscriptions();
        
        updateExecutionStatus(ExecutionStatus::IDLE, "All modules initialized");
        RCLCPP_INFO(this->get_logger(), "Executor INFO: Initialization complete, ready for commands");
        
    } catch (const std::exception& e) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Initialization failed: %s", e.what());
        updateExecutionStatus(ExecutionStatus::FAILED, e.what());
    }
}

// 创建并连接到左右臂的Action Server
void G1MotionExecutor::initializeActionClients() {
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Initializing Action Clients...");
    
    // 创建Action Clients（用于发送轨迹）
    left_arm_action_client_ = rclcpp_action::create_client<FollowJointTrajectory>(
        this, config_.left_arm_action_server);
    right_arm_action_client_ = rclcpp_action::create_client<FollowJointTrajectory>(
        this, config_.right_arm_action_server);
    
    // 等待连接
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

// 注册ROS2服务接口
void G1MotionExecutor::setupServices() {
    // /execute_grasp - 执行抓取任务
    execute_grasp_service_ = this->create_service<std_srvs::srv::Trigger>(
        "/execute_grasp",
        std::bind(&G1MotionExecutor::executeGraspService, this,
                  std::placeholders::_1, std::placeholders::_2));
    
    move_to_home_service_ = this->create_service<std_srvs::srv::Trigger>(
        "/move_to_home",
        std::bind(&G1MotionExecutor::moveToHomeService, this,
                  std::placeholders::_1, std::placeholders::_2));
    
    safe_return_service_ = this->create_service<std_srvs::srv::Trigger>(
        "/safe_return_to_pre_grasp",
        std::bind(&G1MotionExecutor::safeReturnToPreGraspService, this,
                  std::placeholders::_1, std::placeholders::_2));
    
    // 创建调用g1_controlros的客户端，用于触发Phase 2返回PRE_GRASP_MODE
    reset_to_pre_grasp_client_ = this->create_client<std_srvs::srv::Trigger>("/reset_to_pre_grasp_mode");
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Services registered:");
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   /execute_grasp");
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   /move_to_home");
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   /safe_return_to_pre_grasp");
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Clients registered:");
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   /reset_to_pre_grasp_mode (trigger Phase 2)");
}

// 订阅抓取点位姿
void G1MotionExecutor::setupSubscriptions() {
    // /grasp_point - 接收目标抓取位姿
    grasp_pose_sub_ = this->create_subscription<geometry_msgs::msg::PoseStamped>(
        "/grasp_point", 10,
        std::bind(&G1MotionExecutor::graspPoseCallback, this, std::placeholders::_1));
    
    // /locked_joint_states - 缓存g1_controlros的locked位置（命令目标值）
    locked_joint_states_sub_ = this->create_subscription<sensor_msgs::msg::JointState>(
        "/locked_joint_states", 10,
        std::bind(&G1MotionExecutor::lockedJointStatesCallback, this, std::placeholders::_1));
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Subscriptions registered:");
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   /grasp_point");
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   /locked_joint_states (for safe return planning)");
}

/******************************************************************************
 * 服务回调
 *****************************************************************************/

void G1MotionExecutor::executeGraspService(
    const std::shared_ptr<std_srvs::srv::Trigger::Request> /*request*/,
    std::shared_ptr<std_srvs::srv::Trigger::Response> response)
{
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Execute grasp service called");
    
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
    
    bool success = executeHomePlanning();
    
    response->success = success;
    response->message = success ? "Home movement completed" : "Home movement failed";
}

void G1MotionExecutor::safeReturnToPreGraspService(
    const std::shared_ptr<std_srvs::srv::Trigger::Request> /*request*/,
    std::shared_ptr<std_srvs::srv::Trigger::Response> response)
{
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Safe return to pre-grasp service called");
    
    bool success = executeSafeReturnToPreGrasp();
    
    response->success = success;
    response->message = success ? "Safe return completed" : "Safe return failed";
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

/******************************************************************************
 * 核心执行流程
 *****************************************************************************/

// 执行两阶段抓取：接近 → 最终抓取
bool G1MotionExecutor::executeGraspPlanning() {
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Starting two-phase grasp execution...");
    
    updateExecutionStatus(ExecutionStatus::PLANNING, "Planning approach and grasp");
    
    // 获取目标抓取位姿（从订阅的话题）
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
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Target grasp pose [%.3f, %.3f, %.3f]",
                target_pose->pose.position.x, target_pose->pose.position.y, target_pose->pose.position.z);
    
    // Phase 1: 规划两阶段轨迹
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [PHASE 1] Starting planning for approach and grasp...");
    auto report = motion_planner_->planApproachAndGrasp(*target_pose);
    
    if (report.result != G1MotionPlanner::PlanningResult::SUCCESS) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: [PHASE 1] Planning FAILED: %s", 
                    report.error_message.c_str());
        updateExecutionStatus(ExecutionStatus::FAILED, report.error_message);
        return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [PHASE 1] Planning SUCCESS with %s (Duration: %.3fs)",
                report.successful_arm.c_str(), report.planning_duration);
    
    // Phase 2: 执行接近轨迹
    auto approach_plan = motion_planner_->getApproachPlan();
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [PHASE 2] Executing approach trajectory (%zu points)",
                approach_plan.trajectory_.joint_trajectory.points.size());
    
    if (!executeTrajectory(approach_plan, report.successful_arm, config_.approach_timeout)) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: [PHASE 2] Execution FAILED");
        return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [PHASE 2] Execution SUCCESS, arrived at approach position");
    
    // Phase 3: 等待稳定
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [PHASE 3] Waiting %.1fs at approach position...",
                config_.approach_wait_time);
    auto wait_duration = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::duration<double>(config_.approach_wait_time));
    rclcpp::sleep_for(wait_duration);
    
    // Phase 4: 执行最终抓取轨迹
    auto final_plan = motion_planner_->getFinalApproachPlan();
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [PHASE 4] Executing final grasp trajectory (%zu points)",
                final_plan.trajectory_.joint_trajectory.points.size());
    
    if (!executeTrajectory(final_plan, report.successful_arm, config_.final_grasp_timeout)) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: [PHASE 4] Execution FAILED");
        return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [PHASE 4] Execution SUCCESS. Grasp completed.");
    updateExecutionStatus(ExecutionStatus::SUCCESS, "Grasp completed");
    
    return true;
}

// 回到Home位置（SRDF中定义的命名位置）
bool G1MotionExecutor::executeHomePlanning() {
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Starting home movement...");
    
    updateExecutionStatus(ExecutionStatus::PLANNING, "Planning home movement");
    
    // 规划到命名位置"home"
    auto report = motion_planner_->planToNamedTarget("home");
    
    if (report.result != G1MotionPlanner::PlanningResult::SUCCESS) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Home planning failed: %s",
                    report.error_message.c_str());
        updateExecutionStatus(ExecutionStatus::FAILED, report.error_message);
        return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Home planning successful");
    
    // TODO: 执行双臂轨迹（需要同时处理左右臂）
    auto plan = motion_planner_->getLastSuccessfulPlan();
    std::string arm_name = motion_planner_->getLastSuccessfulArm();
    
    if (!executeTrajectory(plan, arm_name, config_.home_timeout)) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Home execution failed");
        return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Home movement completed");
    updateExecutionStatus(ExecutionStatus::SUCCESS, "Home completed");
    
    return true;
}

// 安全回收到PRE_GRASP：只执行Phase 1抬升10mm（笛卡尔路径）
// Phase 2由g1_controlros用关节插值完成
bool G1MotionExecutor::executeSafeReturnToPreGrasp() {
    RCLCPP_INFO(this->get_logger(), "============================================================");
    RCLCPP_INFO(this->get_logger(), "[PHASE 1 START] Null-space lift - Cartesian path 10mm upward");
    RCLCPP_INFO(this->get_logger(), "============================================================");
    
    updateExecutionStatus(ExecutionStatus::PLANNING, "Planning lift with Cartesian path");
    
    auto move_group = left_arm_move_group_;
    
    // CRITICAL FIX: Use locked joint states from g1_controlros (command targets, not sensor feedback)
    // This avoids tracking error (~7°) between command and actual motor positions
    RCLCPP_INFO(this->get_logger(), "Waiting for locked joint states from g1_controlros...");
    rclcpp::sleep_for(std::chrono::milliseconds(100));
    
    // Step 1: Get locked joint states (command targets)
    sensor_msgs::msg::JointState::SharedPtr locked_joint_state;
    {
        std::lock_guard<std::mutex> lock(locked_joint_state_mutex_);
        if (!cached_locked_joint_state_) {
            RCLCPP_ERROR(this->get_logger(), "Executor ERROR: No locked_joint_states received yet");
            updateExecutionStatus(ExecutionStatus::FAILED, "No locked_joint_states available");
            return false;
        }
        locked_joint_state = cached_locked_joint_state_;
    }
    
    RCLCPP_INFO(this->get_logger(), "Got locked joint states (timestamp: %d.%d)",
                locked_joint_state->header.stamp.sec, locked_joint_state->header.stamp.nanosec);
    
    // Create robot state from locked positions
    moveit::core::RobotStatePtr current_state = std::make_shared<moveit::core::RobotState>(move_group->getRobotModel());
    
    geometry_msgs::msg::PoseStamped current_pose;
    
    try {
        // Set to default values first
        current_state->setToDefaultValues();
        
        // Update state with locked joint values (command targets)
        for (size_t i = 0; i < locked_joint_state->name.size(); ++i) {
            if (current_state->getRobotModel()->hasJointModel(locked_joint_state->name[i])) {
                current_state->setJointPositions(locked_joint_state->name[i], &locked_joint_state->position[i]);
            }
        }
        current_state->update();
        
        // Compute FK to get end-effector pose
        const Eigen::Isometry3d& end_effector_state = 
            current_state->getGlobalLinkTransform(move_group->getEndEffectorLink());
        
        current_pose.header.frame_id = move_group->getPlanningFrame();
        current_pose.header.stamp = this->get_clock()->now();
        current_pose.pose.position.x = end_effector_state.translation().x();
        current_pose.pose.position.y = end_effector_state.translation().y();
        current_pose.pose.position.z = end_effector_state.translation().z();
        
        Eigen::Quaterniond quat(end_effector_state.rotation());
        current_pose.pose.orientation.x = quat.x();
        current_pose.pose.orientation.y = quat.y();
        current_pose.pose.orientation.z = quat.z();
        current_pose.pose.orientation.w = quat.w();
        
        // Validate the pose
        double x = current_pose.pose.position.x;
        double y = current_pose.pose.position.y;
        double z = current_pose.pose.position.z;
        
        if (std::abs(x) < 0.01 && std::abs(y) < 0.01 && std::abs(z) < 0.01) {
            RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Got invalid near-zero pose [%.3f, %.3f, %.3f]", x, y, z);
            updateExecutionStatus(ExecutionStatus::FAILED, "Invalid FK result");
            return false;
        }
        
        RCLCPP_INFO(this->get_logger(), "[Step 1] FK computed - Current end-effector pose:");
        RCLCPP_INFO(this->get_logger(), "   Position: [%.3f, %.3f, %.3f]", x, y, z);
        RCLCPP_INFO(this->get_logger(), "   Orientation (quat): [%.3f, %.3f, %.3f, %.3f]",
                    quat.x(), quat.y(), quat.z(), quat.w());
    } catch (const std::exception& e) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Exception getting pose: %s", e.what());
        updateExecutionStatus(ExecutionStatus::FAILED, "Exception getting target pose");
        return false;
    }
    
    // Step 2: Plan Cartesian path for 10mm lift (keep orientation)
    std::vector<geometry_msgs::msg::Pose> lift_waypoints;
    geometry_msgs::msg::Pose lift_target = current_pose.pose;
    lift_target.position.z += 0.030;  // 抬升10mm
    lift_waypoints.push_back(lift_target);
    
    RCLCPP_INFO(this->get_logger(), "[Step 2] Target pose computed (Z + 10mm):");
    RCLCPP_INFO(this->get_logger(), "   Start position:  [%.3f, %.3f, %.3f]",
                current_pose.pose.position.x,
                current_pose.pose.position.y,
                current_pose.pose.position.z);
    RCLCPP_INFO(this->get_logger(), "   Target position: [%.3f, %.3f, %.3f]",
                lift_target.position.x,
                lift_target.position.y,
                lift_target.position.z);
    RCLCPP_INFO(this->get_logger(), "   Orientation kept: [%.3f, %.3f, %.3f, %.3f]",
                lift_target.orientation.x,
                lift_target.orientation.y,
                lift_target.orientation.z,
                lift_target.orientation.w);
    
    // 步骤3: 计算笛卡尔路径（保持姿态，只移动位置）
    RCLCPP_INFO(this->get_logger(), "[Step 3] Setting start state for Cartesian planning...");
    
    // CRITICAL: Set the start state explicitly using our cached joint_states
    // This ensures computeCartesianPath uses the correct starting position
    move_group->setStartState(*current_state);
    
    RCLCPP_INFO(this->get_logger(), "[Step 3] Calling MoveIt computeCartesianPath...");
    moveit_msgs::msg::RobotTrajectory lift_trajectory;
    const double jump_threshold = 0.0;  // 禁用跳跃检测
    const double eef_step = 0.005;  // 5mm步长
    
    auto compute_start = std::chrono::steady_clock::now();
    double fraction = move_group->computeCartesianPath(
        lift_waypoints, eef_step, jump_threshold, lift_trajectory);
    auto compute_end = std::chrono::steady_clock::now();
    double compute_duration = std::chrono::duration<double>(compute_end - compute_start).count();
    
    RCLCPP_INFO(this->get_logger(), "[Step 3] Cartesian path computation time: %.3fs", compute_duration);
    RCLCPP_INFO(this->get_logger(), "[Step 3] Path completion: %.2f%% (%zu trajectory points)",
                fraction * 100.0, lift_trajectory.joint_trajectory.points.size());
    
    if (fraction < 0.95) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Cartesian lift path only %.2f%% complete", fraction * 100);
        updateExecutionStatus(ExecutionStatus::FAILED, "Lift Cartesian path incomplete");
        return false;
    }
    
    // 转换为Plan格式
    moveit::planning_interface::MoveGroupInterface::Plan lift_plan;
    lift_plan.trajectory_ = lift_trajectory;
    
    RCLCPP_INFO(this->get_logger(), "[Step 4] Executing lift trajectory (%zu points)...",
                lift_trajectory.joint_trajectory.points.size());
    
    auto exec_start = std::chrono::steady_clock::now();
    if (!executeTrajectory(lift_plan, "left_arm", config_.default_timeout)) {
        RCLCPP_ERROR(this->get_logger(), "[Step 4] Lift trajectory execution FAILED!");
        return false;
    }
    auto exec_end = std::chrono::steady_clock::now();
    double exec_duration = std::chrono::duration<double>(exec_end - exec_start).count();
    
    RCLCPP_INFO(this->get_logger(), "[Step 4] Lift trajectory execution COMPLETED! Time: %.3fs", exec_duration);
    RCLCPP_INFO(this->get_logger(), "============================================================");
    RCLCPP_INFO(this->get_logger(), "[PHASE 1 COMPLETE] End-effector lifted 10mm (orientation preserved)");
    RCLCPP_INFO(this->get_logger(), "============================================================");
    
    // Wait 2 seconds to let user observe Phase 1 effect
    RCLCPP_INFO(this->get_logger(), "Waiting 1 seconds before starting Phase 2...");
    rclcpp::sleep_for(std::chrono::seconds(1));
    
    // Phase 2: Call g1_controlros to trigger joint interpolation back to PRE_GRASP_MODE
    RCLCPP_INFO(this->get_logger(), "============================================================");
    RCLCPP_INFO(this->get_logger(), "[PHASE 2 START] Calling g1_controlros for joint interpolation to PRE_GRASP");
    RCLCPP_INFO(this->get_logger(), "============================================================");
    
    if (!reset_to_pre_grasp_client_->wait_for_service(std::chrono::seconds(1))) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: /reset_to_pre_grasp_mode service not available");
        updateExecutionStatus(ExecutionStatus::FAILED, "Reset service not available");
        return false;
    }
    
    auto reset_request = std::make_shared<std_srvs::srv::Trigger::Request>();
    auto reset_future = reset_to_pre_grasp_client_->async_send_request(reset_request);
    
    // Wait for Phase 2 completion with periodic yielding to avoid blocking
    // Use rate-based waiting instead of spin_until_future_complete
    rclcpp::Rate rate(10); // 10Hz check rate
    auto timeout = std::chrono::steady_clock::now() + std::chrono::seconds(10);
    
    while (rclcpp::ok() && std::chrono::steady_clock::now() < timeout) {
        auto status = reset_future.wait_for(std::chrono::milliseconds(0));
        if (status == std::future_status::ready) {
            auto reset_response = reset_future.get();
            if (reset_response->success) {
                RCLCPP_INFO(this->get_logger(), "[PHASE 2 TRIGGERED] g1_controlros is executing joint interpolation");
                RCLCPP_INFO(this->get_logger(), "============================================================");
                RCLCPP_INFO(this->get_logger(), "Safe return process complete:");
                RCLCPP_INFO(this->get_logger(), "   Phase 1: OK - Null-space lift 10mm");
                RCLCPP_INFO(this->get_logger(), "   Phase 2: OK - Joint interpolation to PRE_GRASP started");
                RCLCPP_INFO(this->get_logger(), "============================================================");
                updateExecutionStatus(ExecutionStatus::SUCCESS, "Safe return completed");
                return true;
            } else {
                RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Reset to PRE_GRASP failed: %s",
                             reset_response->message.c_str());
                updateExecutionStatus(ExecutionStatus::FAILED, "Reset to PRE_GRASP failed");
                return false;
            }
        }
        rate.sleep(); // Sleep and yield to other callbacks
    }
    
    // Timeout
    RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Phase 2 service call timeout after 10 seconds");
    updateExecutionStatus(ExecutionStatus::FAILED, "Phase 2 timeout");
    return false;
}

// 发送轨迹到Action Server并等待执行完成
bool G1MotionExecutor::executeTrajectory(
    const moveit::planning_interface::MoveGroupInterface::Plan& plan,
    const std::string& arm_name,
    double /* timeout */)
{
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Executing %s trajectory", arm_name.c_str());
    
    // 提取关节轨迹
    const auto& joint_trajectory = plan.trajectory_.joint_trajectory;
    
    // 验证轨迹有效性
    if (!validateTrajectory(joint_trajectory)) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Invalid trajectory");
        updateExecutionStatus(ExecutionStatus::FAILED, "Invalid trajectory");
        return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Trajectory has %zu points, %zu joints",
                joint_trajectory.points.size(), joint_trajectory.joint_names.size());
    
    // 选择Action Client
    auto action_client = (arm_name == "left_arm") ? 
        left_arm_action_client_ : right_arm_action_client_;
    
    if (!action_client) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Action client not initialized");
        return false;
    }
    
    // 等待Action Server连接
    if (!action_client->wait_for_action_server(std::chrono::seconds(5))) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: %s action server not available", arm_name.c_str());
        updateExecutionStatus(ExecutionStatus::FAILED, arm_name + " action server timeout");
        return false;
    }
    
    // 构造Goal
    auto goal_msg = FollowJointTrajectory::Goal();
    goal_msg.trajectory = joint_trajectory;
    
    // 设置回调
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
    
    // 发送Goal
    updateExecutionStatus(ExecutionStatus::EXECUTING, "Sending trajectory to " + arm_name);
    auto goal_handle_future = action_client->async_send_goal(goal_msg, send_goal_options);
    
    // 计算轨迹时长并等待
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
    
    auto wait_duration = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::duration<double>(total_wait));
    rclcpp::sleep_for(wait_duration);
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Trajectory execution completed");
    
    return true;
}

bool G1MotionExecutor::validateTrajectory(
    const trajectory_msgs::msg::JointTrajectory& trajectory)
{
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
 * Action Client 回调函数
 * - onGoalResponse: Goal被接受或拒绝
 * - onFeedback: 执行过程中的反馈
 * - onResult: 执行完成后的结果
 *****************************************************************************/

// Goal响应回调：检查目标是否被接受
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
    // RCLCPP_DEBUG(this->get_logger(), "Executor DEBUG: Executing trajectory...");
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
 * 状态管理：跟踪当前执行状态
 *****************************************************************************/

// 更新执行状态并记录日志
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
    
    RCLCPP_INFO(node->get_logger(), "Executor INFO: G1 Motion Executor running...");
    
    executor.spin();
    
    rclcpp::shutdown();
    return 0;
}
