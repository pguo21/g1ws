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
    
    RCLCPP_INFO(node_->get_logger(), "Planning INFO: Config loaded: vel=%.2f, acc=%.2f",
                config_.velocity_scaling, config_.acceleration_scaling);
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
 * SECTION 2: 核心规划接口
 *****************************************************************************/

 // 规划到目标位姿（单段轨迹）
G1MotionPlanner::PlanningReport G1MotionPlanner::planToTarget(
    const geometry_msgs::msg::PoseStamped& target_pose) {
    
    // 【基础规划】直接规划到目标位置，支持双臂容错
    auto start_time = std::chrono::high_resolution_clock::now();
    PlanningReport report;
    
    // 步骤1: 验证目标姿态四元数是否合法
    if (!isValidOrientation(target_pose.pose.orientation)) {
        report.result = PlanningResult::INVALID_POSE;
        report.error_message = "Invalid orientation";
        return report;
    }
    
    // 步骤2: 根据臂选择模式获取尝试顺序
    auto arms_to_try = getArmPlanningOrder();
    
    // 步骤3: 遍历每个臂进行规划尝试
    for (const auto& arm_name : arms_to_try) {
        if (attemptSingleArmPlanning(arm_name, target_pose)) {
            // 规划成功，记录结果并返回
            auto end_time = std::chrono::high_resolution_clock::now();
            report.planning_duration = std::chrono::duration<double>(end_time - start_time).count();
            report.result = PlanningResult::SUCCESS;
            report.successful_arm = arm_name;
            last_successful_arm_ = arm_name;
            return report;
        }
    }
    
    // 步骤4: 所有臂都失败
    auto end_time = std::chrono::high_resolution_clock::now();
    report.planning_duration = std::chrono::duration<double>(end_time - start_time).count();
    report.result = PlanningResult::FAILED_BOTH_ARMS;
    report.error_message = "Both arms failed";
    return report;
}

// 两阶段抓取规划
G1MotionPlanner::PlanningReport G1MotionPlanner::planApproachAndGrasp(
    const geometry_msgs::msg::PoseStamped& target_pose) {
    
    // 【两阶段抓取规划】Phase1:接近位置 → Phase2:最终下降
    auto start_time = std::chrono::high_resolution_clock::now();
    PlanningReport report;
    
    // 验证目标姿态
    if (!isValidOrientation(target_pose.pose.orientation)) {
        report.result = PlanningResult::INVALID_POSE;
        report.error_message = "Invalid orientation";
        return report;
    }
    
    // ========== Phase 1: 规划到接近位置 (target.position.z + offset) ==========
    auto approach_pose = calculateApproachPose(target_pose, config_.approach_offset);
    auto arm_order = getArmPlanningOrder();
    bool approach_success = false;
    std::string successful_arm;
    
    // 尝试双臂规划到接近位置
    for (const auto& arm_name : arm_order) {
        RCLCPP_INFO(node_->get_logger(), "Planning INFO: Attempting approach planning for %s...", arm_name.c_str());
        if (attemptSingleArmPlanning(arm_name, approach_pose)) {
            approach_success = true;
            successful_arm = arm_name;
            last_successful_arm_ = arm_name;
            approach_plan_ = last_successful_plan_;
            RCLCPP_INFO(node_->get_logger(), "Planning INFO: Approach planning SUCCESS for %s", arm_name.c_str());
            break;
        } else {
            RCLCPP_WARN(node_->get_logger(), "Planning WARN: Approach planning FAILED for %s", arm_name.c_str());
        }
    }
    
    if (!approach_success) {
        report.result = PlanningResult::FAILED_BOTH_ARMS;
        report.error_message = "Failed to plan approach";
        return report;
    }
    
    // ========== Phase 2: 从接近位置下降到最终抓取位置（笛卡尔路径，保持姿态）==========
    RCLCPP_INFO(node_->get_logger(), "Planning INFO: Starting final grasp planning (Cartesian) for %s...", successful_arm.c_str());
    auto& move_group = (successful_arm == "left_arm") ? left_arm_move_group_ : right_arm_move_group_;
    
    // 提取Phase1轨迹的终点关节状态
    moveit::core::RobotStatePtr approach_end_state(new moveit::core::RobotState(move_group->getRobotModel()));
    const auto& joint_traj = approach_plan_.trajectory_.joint_trajectory;
    if (!joint_traj.points.empty()) {
        const auto& last_point = joint_traj.points.back();
        approach_end_state->setVariablePositions(joint_traj.joint_names, last_point.positions);
        approach_end_state->update();
        // 将Phase1的终点设为Phase2的起点（保证轨迹连续性）
        move_group->setStartState(*approach_end_state);
    }
    
    // 使用笛卡尔路径规划：保持姿态不变，只移动位置
    std::vector<geometry_msgs::msg::Pose> waypoints;
    waypoints.push_back(target_pose.pose);  // 直接到目标位置
    
    moveit_msgs::msg::RobotTrajectory trajectory;
    const double jump_threshold = 0.0;  // 禁用跳跃检测
    const double eef_step = 0.01;  // 1cm步长
    double fraction = move_group->computeCartesianPath(
        waypoints, eef_step, jump_threshold, trajectory);
    
    // 恢复起始状态为当前实际状态
    move_group->setStartStateToCurrentState();
    
    if (fraction < 0.95) {  // 至少完成95%的路径
        report.result = PlanningResult::FAILED_BOTH_ARMS;
        report.error_message = "Failed to plan Cartesian path (fraction: " + std::to_string(fraction) + ")";
        RCLCPP_ERROR(node_->get_logger(), "Planning ERROR: Cartesian path only %.2f%% complete", fraction * 100);
        return report;
    }
    
    // 将笛卡尔轨迹转换为Plan格式
    moveit::planning_interface::MoveGroupInterface::Plan phase2_plan;
    phase2_plan.trajectory_ = trajectory;
    
    RCLCPP_INFO(node_->get_logger(), "Planning INFO: Cartesian path %.2f%% complete", fraction * 100);
    
    // 保存Phase2轨迹
    final_approach_plan_ = phase2_plan;
    last_successful_plan_ = phase2_plan;
    
    auto end_time = std::chrono::high_resolution_clock::now();
    report.planning_duration = std::chrono::duration<double>(end_time - start_time).count();
    report.result = PlanningResult::SUCCESS;
    report.successful_arm = successful_arm;
    return report;
}

// 规划到命名位置
G1MotionPlanner::PlanningReport G1MotionPlanner::planToNamedTarget(const std::string& target_name) {
    // 【命名位置规划】规划到SRDF文件中定义的命名位置（如"home"）
    auto start_time = std::chrono::high_resolution_clock::now();
    PlanningReport report;
    
    // 双臂同时规划到命名位置
    std::vector<std::string> arms = {"left_arm", "right_arm"};
    bool all_success = true;
    
    for (const auto& arm_name : arms) {
        if (!attemptNamedTargetPlanning(arm_name, target_name)) {
            all_success = false;
        }
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    report.planning_duration = std::chrono::duration<double>(end_time - start_time).count();
    report.result = all_success ? PlanningResult::SUCCESS : PlanningResult::FAILED_BOTH_ARMS;
    report.successful_arm = all_success ? "dual_arm" : "";
    return report;
}

/******************************************************************************
 * SECTION 3: 结果查询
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
 * SECTION 4: 内部辅助函数
 *****************************************************************************/

// 根据臂选择模式返回规划尝试顺序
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
