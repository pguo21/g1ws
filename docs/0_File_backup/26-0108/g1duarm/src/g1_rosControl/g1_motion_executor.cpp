/******************************************************************************
 * G1 Motion Executor - 底层轨迹规划层
 * 
 * 架构定位: 运动原语层 / 技能层
 * 
 * 核心功能：
 * 1. 面向决策层的上层接口 (API)
 * 2. 调度 MoveIt，发布轨迹，监控执行
 * 3. 提供 /execute_grasp, /move_to_home 等运动原语
 * 
 * 输入接口：
 *   - /grasp_point: 目标抓取位姿
 *   - /locked_joint_states: controlros的locked位置
 * 
 * 输出接口：
 *   - 发送轨迹到 Action Server
 *   - 调用 Back2GP_State / Back2GP_HOLD 服务
 *****************************************************************************/

#include "g1_motion_executor.hpp"
#include <chrono>
#include <iomanip>
#include <thread>
#include <iostream>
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
        "/execute_return_to_pre_grasp",
        std::bind(&G1MotionExecutor::executeReturnToPreGraspService, this,
                  std::placeholders::_1, std::placeholders::_2));
    
    // 创建调用 controlros 的客户端，用于触发 Phase2（joint interpolation）
    back_to_gp_state_client_ = this->create_client<std_srvs::srv::Trigger>("Back2GP_State");
    back_to_gp_hold_client_ = this->create_client<std_srvs::srv::Trigger>("Back2GP_HOLD");
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Services registered:");
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   /execute_grasp - Two-phase grasp task");
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   /move_to_home - Return to home position");
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   /execute_return_to_pre_grasp - Lift + trigger Phase2");
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Clients registered:");
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   Back2GP_State - Trigger controlros Phase2");
    RCLCPP_INFO(this->get_logger(), "Executor INFO:   Back2GP_HOLD - Switch to HOLD state");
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

/******************************************************************************
 * 核心执行流程
 *****************************************************************************/

// 执行两阶段抓取：接近 → 最终抓取（流式执行：规划→执行→规划→执行）
bool G1MotionExecutor::executeGraspPlanning() {
    RCLCPP_INFO(this->get_logger(), "Executor INFO: Starting two-phase grasp execution (streaming mode)...");
    
    updateExecutionStatus(ExecutionStatus::PLANNING, "Planning approach phase");
    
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
    
    // ========== Step 1: 规划Phase1 ==========
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [Step 1] Planning Phase1 (approach)...");
    auto phase1_report = motion_planner_->planGraspPhase1Approach(*target_pose);
    
    if (phase1_report.result != G1MotionPlanner::PlanningResult::SUCCESS) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: [Step 1] Phase1 planning FAILED: %s", 
                    phase1_report.error_message.c_str());
        updateExecutionStatus(ExecutionStatus::FAILED, phase1_report.error_message);
        return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [Step 1] Phase1 planning SUCCESS with %s",
                phase1_report.successful_arm.c_str());
    
    // ========== Step 2: 执行Phase1 ==========
    auto approach_plan = motion_planner_->getApproachPlan();
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [Step 2] Executing Phase1 trajectory (%zu points)...",
                approach_plan.trajectory_.joint_trajectory.points.size());
    
    if (!executeTrajectory(approach_plan, phase1_report.successful_arm, config_.approach_timeout)) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: [Step 2] Phase1 execution FAILED");
        updateExecutionStatus(ExecutionStatus::FAILED, "Phase1 execution failed");
        return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [Step 2] Phase1 execution SUCCESS");
    
    // ========== Step 3: 等待2秒 ==========
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [Step 3] Waiting %.1fs at approach position...",
                config_.approach_wait_time);
    auto wait_duration = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::duration<double>(config_.approach_wait_time));
    rclcpp::sleep_for(wait_duration);
    
    // ========== Step 4: 规划Phase2（基于Phase1轨迹终点） ==========
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [Step 4] Planning Phase2 (final grasp)...");
    auto phase2_report = motion_planner_->planGraspPhase2FinalGrasp(phase1_report.successful_arm);
    
    if (phase2_report.result != G1MotionPlanner::PlanningResult::SUCCESS) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: [Step 4] Phase2 planning FAILED: %s",
                    phase2_report.error_message.c_str());
        RCLCPP_WARN(this->get_logger(), "Executor WARN: Phase1 succeeded but Phase2 planning failed");
        updateExecutionStatus(ExecutionStatus::FAILED, phase2_report.error_message);
        return false;  // Phase2规划失败返回失败
    }
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [Step 4] Phase2 planning SUCCESS");
    
    // ========== Step 5: 执行Phase2 ==========
    auto final_plan = motion_planner_->getFinalApproachPlan();
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [Step 5] Executing Phase2 trajectory (%zu points)...",
                final_plan.trajectory_.joint_trajectory.points.size());
    
    if (!executeTrajectory(final_plan, phase2_report.successful_arm, config_.final_grasp_timeout)) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: [Step 5] Phase2 execution FAILED");
        updateExecutionStatus(ExecutionStatus::FAILED, "Phase2 execution failed");
        return false;
    }
    
    RCLCPP_INFO(this->get_logger(), "Executor INFO: [Step 5] Phase2 execution SUCCESS. Grasp completed.");
    
    // Call Back2GP_HOLD to release trajectory execution lock
    if (back_to_gp_hold_client_->wait_for_service(std::chrono::seconds(1))) {
        auto req = std::make_shared<std_srvs::srv::Trigger::Request>();
        back_to_gp_hold_client_->async_send_request(req);
        RCLCPP_INFO(this->get_logger(), "Executor INFO: Triggered Back2GP_HOLD");
    } else {
        RCLCPP_WARN(this->get_logger(), "Executor WARN: Back2GP_HOLD service not available");
    }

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
    
    // Note: We remain in GRASP_PLACE_STATE (MoveIt control) at the home position.
    // We do NOT call Back2Home_State because that service triggers an auto-exit logic 
    // in controlros (wait 5s -> return to Grasp Ready), which is not desired here.
    
    return true;
}

// 返回到PRE_GRASP：两阶段执行（像grasp task一样）
// Phase 1: 笛卡尔抬升30mm（如果有locked_joint_states）
// Phase 2: 关节插值到PRE_GRASP_MODE（由controlros执行）
bool G1MotionExecutor::executeReturnToPreGraspPlanning() {
    RCLCPP_INFO(this->get_logger(), "============================================================");
    RCLCPP_INFO(this->get_logger(), "[RETURN TO PRE-GRASP] Starting two-phase execution...");
    RCLCPP_INFO(this->get_logger(), "============================================================");
    
    updateExecutionStatus(ExecutionStatus::PLANNING, "Planning return to pre-grasp");
    
    // Step 1: 检查是否有locked_joint_states
    RCLCPP_INFO(this->get_logger(), "Checking for locked joint states from g1_controlros...");
    rclcpp::sleep_for(std::chrono::milliseconds(100));
    
    sensor_msgs::msg::JointState::SharedPtr locked_joint_state;
    bool has_locked_state = false;
    {
        std::lock_guard<std::mutex> lock(locked_joint_state_mutex_);
        if (cached_locked_joint_state_) {
            locked_joint_state = cached_locked_joint_state_;
            has_locked_state = true;
        }
    }
    
    // ========== Phase 1: Cartesian Lift (仅在有locked_joint_states时) ==========
    if (has_locked_state) {
        RCLCPP_INFO(this->get_logger(), "============================================================");
        RCLCPP_INFO(this->get_logger(), "[PHASE 1] Planning Cartesian lift (30mm upward)...");
        RCLCPP_INFO(this->get_logger(), "============================================================");
        
        auto report = motion_planner_->planReturnToPreGraspTask(locked_joint_state, 0.030);
        
        if (report.result != G1MotionPlanner::PlanningResult::SUCCESS) {
            RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Phase1 planning FAILED: %s",
                        report.error_message.c_str());
            updateExecutionStatus(ExecutionStatus::FAILED, report.error_message);
            return false;
        }
        
        RCLCPP_INFO(this->get_logger(), "[PHASE 1] Planning SUCCESS (duration: %.3fs)",
                    report.planning_duration);
        
        // 执行Phase1轨迹
        auto lift_plan = motion_planner_->getLastSuccessfulPlan();
        std::string active_arm = report.successful_arm;
        RCLCPP_INFO(this->get_logger(), "[PHASE 1] Executing lift trajectory (%zu points) using %s...",
                    lift_plan.trajectory_.joint_trajectory.points.size(), active_arm.c_str());
        
        if (!executeTrajectory(lift_plan, active_arm, config_.default_timeout)) {
            RCLCPP_ERROR(this->get_logger(), "[PHASE 1] Trajectory execution FAILED!");
            updateExecutionStatus(ExecutionStatus::FAILED, "Phase1 execution failed");
            return false;
        }
        
        RCLCPP_INFO(this->get_logger(), "============================================================");
        RCLCPP_INFO(this->get_logger(), "[PHASE 1 COMPLETE] Cartesian lift completed (30mm upward)");
        RCLCPP_INFO(this->get_logger(), "============================================================");
        
        // 等待1秒稳定
        RCLCPP_INFO(this->get_logger(), "Waiting 1 second for stabilization...");
        rclcpp::sleep_for(std::chrono::seconds(1));
    } else {
        RCLCPP_WARN(this->get_logger(), "No locked_joint_states available - skipping Phase1");
        RCLCPP_INFO(this->get_logger(), "This is normal if no grasp was executed before return");
    }
    
    // ========== Phase 2: Joint Interpolation to PRE_GRASP ==========
    RCLCPP_INFO(this->get_logger(), "============================================================");
    RCLCPP_INFO(this->get_logger(), "[PHASE 2] Triggering joint interpolation to PRE_GRASP_MODE...");
    RCLCPP_INFO(this->get_logger(), "============================================================");
    
    if (!back_to_gp_state_client_->wait_for_service(std::chrono::seconds(2))) {
        RCLCPP_ERROR(this->get_logger(), "Executor ERROR: Back2GP_State service not available");
        updateExecutionStatus(ExecutionStatus::FAILED, "Phase2 service unavailable");
        return false;
    }
    
    auto reset_request = std::make_shared<std_srvs::srv::Trigger::Request>();
    auto reset_future = back_to_gp_state_client_->async_send_request(reset_request);
    
    // 立即返回，不等待Phase2完成（Phase2在controlros后台执行2秒插值）
    RCLCPP_INFO(this->get_logger(), "[PHASE 2] Triggered successfully - controlros will execute 2s interpolation");
    RCLCPP_INFO(this->get_logger(), "============================================================");
    RCLCPP_INFO(this->get_logger(), "[RETURN TO PRE-GRASP] Service returning immediately");
    RCLCPP_INFO(this->get_logger(), "   ✓ Phase 1: %s", has_locked_state ? "Cartesian lift completed" : "Skipped (no locked states)");
    RCLCPP_INFO(this->get_logger(), "   ✓ Phase 2: Triggered (executing in background)");
    RCLCPP_INFO(this->get_logger(), "============================================================");
    
    updateExecutionStatus(ExecutionStatus::SUCCESS, "Return to pre-grasp triggered");
    return true;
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
    
    RCLCPP_INFO(node->get_logger(), "============================================================");
    RCLCPP_INFO(node->get_logger(), "G1 Motion Executor - 底层轨迹规划层");
    RCLCPP_INFO(node->get_logger(), "============================================================");
    RCLCPP_INFO(node->get_logger(), "服务接口:");
    RCLCPP_INFO(node->get_logger(), "  /execute_grasp          - 执行抓取任务");
    RCLCPP_INFO(node->get_logger(), "  /move_to_home           - 返回Home位置");
    RCLCPP_INFO(node->get_logger(), "  /execute_return_to_pre_grasp - 返回预抓取位置");
    RCLCPP_INFO(node->get_logger(), "订阅话题:");
    RCLCPP_INFO(node->get_logger(), "  /grasp_point            - 接收抓取位姿");
    RCLCPP_INFO(node->get_logger(), "  /locked_joint_states    - 缓存locked位置");
    RCLCPP_INFO(node->get_logger(), "============================================================");
    
    executor.spin();
    
    rclcpp::shutdown();
    return 0;
}
