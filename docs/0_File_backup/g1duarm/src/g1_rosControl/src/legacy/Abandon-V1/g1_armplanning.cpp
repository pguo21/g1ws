#include "g1_armplanning.hpp"
#include <cmath>
#include <chrono>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2/LinearMath/Matrix3x3.h>
#include <moveit/planning_scene_interface/planning_scene_interface.h>
#include <moveit_msgs/msg/orientation_constraint.hpp>
#include <moveit_msgs/msg/constraints.hpp>
#include <moveit_msgs/msg/collision_object.hpp>
#include <moveit_msgs/msg/allowed_collision_matrix.hpp>
#include <moveit_msgs/msg/planning_scene.hpp>
#include <shape_msgs/msg/solid_primitive.hpp>

namespace g1_control {

G1ArmPlanning::G1ArmPlanning(
    rclcpp::Node::SharedPtr node,
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> left_move_group,
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> right_move_group
) : node_(node),
    left_arm_move_group_(left_move_group),
    right_arm_move_group_(right_move_group),
    arm_selection_mode_(ArmSelectionMode::LEFT_FIRST),
    preferred_arm_("left_arm")
{
    RCLCPP_INFO(node_->get_logger(), "🎯 G1ArmPlanning module initialized");
}

void G1ArmPlanning::setArmSelectionMode(ArmSelectionMode mode) {
    arm_selection_mode_ = mode;
    RCLCPP_INFO(node_->get_logger(), "📋 Arm selection mode updated");
}

void G1ArmPlanning::setPreferredArm(const std::string& arm_name) {
    preferred_arm_ = arm_name;
    RCLCPP_INFO(node_->get_logger(), "🦾 Preferred arm set to: %s", arm_name.c_str());
}

void G1ArmPlanning::setPlanningConfig(const PlanningConfig& config) {
    config_ = config;
    RCLCPP_INFO(node_->get_logger(), "⚙️ Planning config updated: vel=%.2f, acc=%.2f, time=%.1fs, attempts=%d",
                config_.velocity_scaling, config_.acceleration_scaling, 
                config_.planning_time, config_.planning_attempts);
}

G1ArmPlanning::PlanningReport G1ArmPlanning::planToTarget(const geometry_msgs::msg::PoseStamped& target_pose) {
    auto start_time = std::chrono::high_resolution_clock::now();
    PlanningReport report;
    
    RCLCPP_INFO(node_->get_logger(), "🎯 Starting planning to target pose...");
    
    // 验证姿态有效性
    if (!isValidOrientation(target_pose.pose.orientation)) {
        report.result = PlanningResult::INVALID_POSE;
        report.error_message = "Invalid orientation in target pose";
        RCLCPP_ERROR(node_->get_logger(), "❌ %s", report.error_message.c_str());
        return report;
    }
    
    // 获取规划顺序
    std::vector<std::string> arms_to_try = getArmPlanningOrder();
    
    for (const auto& arm_name : arms_to_try) {
        RCLCPP_INFO(node_->get_logger(), "🦾 Attempting planning with %s...", arm_name.c_str());
        
        if (attemptSingleArmPlanning(arm_name, target_pose)) {
            auto end_time = std::chrono::high_resolution_clock::now();
            report.planning_duration = std::chrono::duration<double>(end_time - start_time).count();
            
            report.result = PlanningResult::SUCCESS;
            report.successful_arm = arm_name;
            last_successful_arm_ = arm_name;
            
            RCLCPP_INFO(node_->get_logger(), "✅ Planning successful with %s (%.3fs)", 
                       arm_name.c_str(), report.planning_duration);
            return report;
        }
        
        RCLCPP_WARN(node_->get_logger(), "❌ %s planning failed, trying next...", arm_name.c_str());
    }
    
    // 所有手臂都失败
    auto end_time = std::chrono::high_resolution_clock::now();
    report.planning_duration = std::chrono::duration<double>(end_time - start_time).count();
    report.result = PlanningResult::FAILED_BOTH_ARMS;
    report.error_message = "Both arms failed to plan trajectory";
    
    RCLCPP_ERROR(node_->get_logger(), "❌ All arms failed to plan (%.3fs)", report.planning_duration);
    return report;
}

G1ArmPlanning::PlanningReport G1ArmPlanning::planToNamedTarget(const std::string& target_name) {
    auto start_time = std::chrono::high_resolution_clock::now();
    PlanningReport report;
    
    RCLCPP_INFO(node_->get_logger(), "🏠 Planning to named target: %s", target_name.c_str());
    
    // 对于命名目标，通常需要双臂协调
    std::vector<std::string> arms = {"left_arm", "right_arm"};
    
    bool all_success = true;
    for (const auto& arm_name : arms) {
        std::string arm_target = (arm_name == "left_arm") ? "left_" + target_name : "right_" + target_name;
        
        if (!attemptNamedTargetPlanning(arm_name, arm_target)) {
            all_success = false;
            RCLCPP_WARN(node_->get_logger(), "❌ %s failed to plan to %s", arm_name.c_str(), arm_target.c_str());
        }
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    report.planning_duration = std::chrono::duration<double>(end_time - start_time).count();
    
    if (all_success) {
        report.result = PlanningResult::SUCCESS;
        report.successful_arm = "dual_arm";
        RCLCPP_INFO(node_->get_logger(), "✅ Dual arm planning to %s successful (%.3fs)", 
                   target_name.c_str(), report.planning_duration);
    } else {
        report.result = PlanningResult::FAILED_BOTH_ARMS;
        report.error_message = "Failed to plan dual arm named target";
        RCLCPP_ERROR(node_->get_logger(), "❌ Dual arm planning failed (%.3fs)", report.planning_duration);
    }
    
    return report;
}

moveit::planning_interface::MoveGroupInterface::Plan G1ArmPlanning::getLastSuccessfulPlan() const {
    return last_successful_plan_;
}

moveit::planning_interface::MoveGroupInterface::Plan G1ArmPlanning::getApproachPlan() const {
    return approach_plan_;
}

std::string G1ArmPlanning::getLastSuccessfulArm() const {
    return last_successful_arm_;
}

std::vector<std::string> G1ArmPlanning::getArmPlanningOrder() {
    switch (arm_selection_mode_) {
        case ArmSelectionMode::LEFT_FIRST:
            return {"left_arm", "right_arm"};
        case ArmSelectionMode::RIGHT_FIRST:
            return {"right_arm", "left_arm"};
        case ArmSelectionMode::SPECIFIC_ARM:
            return {preferred_arm_};
        case ArmSelectionMode::DUAL_ARM:
            // 未来扩展：双臂协调规划
            return {"left_arm", "right_arm"};
        default:
            return {"left_arm", "right_arm"};
    }
}

bool G1ArmPlanning::attemptSingleArmPlanning(
    const std::string& arm_name,
    const geometry_msgs::msg::PoseStamped& target_pose
) {
    auto& move_group = (arm_name == "left_arm") ? *left_arm_move_group_ : *right_arm_move_group_;
    
    // 应用规划配置
    applyPlanningConfig(move_group);
    
    // 【关键修复】设置关节偏好约束：引导规划器选择更自然的关节配置
    // 这会让7-DOF冗余机械臂的轨迹更稳定一致
    move_group.setStartStateToCurrentState();
    
    // 设置参考坐标系
    move_group.setPoseReferenceFrame(target_pose.header.frame_id);
    
    // 设置目标位姿（带姿态容差处理）
    double quat_norm = sqrt(
        target_pose.pose.orientation.x * target_pose.pose.orientation.x +
        target_pose.pose.orientation.y * target_pose.pose.orientation.y +
        target_pose.pose.orientation.z * target_pose.pose.orientation.z +
        target_pose.pose.orientation.w * target_pose.pose.orientation.w
    );
    
    if (quat_norm > 0.9 && quat_norm < 1.1) {
        // 有效姿态：使用完整位姿约束
        move_group.setPoseTarget(target_pose.pose);
        move_group.setGoalOrientationTolerance(config_.orientation_tolerance);
        // 不使用path constraints（影响规划成功率）
        move_group.clearPathConstraints();
        
        RCLCPP_INFO(node_->get_logger(), "  🎯 Using pose target with orientation tolerance (seed from current state)");
    } else {
        // 无效姿态：仅约束位置，清除路径约束
        move_group.clearPathConstraints();
        move_group.setPositionTarget(
            target_pose.pose.position.x,
            target_pose.pose.position.y,
            target_pose.pose.position.z
        );
        RCLCPP_INFO(node_->get_logger(), "  🎯 Using position-only target (no path constraints)");
    }
    
    // 执行规划
    moveit::planning_interface::MoveGroupInterface::Plan plan;
    auto result = move_group.plan(plan);
    
    if (result == moveit::core::MoveItErrorCode::SUCCESS) {
        last_successful_plan_ = plan;
        
        // 不在这里执行，由g1_controlmoveit通过action client统一执行
        RCLCPP_INFO(node_->get_logger(), "✅ %s planning successful!", arm_name.c_str());
        return true;
    }
    
    return false;
}

bool G1ArmPlanning::attemptNamedTargetPlanning(
    const std::string& arm_name,
    const std::string& target_name
) {
    auto& move_group = (arm_name == "left_arm") ? *left_arm_move_group_ : *right_arm_move_group_;
    
    // 应用规划配置（归零使用较慢速度）
    PlanningConfig home_config = config_;
    home_config.velocity_scaling = 0.3;
    home_config.acceleration_scaling = 0.3;
    
    move_group.setMaxVelocityScalingFactor(home_config.velocity_scaling);
    move_group.setMaxAccelerationScalingFactor(home_config.acceleration_scaling);
    move_group.setPlanningTime(home_config.planning_time);
    move_group.setNumPlanningAttempts(home_config.planning_attempts);
    
    // 设置命名目标
    if (!move_group.setNamedTarget(target_name)) {
        RCLCPP_ERROR(node_->get_logger(), "  ❌ Failed to set named target: %s", target_name.c_str());
        return false;
    }
    
    // 执行规划
    moveit::planning_interface::MoveGroupInterface::Plan plan;
    auto result = move_group.plan(plan);
    
    if (result == moveit::core::MoveItErrorCode::SUCCESS) {
        last_successful_plan_ = plan;
        
        // 执行轨迹
        RCLCPP_INFO(node_->get_logger(), "🚀 Executing %s trajectory to %s...", arm_name.c_str(), target_name.c_str());
        auto execute_result = move_group.execute(plan);
        
        if (execute_result == moveit::core::MoveItErrorCode::SUCCESS) {
            RCLCPP_INFO(node_->get_logger(), "✅ %s execution successful!", arm_name.c_str());
            return true;
        } else {
            RCLCPP_ERROR(node_->get_logger(), "❌ %s execution failed: %d", arm_name.c_str(), execute_result.val);
            return false;
        }
    }
    
    return false;
}

void G1ArmPlanning::applyPlanningConfig(moveit::planning_interface::MoveGroupInterface& move_group) {
    move_group.setMaxVelocityScalingFactor(config_.velocity_scaling);
    move_group.setMaxAccelerationScalingFactor(config_.acceleration_scaling);
    move_group.setPlanningTime(config_.planning_time);
    move_group.setNumPlanningAttempts(config_.planning_attempts);
    
    if (!config_.planner_id.empty()) {
        move_group.setPlannerId(config_.planner_id);
    }
}

bool G1ArmPlanning::isValidOrientation(const geometry_msgs::msg::Quaternion& quat) {
    double norm = sqrt(quat.x * quat.x + quat.y * quat.y + quat.z * quat.z + quat.w * quat.w);
    return (norm > 0.9 && norm < 1.1);
}

// ========== 接近与抓取策略 ==========

geometry_msgs::msg::PoseStamped G1ArmPlanning::calculateApproachPose(
    const geometry_msgs::msg::PoseStamped& target_pose, double offset_distance) {
    
    geometry_msgs::msg::PoseStamped approach_pose = target_pose;
    
    // 沿世界坐标系的z轴（垂直向上）偏移，保持x和y不变
    approach_pose.pose.position.x = target_pose.pose.position.x;
    approach_pose.pose.position.y = target_pose.pose.position.y;
    approach_pose.pose.position.z = target_pose.pose.position.z + offset_distance;  // 向上偏移
    
    // 姿态保持不变
    
    RCLCPP_INFO(node_->get_logger(), 
        "📐 Approach pose calculated: offset %.3fm along world z-axis (upward)", offset_distance);
    RCLCPP_INFO(node_->get_logger(), 
        "   Target: [%.3f, %.3f, %.3f] -> Approach: [%.3f, %.3f, %.3f]",
        target_pose.pose.position.x, target_pose.pose.position.y, target_pose.pose.position.z,
        approach_pose.pose.position.x, approach_pose.pose.position.y, approach_pose.pose.position.z);
    RCLCPP_INFO(node_->get_logger(),
        "   Approach orientation: [%.3f, %.3f, %.3f, %.3f]",
        approach_pose.pose.orientation.x, approach_pose.pose.orientation.y,
        approach_pose.pose.orientation.z, approach_pose.pose.orientation.w);
    
    return approach_pose;
}

void G1ArmPlanning::addCollisionPlane(
    const geometry_msgs::msg::PoseStamped& target_pose,
    moveit::planning_interface::MoveGroupInterface& move_group) {
    
    // 创建碰撞平面（目标位置下方的无限大平面）
    moveit_msgs::msg::CollisionObject collision_plane;
    collision_plane.header.frame_id = target_pose.header.frame_id;
    collision_plane.id = "grasp_collision_plane";
    
    // 定义平面（使用box代替，z方向很薄，xy方向很大）
    shape_msgs::msg::SolidPrimitive primitive;
    primitive.type = primitive.BOX;
    primitive.dimensions.resize(3);
    primitive.dimensions[0] = 2.0;   // x: 2米宽
    primitive.dimensions[1] = 2.0;   // y: 2米长  
    primitive.dimensions[2] = 0.01;  // z: 1厘米厚（模拟平面）
    
    // 平面位置：在target位置（POS1所在平面，POS1.z以下是障碍）
    geometry_msgs::msg::Pose plane_pose;
    plane_pose.position.x = target_pose.pose.position.x;
    plane_pose.position.y = target_pose.pose.position.y;
    plane_pose.position.z = target_pose.pose.position.z;  // collision plane在target位置
    plane_pose.orientation.w = 1.0;
    
    collision_plane.primitives.push_back(primitive);
    collision_plane.primitive_poses.push_back(plane_pose);
    collision_plane.operation = collision_plane.ADD;
    
    // 添加到场景
    moveit::planning_interface::PlanningSceneInterface planning_scene_interface;
    
    std::vector<moveit_msgs::msg::CollisionObject> collision_objects;
    collision_objects.push_back(collision_plane);
    planning_scene_interface.addCollisionObjects(collision_objects);
    
    // 等待场景更新
    rclcpp::sleep_for(std::chrono::milliseconds(150));
    
    RCLCPP_INFO(node_->get_logger(), 
        "🚧 Collision plane added at target position z=%.3f", 
        plane_pose.position.z);
}

moveit::planning_interface::MoveGroupInterface::Plan G1ArmPlanning::getFinalApproachPlan() const {
    return final_approach_plan_;
}

G1ArmPlanning::PlanningReport G1ArmPlanning::planApproachAndGrasp(
    const geometry_msgs::msg::PoseStamped& target_pose) {
    
    auto start_time = std::chrono::high_resolution_clock::now();
    PlanningReport report;
    
    RCLCPP_INFO(node_->get_logger(), "🎯 Starting APPROACH-GRASP planning...");
    
    // 验证目标姿态
    if (!isValidOrientation(target_pose.pose.orientation)) {
        report.result = PlanningResult::INVALID_POSE;
        report.error_message = "Invalid orientation in target pose";
        RCLCPP_ERROR(node_->get_logger(), "❌ %s", report.error_message.c_str());
        return report;
    }
    
    // 1. 计算预抓取位姿（沿目标z轴偏移）
    auto approach_pose = calculateApproachPose(target_pose, config_.approach_offset);
    
    // 2. 获取规划顺序
    auto arm_order = getArmPlanningOrder();
    
    // 3. 添加碰撞平面（只添加一次，在循环前）
    // TEMPORARY: Disable collision plane to test if planning works
    // addCollisionPlane(target_pose, *left_arm_move_group_);
    
    // 4. 尝试规划到预抓取位姿
    RCLCPP_INFO(node_->get_logger(), "📍 Phase 1: Planning to APPROACH position (NO COLLISION PLANE - TEST)...");
    bool approach_success = false;
    std::string successful_arm;
    
    for (const auto& arm_name : arm_order) {
        auto& move_group = (arm_name == "left_arm") ? left_arm_move_group_ : right_arm_move_group_;
        
        RCLCPP_INFO(node_->get_logger(), "  🦾 Trying %s for approach...", arm_name.c_str());
        
        if (attemptSingleArmPlanning(arm_name, approach_pose)) {
            approach_success = true;
            successful_arm = arm_name;
            last_successful_arm_ = arm_name;
            approach_plan_ = last_successful_plan_;  // 保存Phase 1的plan
            RCLCPP_INFO(node_->get_logger(), "  ✅ Approach planning succeeded with %s", arm_name.c_str());
            break;
        }
    }
    
    if (!approach_success) {
        report.result = PlanningResult::FAILED_BOTH_ARMS;
        report.error_message = "Failed to plan approach trajectory with both arms";
        RCLCPP_ERROR(node_->get_logger(), "❌ %s", report.error_message.c_str());
        return report;
    }
    
    // 5. Phase 2: 规划从approach位置下降到最终抓取位姿（不执行）
    RCLCPP_INFO(node_->get_logger(), "📍 Phase 2: Planning descent from APPROACH to FINAL grasp position...");
    RCLCPP_INFO(node_->get_logger(), "   Approach [%.3f, %.3f, %.3f] -> Target [%.3f, %.3f, %.3f]",
        approach_pose.pose.position.x, approach_pose.pose.position.y, approach_pose.pose.position.z,
        target_pose.pose.position.x, target_pose.pose.position.y, target_pose.pose.position.z);
    
    // TODO: 移除碰撞平面（允许最终接近穿过）
    // moveit::planning_interface::PlanningSceneInterface planning_scene_interface;
    // planning_scene_interface.removeCollisionObjects({"grasp_collision_plane"});
    
    // 从approach状态规划到target（使用Phase 1的终点状态作为起点）
    auto& move_group = (successful_arm == "left_arm") ? left_arm_move_group_ : right_arm_move_group_;
    
    // 设置起始状态为Phase 1的终点（从trajectory的最后一个点）
    moveit::core::RobotStatePtr approach_end_state(new moveit::core::RobotState(move_group->getRobotModel()));
    const auto& joint_traj = approach_plan_.trajectory_.joint_trajectory;
    if (!joint_traj.points.empty()) {
        const auto& last_point = joint_traj.points.back();
        approach_end_state->setVariablePositions(joint_traj.joint_names, last_point.positions);
        approach_end_state->update();
        
        // 输出Phase 1终点状态（用于调试）
        RCLCPP_INFO(node_->get_logger(), "   Phase 1 end state (joint positions):");
        for (size_t i = 0; i < joint_traj.joint_names.size() && i < last_point.positions.size(); ++i) {
            RCLCPP_INFO(node_->get_logger(), "      %s: %.3f", 
                       joint_traj.joint_names[i].c_str(), last_point.positions[i]);
        }
        
        // 获取Phase 1终点的末端位置
        std::string eef_link = move_group->getEndEffectorLink();
        const Eigen::Isometry3d& eef_transform = approach_end_state->getGlobalLinkTransform(eef_link);
        auto eef_pos = eef_transform.translation();
        RCLCPP_INFO(node_->get_logger(), "   Phase 1 end effector position: [%.3f, %.3f, %.3f]",
                   eef_pos.x(), eef_pos.y(), eef_pos.z());
        
        move_group->setStartState(*approach_end_state);
        RCLCPP_INFO(node_->get_logger(), "   ✅ Phase 2 start state set to Phase 1 end state");
    } else {
        RCLCPP_WARN(node_->get_logger(), "   ⚠️ Phase 1 trajectory is empty, using current state for Phase 2");
    }
    
    // 规划Phase 2（直接在这里规划，不调用attemptSingleArmPlanning以避免重置起始状态）
    applyPlanningConfig(*move_group);
    move_group->setPoseReferenceFrame(target_pose.header.frame_id);
    move_group->setPoseTarget(target_pose.pose);
    move_group->setGoalOrientationTolerance(config_.orientation_tolerance);
    move_group->clearPathConstraints();
    
    RCLCPP_INFO(node_->get_logger(), "  🎯 Using pose target with orientation tolerance (seed from current state)");
    
    moveit::planning_interface::MoveGroupInterface::Plan phase2_plan;
    bool phase2_success = false;
    auto result = move_group->plan(phase2_plan);
    
    if (result == moveit::core::MoveItErrorCode::SUCCESS) {
        final_approach_plan_ = phase2_plan;  // 保存Phase 2的plan
        last_successful_plan_ = phase2_plan;
        phase2_success = true;
        RCLCPP_INFO(node_->get_logger(), "✅ Phase 2 planning succeeded");
    } else {
        RCLCPP_ERROR(node_->get_logger(), "❌ Phase 2 planning failed");
    }
    
    // 恢复起始状态为当前状态
    move_group->setStartStateToCurrentState();
    
    if (!phase2_success) {
        report.result = PlanningResult::FAILED_BOTH_ARMS;
        report.error_message = "Failed to plan final grasp trajectory";
        RCLCPP_ERROR(node_->get_logger(), "❌ %s", report.error_message.c_str());
        return report;
    }
    
    // 计算总时间
    auto end_time = std::chrono::high_resolution_clock::now();
    report.planning_duration = std::chrono::duration<double>(end_time - start_time).count();
    
    report.result = PlanningResult::SUCCESS;
    report.successful_arm = successful_arm;
    report.error_message = "Approach-Grasp planning successful";
    
    RCLCPP_INFO(node_->get_logger(), 
        "✅ APPROACH-GRASP planning complete (%.2fs) - Arm: %s",
        report.planning_duration, successful_arm.c_str());
    RCLCPP_INFO(node_->get_logger(), 
        "   Next steps: 1) Execute approach → 2) Wait %.1fs → 3) Execute final approach",
        config_.approach_wait_time);
    
    return report;
}

} // namespace g1_control