/******************************************************************************
 * G1 Motion Planner - Planning Strategy Module
 * 
 * 功能: 规划算法，不涉及执行
 * • 双臂选择策略、容错规划、两阶段抓取、轨迹缓存
 *****************************************************************************/

#include "g1_motion_planner.hpp"
#include <cmath>
#include <chrono>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2/LinearMath/Matrix3x3.h>
#include <moveit/planning_scene_interface/planning_scene_interface.h>
#include <moveit_msgs/msg/orientation_constraint.hpp>
#include <moveit_msgs/msg/constraints.hpp>
#include <moveit_msgs/msg/collision_object.hpp>
#include <moveit_msgs/msg/planning_scene.hpp>
#include <shape_msgs/msg/solid_primitive.hpp>

namespace g1_control {

/******************************************************************************
 * SECTION 1: 构造与配置
 *****************************************************************************/

G1MotionPlanner::G1MotionPlanner(
    rclcpp::Node::SharedPtr node,
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> left_move_group,
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> right_move_group
) : node_(node),
    left_arm_move_group_(left_move_group),
    right_arm_move_group_(right_move_group), // 初始化成员变量
    arm_selection_mode_(ArmSelectionMode::LEFT_FIRST),
    preferred_arm_("left_arm") // 默认首选左臂
{
    RCLCPP_INFO(node_->get_logger(), "Planning INFO: G1MotionPlanner initialized");
}

void G1MotionPlanner::loadConfigFromParams(const std::string& config_namespace) {
    RCLCPP_INFO(node_->get_logger(), "Planning INFO: Loading config from '%s'...", config_namespace.c_str());
    
    // Lambda函数: 从ROS2参数服务器读取参数，优先级: YAML文件 > 代码默认值
    auto get_param = [this, &config_namespace](const std::string& param_name, auto default_value) -> decltype(default_value) {
        std::string full_param = config_namespace + "." + param_name;
        try {
            // 如果参数未声明，则声明并获取值（支持YAML覆盖）
            if (!node_->has_parameter(full_param)) {
                return node_->declare_parameter<decltype(default_value)>(full_param, default_value);
            } 
            // 如果已声明，直接获取值
            else {
                return node_->get_parameter(full_param).get_value<decltype(default_value)>();
            }
        } 
        catch (const std::exception& e) {
            RCLCPP_ERROR(node_->get_logger(), "Planning ERROR: Error reading '%s': %s", full_param.c_str(), e.what());
            return default_value;
        }
    };
    
    // 基础规划参数 (6个)
    config_.velocity_scaling = get_param("planning.velocity_scaling", 0.5);
    config_.acceleration_scaling = get_param("planning.acceleration_scaling", 0.5);
    config_.planning_time = get_param("planning.planning_time", 10.0);
    config_.planning_attempts = get_param("planning.planning_attempts", 5);
    config_.orientation_tolerance = get_param("planning.orientation_tolerance", 0.17);
    config_.planner_id = get_param("planning.planner_id", std::string("RRTConnect"));
    
    // 抓取策略参数 (3个)
    config_.approach_offset = get_param("grasp_strategy.approach_offset", 0.05);
    config_.approach_wait_time = get_param("grasp_strategy.approach_wait_time", 3.0);
    config_.final_approach_velocity = get_param("grasp_strategy.final_approach_velocity", 0.1);
    
    // Home位置参数 (2个)
    config_.home_velocity_scaling = get_param("home.velocity_scaling", 0.3);
    config_.home_acceleration_scaling = get_param("home.acceleration_scaling", 0.3);
    
    // 碰撞场景参数 (4个)
    config_.collision_plane_size_x = get_param("collision.plane_size_x", 2.0);
    config_.collision_plane_size_y = get_param("collision.plane_size_y", 2.0);
    config_.collision_plane_thickness = get_param("collision.plane_thickness", 0.01);
    config_.collision_scene_update_delay_ms = get_param("collision.scene_update_delay_ms", 150);
    
    // 臂选择策略参数 (2个)
    config_.arm_selection_mode_str = get_param("arm_selection.mode", std::string("LEFT_FIRST"));
    config_.preferred_arm = get_param("arm_selection.preferred_arm", std::string("left_arm"));
    
    // 应用配置
    arm_selection_mode_ = stringToArmSelectionMode(config_.arm_selection_mode_str);
    preferred_arm_ = config_.preferred_arm;
    
    RCLCPP_INFO(node_->get_logger(), "Planning INFO: Config loaded: vel=%.2f, acc=%.2f, approach_offset=%.3fm",
                config_.velocity_scaling, config_.acceleration_scaling, config_.approach_offset);
}

// 手动设置规划配置，运行时动态调整
void G1MotionPlanner::setPlanningConfig(const PlanningConfig& config) {
    config_ = config;
    arm_selection_mode_ = stringToArmSelectionMode(config_.arm_selection_mode_str);
    preferred_arm_ = config_.preferred_arm;
}

// 设置手臂选择模式
void G1MotionPlanner::setArmSelectionMode(ArmSelectionMode mode) {
    arm_selection_mode_ = mode;
}

// 设置首选手臂
void G1MotionPlanner::setPreferredArm(const std::string& arm_name) {
    preferred_arm_ = arm_name;
}

/******************************************************************************
 * SECTION 2: 核心规划器 (Core Planners)
 *****************************************************************************/

// 核心规划器1: 关节空间规划
G1MotionPlanner::PlanningReport G1MotionPlanner::planJointSpace(
    const std::string& arm_name,
    const geometry_msgs::msg::PoseStamped& target_pose,
    const moveit::core::RobotStatePtr& start_state) {
    
    RCLCPP_INFO(node_->get_logger(), "Planning INFO: [Core Planner] Joint space planning for %s", arm_name.c_str());
    
    auto start_time = std::chrono::high_resolution_clock::now();
    PlanningReport report;
    
    // 验证目标姿态
    if (!isValidOrientation(target_pose.pose.orientation)) {
        report.result = PlanningResult::INVALID_POSE;
        report.error_message = "Invalid orientation";
        return report;
    }
    
    // 选择MoveGroup
    auto& move_group = (arm_name == "left_arm") ? *left_arm_move_group_ : *right_arm_move_group_;
    
    // 应用规划配置
    applyPlanningConfig(move_group, false);
    
    // 设置起始状态
    if (start_state) {
        move_group.setStartState(*start_state);
    } else {
        move_group.setStartStateToCurrentState();
    }
    
    // 设置目标位姿
    move_group.setPoseReferenceFrame(target_pose.header.frame_id);
    
    // 判断是6D还是3D规划（根据四元数范数）
    double quat_norm = sqrt(
        target_pose.pose.orientation.x * target_pose.pose.orientation.x +
        target_pose.pose.orientation.y * target_pose.pose.orientation.y +
        target_pose.pose.orientation.z * target_pose.pose.orientation.z +
        target_pose.pose.orientation.w * target_pose.pose.orientation.w
    );
    
    if (quat_norm > 0.9 && quat_norm < 1.1) {
        // 6D规划：位置+姿态（必须先设置容差，再设置目标）
        move_group.clearPathConstraints();
        move_group.setGoalPositionTolerance(0.010);  // 10mm位置容差（暂时放宽）
        move_group.setGoalOrientationTolerance(config_.orientation_tolerance);
        move_group.setPoseTarget(target_pose.pose);
    } else {
        // 3D规划：仅位置
        move_group.clearPathConstraints();
        move_group.setPositionTarget(
            target_pose.pose.position.x,
            target_pose.pose.position.y,
            target_pose.pose.position.z
        );
    }
    
    // 执行规划
    moveit::planning_interface::MoveGroupInterface::Plan plan;
    auto result = move_group.plan(plan);
    
    // 恢复起始状态
    move_group.setStartStateToCurrentState();
    
    auto end_time = std::chrono::high_resolution_clock::now();
    report.planning_duration = std::chrono::duration<double>(end_time - start_time).count();
    
    if (result == moveit::core::MoveItErrorCode::SUCCESS) {
        last_successful_plan_ = plan;
        last_successful_arm_ = arm_name;
        report.result = PlanningResult::SUCCESS;
        report.successful_arm = arm_name;
        RCLCPP_INFO(node_->get_logger(), "Planning INFO: [Core Planner] Joint space planning SUCCESS (%.3fs)", 
                    report.planning_duration);
    } else {
        report.result = (arm_name == "left_arm") ? PlanningResult::FAILED_LEFT_ARM : PlanningResult::FAILED_RIGHT_ARM;
        report.error_message = "Joint space planning failed";
        RCLCPP_ERROR(node_->get_logger(), "Planning ERROR: [Core Planner] Joint space planning FAILED");
    }
    
    return report;
}

// 核心规划器2: 笛卡尔空间规划（已存在，保持不变）
G1MotionPlanner::PlanningReport G1MotionPlanner::planCartesianMove(
    const std::string& arm_name,
    const std::vector<double>& direction,
    double distance,
    const moveit::core::RobotStatePtr& current_state,
    double eef_step,
    double min_fraction)
{
    auto start_time = std::chrono::high_resolution_clock::now();
    PlanningReport report;
    
    RCLCPP_INFO(node_->get_logger(), 
                "Planning INFO: [Core Planner] Cartesian move for %s: direction=[%.2f,%.2f,%.2f], distance=%.3fm",
                arm_name.c_str(), direction[0], direction[1], direction[2], distance);
    
    // 1. 选择MoveGroup
    auto move_group = (arm_name == "left_arm") ? left_arm_move_group_ : right_arm_move_group_;
    
    // 2. 设置起始状态
    move_group->setStartState(*current_state);
    
    // 3. 使用FK计算当前末端执行器位姿
    const Eigen::Isometry3d& end_effector_state = 
        current_state->getGlobalLinkTransform(move_group->getEndEffectorLink());
    
    geometry_msgs::msg::Pose current_pose;
    current_pose.position.x = end_effector_state.translation().x();
    current_pose.position.y = end_effector_state.translation().y();
    current_pose.position.z = end_effector_state.translation().z();
    
    Eigen::Quaterniond quat(end_effector_state.rotation());
    current_pose.orientation.x = quat.x();
    current_pose.orientation.y = quat.y();
    current_pose.orientation.z = quat.z();
    current_pose.orientation.w = quat.w();
    
    RCLCPP_INFO(node_->get_logger(), 
                "Planning INFO:   Current EEF pose: [%.3f, %.3f, %.3f]",
                current_pose.position.x, current_pose.position.y, current_pose.position.z);
    
    // 4. 归一化方向向量
    double norm = std::sqrt(direction[0]*direction[0] + 
                           direction[1]*direction[1] + 
                           direction[2]*direction[2]);
    if (norm < 1e-6) {
        report.result = PlanningResult::INVALID_POSE;
        report.error_message = "Invalid direction vector (near zero)";
        RCLCPP_ERROR(node_->get_logger(), "Planning ERROR: %s", report.error_message.c_str());
        return report;
    }
    
    std::vector<double> normalized_dir = {
        direction[0] / norm,
        direction[1] / norm,
        direction[2] / norm
    };
    
    // 5. 计算目标位姿（只改变位置，保持姿态）
    geometry_msgs::msg::Pose target_pose = current_pose;
    target_pose.position.x += normalized_dir[0] * distance;
    target_pose.position.y += normalized_dir[1] * distance;
    target_pose.position.z += normalized_dir[2] * distance;
    
    RCLCPP_INFO(node_->get_logger(), 
                "Planning INFO:   Target EEF pose: [%.3f, %.3f, %.3f]",
                target_pose.position.x, target_pose.position.y, target_pose.position.z);
    
    // 6. 计算笛卡尔路径
    std::vector<geometry_msgs::msg::Pose> waypoints;
    waypoints.push_back(target_pose);
    
    moveit_msgs::msg::RobotTrajectory trajectory;
    const double jump_threshold = 0.0;  // 禁用跳跃检测
    
    double fraction = move_group->computeCartesianPath(
        waypoints, eef_step, jump_threshold, trajectory);
    
    RCLCPP_INFO(node_->get_logger(), 
                "Planning INFO:   Cartesian path: %.1f%% complete (%zu points)",
                fraction * 100.0, trajectory.joint_trajectory.points.size());
    
    // 7. 检查完成度
    if (fraction < min_fraction) {
        report.result = PlanningResult::FAILED_LEFT_ARM;  // 或根据arm_name判断
        report.error_message = "Cartesian path incomplete (fraction: " + 
                              std::to_string(fraction) + ")";
        RCLCPP_ERROR(node_->get_logger(), "Planning ERROR: %s", report.error_message.c_str());
        return report;
    }
    
    // 8. 保存成功的规划
    last_successful_plan_.trajectory_ = trajectory;
    last_successful_arm_ = arm_name;
    
    auto end_time = std::chrono::high_resolution_clock::now();
    report.planning_duration = std::chrono::duration<double>(end_time - start_time).count();
    report.result = PlanningResult::SUCCESS;
    report.successful_arm = arm_name;
    report.error_message = "";
    
    RCLCPP_INFO(node_->get_logger(), 
                "Planning INFO: [Core Planner] Cartesian move SUCCESS (duration: %.3fs)",
                report.planning_duration);
    
    return report;
}

/******************************************************************************
 * SECTION 3: 任务规划 (Planning Tasks)
 *****************************************************************************/

// 任务规划1a: Phase1 - 规划到接近位置
G1MotionPlanner::PlanningReport G1MotionPlanner::planGraspPhase1Approach(
    const geometry_msgs::msg::PoseStamped& target_pose) {
    
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    RCLCPP_INFO(node_->get_logger(), "[GRASP PHASE 1] Planning approach to target...");
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    
    auto start_time = std::chrono::high_resolution_clock::now();
    PlanningReport report;
    
    // 验证目标姿态
    if (!isValidOrientation(target_pose.pose.orientation)) {
        report.result = PlanningResult::INVALID_POSE;
        report.error_message = "Invalid orientation";
        return report;
    }
    
    RCLCPP_INFO(node_->get_logger(), "[GRASP PHASE 1] Target grasp pose: [%.3f, %.3f, %.3f]",
                target_pose.pose.position.x, target_pose.pose.position.y, target_pose.pose.position.z);
    
    // 保存目标位姿供Phase2使用
    last_grasp_target_ = target_pose;
    
    // Step 1: 计算approach位姿
    auto approach_pose = calculateApproachPose(target_pose, config_.approach_offset);
    RCLCPP_INFO(node_->get_logger(), "[GRASP PHASE 1] Approach pose: [%.3f, %.3f, %.3f] (offset: %.3fm)",
                approach_pose.pose.position.x, approach_pose.pose.position.y, approach_pose.pose.position.z,
                config_.approach_offset);
    
    // Step 2: 关节空间规划到approach位置
    auto arm_order = getArmPlanningOrder();
    bool approach_success = false;
    std::string successful_arm;
    
    for (const auto& arm_name : arm_order) {
        auto phase1_report = planJointSpace(arm_name, approach_pose, nullptr);
        if (phase1_report.result == PlanningResult::SUCCESS) {
            approach_success = true;
            successful_arm = arm_name;
            approach_plan_ = last_successful_plan_;
            RCLCPP_INFO(node_->get_logger(), "[GRASP PHASE 1] Planning SUCCESS with %s", arm_name.c_str());
            break;
        } else {
            RCLCPP_WARN(node_->get_logger(), "[GRASP PHASE 1] Planning FAILED for %s", arm_name.c_str());
        }
    }
    
    if (!approach_success) {
        report.result = PlanningResult::FAILED_BOTH_ARMS;
        report.error_message = "Failed to plan approach (Phase1)";
        RCLCPP_ERROR(node_->get_logger(), "[GRASP PHASE 1] Planning FAILED");
        return report;
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    report.planning_duration = std::chrono::duration<double>(end_time - start_time).count();
    report.result = PlanningResult::SUCCESS;
    report.successful_arm = successful_arm;
    
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    RCLCPP_INFO(node_->get_logger(), "[GRASP PHASE 1] Planning COMPLETED (%.3fs, %zu points)",
                report.planning_duration, approach_plan_.trajectory_.joint_trajectory.points.size());
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    
    return report;
}

// 任务规划1b: Phase2 - 基于Phase1终点规划最终下降
G1MotionPlanner::PlanningReport G1MotionPlanner::planGraspPhase2FinalGrasp(
    const std::string& arm_name) {
    
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    RCLCPP_INFO(node_->get_logger(), "[GRASP PHASE 2] Planning final descent with %s...", arm_name.c_str());
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    
    auto start_time = std::chrono::high_resolution_clock::now();
    PlanningReport report;
    
    // 检查是否有Phase1轨迹
    if (approach_plan_.trajectory_.joint_trajectory.points.empty()) {
        report.result = PlanningResult::FAILED_BOTH_ARMS;
        report.error_message = "No Phase1 plan available. Must call planGraspPhase1Approach() first";
        RCLCPP_ERROR(node_->get_logger(), "[GRASP PHASE 2] %s", report.error_message.c_str());
        return report;
    }
    
    if (last_grasp_target_.header.frame_id.empty()) {
        report.result = PlanningResult::FAILED_BOTH_ARMS;
        report.error_message = "No grasp target available";
        RCLCPP_ERROR(node_->get_logger(), "[GRASP PHASE 2] %s", report.error_message.c_str());
        return report;
    }
    
    auto move_group = (arm_name == "left_arm") ? left_arm_move_group_ : right_arm_move_group_;
    
    // Step 1: 提取Phase1轨迹的终点关节状态
    RCLCPP_INFO(node_->get_logger(), "[GRASP PHASE 2 Step 1] Extracting Phase1 endpoint state...");
    moveit::core::RobotStatePtr approach_end_state(new moveit::core::RobotState(move_group->getRobotModel()));
    const auto& joint_traj = approach_plan_.trajectory_.joint_trajectory;
    const auto& last_point = joint_traj.points.back();
    approach_end_state->setVariablePositions(joint_traj.joint_names, last_point.positions);
    approach_end_state->update();
    
    // Step 2: 将Phase1的终点设为Phase2的起点（保证轨迹连续性）
    RCLCPP_INFO(node_->get_logger(), "[GRASP PHASE 2 Step 2] Setting start state and planning Cartesian path...");
    move_group->setStartState(*approach_end_state);
    
    // 使用笛卡尔路径规划：保持姿态不变，只移动位置到最终目标
    std::vector<geometry_msgs::msg::Pose> waypoints;
    waypoints.push_back(last_grasp_target_.pose);  // 直接到目标位置
    
    moveit_msgs::msg::RobotTrajectory trajectory;
    const double jump_threshold = 0.0;  // 禁用跳跃检测
    const double eef_step = 0.01;  // 1cm步长
    double fraction = move_group->computeCartesianPath(
        waypoints, eef_step, jump_threshold, trajectory);
    
    // 恢复起始状态为当前实际状态
    move_group->setStartStateToCurrentState();
    
    RCLCPP_INFO(node_->get_logger(), "[GRASP PHASE 2] Cartesian path %.1f%% complete", fraction * 100);
    
    if (fraction < 0.95) {  // 至少完成95%的路径
        report.result = PlanningResult::FAILED_BOTH_ARMS;
        report.error_message = "Cartesian path incomplete (fraction: " + std::to_string(fraction) + ")";
        RCLCPP_ERROR(node_->get_logger(), "[GRASP PHASE 2] %s", report.error_message.c_str());
        return report;
    }
    
    // 将笛卡尔轨迹转换为Plan格式
    moveit::planning_interface::MoveGroupInterface::Plan phase2_plan;
    phase2_plan.trajectory_ = trajectory;
    
    // 保存Phase2轨迹
    final_approach_plan_ = phase2_plan;
    last_successful_plan_ = phase2_plan;
    
    auto end_time = std::chrono::high_resolution_clock::now();
    report.planning_duration = std::chrono::duration<double>(end_time - start_time).count();
    report.result = PlanningResult::SUCCESS;
    report.successful_arm = arm_name;
    
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    RCLCPP_INFO(node_->get_logger(), "[GRASP PHASE 2] Planning COMPLETED (%.3fs, %zu points)",
                report.planning_duration, final_approach_plan_.trajectory_.joint_trajectory.points.size());
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    
    return report;
}

// 向后兼容：两阶段抓取任务（一次性规划）
G1MotionPlanner::PlanningReport G1MotionPlanner::planGraspTask(
    const geometry_msgs::msg::PoseStamped& target_pose) {
    RCLCPP_WARN(node_->get_logger(), "[DEPRECATED] planGraspTask() is deprecated. Use planGraspPhase1Approach() + planGraspPhase2FinalGrasp()");
    
    // Phase1
    auto phase1_report = planGraspPhase1Approach(target_pose);
    if (phase1_report.result != PlanningResult::SUCCESS) {
        return phase1_report;
    }
    
    // Phase2 (使用Phase1的规划终点)
    auto phase2_report = planGraspPhase2FinalGrasp(phase1_report.successful_arm);
    return phase2_report;
}

// 任务规划2: 返回到PRE_GRASP任务（抓取后抬升）
G1MotionPlanner::PlanningReport G1MotionPlanner::planReturnToPreGraspTask(
    const sensor_msgs::msg::JointState::SharedPtr& locked_joint_state,
    double lift_height) {
    
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    RCLCPP_INFO(node_->get_logger(), "[RETURN TO PRE-GRASP TASK] Planning lift (%.1fmm upward)...", lift_height * 1000);
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    
    auto start_time = std::chrono::high_resolution_clock::now();
    PlanningReport report;
    
    if (!locked_joint_state) {
        report.result = PlanningResult::FAILED_LEFT_ARM;
        report.error_message = "No locked joint state provided";
        RCLCPP_ERROR(node_->get_logger(), "[RETURN TO PRE-GRASP TASK] %s", report.error_message.c_str());
        return report;
    }
    
    // Step 1: 从locked_joint_state构造RobotState（使用上次成功的手臂）
    std::string active_arm = last_successful_arm_.empty() ? "left_arm" : last_successful_arm_;
    auto& active_move_group = (active_arm == "left_arm") ? *left_arm_move_group_ : *right_arm_move_group_;
    
    RCLCPP_INFO(node_->get_logger(), "[RETURN TO PRE-GRASP TASK Step 1] Creating RobotState from locked joints using %s...",
                active_arm.c_str());
    auto current_state = createRobotStateFromJoints(locked_joint_state, active_move_group);
    
    if (!current_state) {
        report.result = PlanningResult::FAILED_LEFT_ARM;
        report.error_message = "Failed to create RobotState from locked joints";
        RCLCPP_ERROR(node_->get_logger(), "[RETURN TO PRE-GRASP TASK] %s", report.error_message.c_str());
        return report;
    }
    
    // Step 2: 笛卡尔抬升
    RCLCPP_INFO(node_->get_logger(), "[RETURN TO PRE-GRASP TASK Step 2] Planning Cartesian lift with %s...",
                active_arm.c_str());
    std::vector<double> lift_direction = {0.0, 0.0, 1.0};  // Z轴向上
    
    auto lift_report = planCartesianMove(
        active_arm,
        lift_direction,
        lift_height,
        current_state,
        0.001,  // 1mm步长
        0.1    // 10%完成度要求（降低要求，因为30mm距离较短）
    );
    
    if (lift_report.result != PlanningResult::SUCCESS) {
        report.result = PlanningResult::FAILED_LEFT_ARM;
        report.error_message = "Failed to plan Cartesian lift: " + lift_report.error_message;
        RCLCPP_ERROR(node_->get_logger(), "[RETURN TO PRE-GRASP TASK] %s", report.error_message.c_str());
        return report;
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    report.planning_duration = std::chrono::duration<double>(end_time - start_time).count();
    report.result = PlanningResult::SUCCESS;
    report.successful_arm = lift_report.successful_arm;
    
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    RCLCPP_INFO(node_->get_logger(), "[RETURN TO PRE-GRASP TASK] Planning COMPLETED (%.3fs, %zu points)",
                report.planning_duration, last_successful_plan_.trajectory_.joint_trajectory.points.size());
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    
    return report;
}

// 任务规划3: 归零任务
G1MotionPlanner::PlanningReport G1MotionPlanner::planHomeTask(const std::string& target_name) {
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    RCLCPP_INFO(node_->get_logger(), "[HOME TASK] Planning to named target '%s'...", target_name.c_str());
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    
    auto start_time = std::chrono::high_resolution_clock::now();
    PlanningReport report;
    
    // 双臂同时规划到命名位置
    std::vector<std::string> arms = {"left_arm", "right_arm"};
    bool all_success = true;
    
    for (const auto& arm_name : arms) {
        if (!attemptNamedTargetPlanning(arm_name, target_name)) {
            all_success = false;
            RCLCPP_WARN(node_->get_logger(), "[HOME TASK] Planning FAILED for %s", arm_name.c_str());
        } else {
            RCLCPP_INFO(node_->get_logger(), "[HOME TASK] Planning SUCCESS for %s", arm_name.c_str());
        }
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    report.planning_duration = std::chrono::duration<double>(end_time - start_time).count();
    report.result = all_success ? PlanningResult::SUCCESS : PlanningResult::FAILED_BOTH_ARMS;
    report.successful_arm = all_success ? "dual_arm" : "";
    
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    RCLCPP_INFO(node_->get_logger(), "[HOME TASK] Planning %s (%.3fs)",
                all_success ? "COMPLETED" : "FAILED", report.planning_duration);
    RCLCPP_INFO(node_->get_logger(), "============================================================");
    
    return report;
}

/******************************************************************************
 * SECTION 4: 向后兼容接口 (Deprecated)
 *****************************************************************************/

// 规划到目标位姿（单段轨迹）- 向后兼容
G1MotionPlanner::PlanningReport G1MotionPlanner::planToTarget(
    const geometry_msgs::msg::PoseStamped& target_pose) {
    
    // 【向后兼容】使用双臂容错策略规划到目标位置
    RCLCPP_WARN(node_->get_logger(), "Planning WARN: planToTarget() is deprecated, use planJointSpace() instead");
    
    auto start_time = std::chrono::high_resolution_clock::now();
    PlanningReport report;
    
    // 验证目标姿态四元数是否合法
    if (!isValidOrientation(target_pose.pose.orientation)) {
        report.result = PlanningResult::INVALID_POSE;
        report.error_message = "Invalid orientation";
        return report;
    }
    
    // 根据臂选择模式获取尝试顺序
    auto arms_to_try = getArmPlanningOrder();
    
    // 遍历每个臂进行规划尝试
    for (const auto& arm_name : arms_to_try) {
        auto arm_report = planJointSpace(arm_name, target_pose, nullptr);
        if (arm_report.result == PlanningResult::SUCCESS) {
            report = arm_report;
            return report;
        }
    }
    
    // 所有臂都失败
    auto end_time = std::chrono::high_resolution_clock::now();
    report.planning_duration = std::chrono::duration<double>(end_time - start_time).count();
    report.result = PlanningResult::FAILED_BOTH_ARMS;
    report.error_message = "Both arms failed";
    return report;
}

// 两阶段抓取规划 - 向后兼容
G1MotionPlanner::PlanningReport G1MotionPlanner::planApproachAndGrasp(
    const geometry_msgs::msg::PoseStamped& target_pose) {
    
    RCLCPP_WARN(node_->get_logger(), "Planning WARN: planApproachAndGrasp() is deprecated, use planGraspTask() instead");
    return planGraspTask(target_pose);
}

// 规划到命名位置 - 向后兼容
G1MotionPlanner::PlanningReport G1MotionPlanner::planToNamedTarget(const std::string& target_name) {
    RCLCPP_WARN(node_->get_logger(), "Planning WARN: planToNamedTarget() is deprecated, use planHomeTask() instead");
    return planHomeTask(target_name);
}

/******************************************************************************
 * SECTION 5: 结果查询
 *****************************************************************************/

moveit::planning_interface::MoveGroupInterface::Plan G1MotionPlanner::getLastSuccessfulPlan() const {
    return last_successful_plan_;
}

std::string G1MotionPlanner::getLastSuccessfulArm() const {
    return last_successful_arm_;
}

moveit::planning_interface::MoveGroupInterface::Plan G1MotionPlanner::getApproachPlan() const {
    return approach_plan_;
}

moveit::planning_interface::MoveGroupInterface::Plan G1MotionPlanner::getFinalApproachPlan() const {
    return final_approach_plan_;
}

/******************************************************************************
 * SECTION 6: 内部辅助函数 (Helper Functions)
 *****************************************************************************/

// 提取轨迹终点的关节状态
moveit::core::RobotStatePtr G1MotionPlanner::extractEndState(
    const moveit::planning_interface::MoveGroupInterface::Plan& plan,
    const moveit::planning_interface::MoveGroupInterface& move_group) {
    
    moveit::core::RobotStatePtr end_state(new moveit::core::RobotState(move_group.getRobotModel()));
    
    const auto& joint_traj = plan.trajectory_.joint_trajectory;
    if (!joint_traj.points.empty()) {
        const auto& last_point = joint_traj.points.back();
        // 只设置轨迹中的关节（例如7个手臂关节）
        // 注意：这个状态不能用于FK计算完整的末端位置，只能用于设置起始状态
        end_state->setVariablePositions(joint_traj.joint_names, last_point.positions);
        end_state->update();
        
        RCLCPP_INFO(node_->get_logger(), "Helper INFO: Extracted end state from trajectory (%zu joints)",
                    joint_traj.joint_names.size());
    } else {
        RCLCPP_WARN(node_->get_logger(), "Helper WARN: Empty trajectory, using default state");
        end_state->setToDefaultValues();
    }
    
    return end_state;
}

// 从JointState消息创建RobotState
moveit::core::RobotStatePtr G1MotionPlanner::createRobotStateFromJoints(
    const sensor_msgs::msg::JointState::SharedPtr& joint_state,
    const moveit::planning_interface::MoveGroupInterface& move_group) {
    
    if (!joint_state) {
        RCLCPP_ERROR(node_->get_logger(), "Helper ERROR: Null joint_state pointer");
        return nullptr;
    }
    
    moveit::core::RobotStatePtr robot_state(new moveit::core::RobotState(move_group.getRobotModel()));
    
    // 设置为默认值
    robot_state->setToDefaultValues();
    
    // 更新关节值
    for (size_t i = 0; i < joint_state->name.size(); ++i) {
        // MoveIt 2 使用 getJointModel() 检查关节是否存在
        if (robot_state->getRobotModel()->hasJointModel(joint_state->name[i])) {
            robot_state->setJointPositions(joint_state->name[i], &joint_state->position[i]);
        }
    }
    
    robot_state->update();
    
    RCLCPP_INFO(node_->get_logger(), "Helper INFO: Created RobotState from %zu joints", joint_state->name.size());
    
    return robot_state;
}

// 获取手臂规划顺序（根据arm_selection_mode决定）
std::vector<std::string> G1MotionPlanner::getArmPlanningOrder() {
    switch (arm_selection_mode_) {
        case ArmSelectionMode::LEFT_FIRST: return {"left_arm", "right_arm"};
        case ArmSelectionMode::RIGHT_FIRST: return {"right_arm", "left_arm"};
        case ArmSelectionMode::SPECIFIC_ARM: return {preferred_arm_};
        case ArmSelectionMode::DUAL_ARM: return {"left_arm", "right_arm"};
        default: return {"left_arm", "right_arm"};
    }
}

// 尝试用单个臂规划到目标位置，根据四元数范数判断是6D规划(位置+姿态)还是3D规划(仅位置)
bool G1MotionPlanner::attemptSingleArmPlanning(
    const std::string& arm_name,
    const geometry_msgs::msg::PoseStamped& target_pose) {
    
    auto& move_group = (arm_name == "left_arm") ? *left_arm_move_group_ : *right_arm_move_group_;
    
    applyPlanningConfig(move_group, false);
    move_group.setStartStateToCurrentState();
    move_group.setPoseReferenceFrame(target_pose.header.frame_id);
    
    double quat_norm = sqrt(
        target_pose.pose.orientation.x * target_pose.pose.orientation.x +
        target_pose.pose.orientation.y * target_pose.pose.orientation.y +
        target_pose.pose.orientation.z * target_pose.pose.orientation.z +
        target_pose.pose.orientation.w * target_pose.pose.orientation.w
    );
    
    if (quat_norm > 0.9 && quat_norm < 1.1) {
        move_group.setPoseTarget(target_pose.pose);
        move_group.setGoalOrientationTolerance(config_.orientation_tolerance);
        move_group.clearPathConstraints();
    } else {
        move_group.clearPathConstraints();
        move_group.setPositionTarget(
            target_pose.pose.position.x,
            target_pose.pose.position.y,
            target_pose.pose.position.z
        );
    }
    
    moveit::planning_interface::MoveGroupInterface::Plan plan;
    auto result = move_group.plan(plan);
    
    if (result == moveit::core::MoveItErrorCode::SUCCESS) {
        last_successful_plan_ = plan;
        return true;
    }
    return false;
}

// 尝试用单个臂规划到命名位置（使用Home配置的保守速度）
bool G1MotionPlanner::attemptNamedTargetPlanning(
    const std::string& arm_name,
    const std::string& target_name) {
    
    auto& move_group = (arm_name == "left_arm") ? *left_arm_move_group_ : *right_arm_move_group_;
    
    applyPlanningConfig(move_group, true);
    
    if (!move_group.setNamedTarget(target_name)) {
        return false;
    }
    
    moveit::planning_interface::MoveGroupInterface::Plan plan;
    auto result = move_group.plan(plan);
    
    if (result == moveit::core::MoveItErrorCode::SUCCESS) {
        last_successful_plan_ = plan;
        return true;
    }
    return false;
}

// 应用规划配置参数到MoveGroup，use_home_config=true时使用更保守的速度（用于Home动作）
void G1MotionPlanner::applyPlanningConfig(
    moveit::planning_interface::MoveGroupInterface& move_group,
    bool use_home_config) {
    
    if (use_home_config) {
        move_group.setMaxVelocityScalingFactor(config_.home_velocity_scaling);
        move_group.setMaxAccelerationScalingFactor(config_.home_acceleration_scaling);
    } else {
        move_group.setMaxVelocityScalingFactor(config_.velocity_scaling);
        move_group.setMaxAccelerationScalingFactor(config_.acceleration_scaling);
    }
    
    move_group.setPlanningTime(config_.planning_time);
    move_group.setNumPlanningAttempts(config_.planning_attempts);
    
    if (!config_.planner_id.empty()) {
        move_group.setPlannerId(config_.planner_id);
    }
}

// 验证四元数是否合法（单位四元数的范数应为1.0，允许±10%误差）
bool G1MotionPlanner::isValidOrientation(const geometry_msgs::msg::Quaternion& quat) {
    double norm = sqrt(quat.x * quat.x + quat.y * quat.y + quat.z * quat.z + quat.w * quat.w);
    return (norm > 0.9 && norm < 1.1);
}

// 计算接近位置：在目标位置的position.z方向上偏移offset_distance（单位:米）
// 注意：这是在position的z坐标上加偏移，不是姿态偏移
geometry_msgs::msg::PoseStamped G1MotionPlanner::calculateApproachPose(
    const geometry_msgs::msg::PoseStamped& target_pose, 
    double offset_distance) {
    
    geometry_msgs::msg::PoseStamped approach_pose = target_pose;
    approach_pose.pose.position.z = target_pose.pose.position.z + offset_distance;
    return approach_pose;
}

// 在目标位置添加虚拟碰撞平面（模拟桌面），防止手臂从下方穿过
void G1MotionPlanner::addCollisionPlane(
    const geometry_msgs::msg::PoseStamped& target_pose,
    moveit::planning_interface::MoveGroupInterface& /*move_group*/) {
    
    moveit_msgs::msg::CollisionObject collision_plane;
    collision_plane.header.frame_id = target_pose.header.frame_id;
    collision_plane.id = "grasp_collision_plane";
    
    shape_msgs::msg::SolidPrimitive primitive;
    primitive.type = primitive.BOX;
    primitive.dimensions.resize(3);
    primitive.dimensions[0] = config_.collision_plane_size_x;
    primitive.dimensions[1] = config_.collision_plane_size_y;
    primitive.dimensions[2] = config_.collision_plane_thickness;
    
    geometry_msgs::msg::Pose plane_pose;
    plane_pose.position = target_pose.pose.position;
    plane_pose.orientation.w = 1.0;
    
    collision_plane.primitives.push_back(primitive);
    collision_plane.primitive_poses.push_back(plane_pose);
    collision_plane.operation = collision_plane.ADD;
    
    moveit::planning_interface::PlanningSceneInterface planning_scene_interface;
    std::vector<moveit_msgs::msg::CollisionObject> collision_objects;
    collision_objects.push_back(collision_plane);
    planning_scene_interface.addCollisionObjects(collision_objects);
    
    rclcpp::sleep_for(std::chrono::milliseconds(config_.collision_scene_update_delay_ms));
}

// 移除之前添加的碰撞平面
void G1MotionPlanner::removeCollisionPlane() {
    moveit::planning_interface::PlanningSceneInterface planning_scene_interface;
    planning_scene_interface.removeCollisionObjects({"grasp_collision_plane"});
}

// 将YAML字符串转换为枚举类型
G1MotionPlanner::ArmSelectionMode G1MotionPlanner::stringToArmSelectionMode(const std::string& mode_str) {
    if (mode_str == "LEFT_FIRST") return ArmSelectionMode::LEFT_FIRST;
    if (mode_str == "RIGHT_FIRST") return ArmSelectionMode::RIGHT_FIRST;
    if (mode_str == "SPECIFIC_ARM") return ArmSelectionMode::SPECIFIC_ARM;
    if (mode_str == "DUAL_ARM") return ArmSelectionMode::DUAL_ARM;
    return ArmSelectionMode::LEFT_FIRST;
}

} // namespace g1_control
