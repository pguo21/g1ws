#include "g1_moveitcomm.hpp"
#include <moveit_msgs/msg/robot_trajectory.hpp>

namespace g1_control {

G1MoveItComm::G1MoveItComm(rclcpp::Node::SharedPtr node)
    : node_(node), 
      current_status_(ExecutionStatus::IDLE),
      has_valid_grasp_pose_(false)
{
    RCLCPP_INFO(node_->get_logger(), "📡 G1MoveItComm module initialized");
    
    // 创建action clients
    left_arm_action_client_ = rclcpp_action::create_client<FollowJointTrajectory>(
        node_, "/left_arm_controller/follow_joint_trajectory");
    right_arm_action_client_ = rclcpp_action::create_client<FollowJointTrajectory>(
        node_, "/right_arm_controller/follow_joint_trajectory");
        
    updateExecutionStatus(ExecutionStatus::IDLE, "Communication module ready");
}

void G1MoveItComm::setCommConfig(const CommConfig& config) {
    config_ = config;
    
    RCLCPP_INFO(node_->get_logger(), "⚙️ MoveIt communication config updated");
    RCLCPP_INFO(node_->get_logger(), "  🎯 Execution mode: %s", 
               (config_.execution_mode == ExecutionMode::ACTION_CLIENT) ? "ACTION_CLIENT" : 
               (config_.execution_mode == ExecutionMode::MOVEIT_EXECUTE) ? "MOVEIT_EXECUTE" : "HYBRID");
    RCLCPP_INFO(node_->get_logger(), "  ⏱️  Execution delay: %ldms", config_.execution_delay.count());
    RCLCPP_INFO(node_->get_logger(), "  ⏰ Action timeout: %lds", config_.action_timeout.count());
}

void G1MoveItComm::setExecutionCallback(ExecutionCallback callback) {
    execution_callback_ = callback;
}

bool G1MoveItComm::publishTrajectory(const moveit_msgs::msg::RobotTrajectory& trajectory) {
    if (!validateTrajectory(trajectory.joint_trajectory)) {
        updateExecutionStatus(ExecutionStatus::FAILED, "Invalid trajectory");
        return false;
    }
    
    updateExecutionStatus(ExecutionStatus::EXECUTING, "Executing trajectory via action");
    
    try {
        // 判断是左臂还是右臂轨迹
        const auto& joint_names = trajectory.joint_trajectory.joint_names;
        bool is_left_arm = false;
        bool is_right_arm = false;
        
        for (const auto& name : joint_names) {
            if (name.find("left_") != std::string::npos) {
                is_left_arm = true;
            } else if (name.find("right_") != std::string::npos) {
                is_right_arm = true;
            }
        }
        
        if (is_left_arm && is_right_arm) {
            RCLCPP_ERROR(node_->get_logger(), "❌ Mixed arm trajectory not supported in single action");
            updateExecutionStatus(ExecutionStatus::FAILED, "Mixed arm trajectory");
            return false;
        }
        
        // 选择对应的action client
        auto action_client = is_left_arm ? left_arm_action_client_ : right_arm_action_client_;
        std::string arm_name = is_left_arm ? "left_arm" : "right_arm";
        
        if (!action_client->wait_for_action_server(std::chrono::seconds(5))) {
            std::string error_msg = arm_name + " action server not available";
            updateExecutionStatus(ExecutionStatus::FAILED, error_msg);
            return false;
        }
        
        // 创建action goal
        auto goal_msg = FollowJointTrajectory::Goal();
        goal_msg.trajectory = trajectory.joint_trajectory;
        
        RCLCPP_INFO(node_->get_logger(), "🎯 Sending %s trajectory: %zu points, %zu joints",
                   arm_name.c_str(),
                   trajectory.joint_trajectory.points.size(),
                   trajectory.joint_trajectory.joint_names.size());
        
        // 设置goal options with callbacks
        auto send_goal_options = rclcpp_action::Client<FollowJointTrajectory>::SendGoalOptions();
        
        send_goal_options.goal_response_callback = 
            [this, arm_name](std::shared_ptr<rclcpp_action::ClientGoalHandle<FollowJointTrajectory>> goal_handle) {
                if (!goal_handle) {
                    RCLCPP_ERROR(node_->get_logger(), "❌ %s goal rejected", arm_name.c_str());
                } else {
                    RCLCPP_INFO(node_->get_logger(), "✅ %s goal accepted", arm_name.c_str());
                }
            };
        
        send_goal_options.result_callback = 
            [this, arm_name](const rclcpp_action::ClientGoalHandle<FollowJointTrajectory>::WrappedResult & result) {
                if (result.code == rclcpp_action::ResultCode::SUCCEEDED) {
                    RCLCPP_INFO(node_->get_logger(), "✅ %s trajectory executed successfully", arm_name.c_str());
                } else {
                    RCLCPP_ERROR(node_->get_logger(), "❌ %s trajectory failed", arm_name.c_str());
                }
            };
        
        // 异步发送，不等待结果
        auto goal_handle_future = action_client->async_send_goal(goal_msg, send_goal_options);
        
        RCLCPP_INFO(node_->get_logger(), "🚀 %s trajectory sent (async mode)", arm_name.c_str());
        updateExecutionStatus(ExecutionStatus::EXECUTING, arm_name + " trajectory sent");
        return true;
        
    } catch (const std::exception& e) {
        std::string error_msg = "Failed to execute trajectory: " + std::string(e.what());
        updateExecutionStatus(ExecutionStatus::FAILED, error_msg);
        return false;
    }
}

bool G1MoveItComm::publishSequentialTrajectories(const std::vector<moveit_msgs::msg::RobotTrajectory>& trajectories) {
    if (trajectories.empty()) {
        updateExecutionStatus(ExecutionStatus::FAILED, "Empty trajectory list");
        return false;
    }
    
    updateExecutionStatus(ExecutionStatus::EXECUTING, "Executing sequential trajectories");
    
    for (size_t i = 0; i < trajectories.size(); ++i) {
        const auto& traj = trajectories[i];
        
        if (!validateTrajectory(traj.joint_trajectory)) {
            std::string error_msg = "Invalid trajectory at index " + std::to_string(i);
            updateExecutionStatus(ExecutionStatus::FAILED, error_msg);
            return false;
        }
        
        // 执行轨迹（使用action client）
        if (!publishTrajectory(traj)) {
            std::string error_msg = "Failed to execute trajectory " + std::to_string(i);
            updateExecutionStatus(ExecutionStatus::FAILED, error_msg);
            return false;
        }
        
        RCLCPP_INFO(node_->get_logger(), "✅ Executed trajectory %zu/%zu (%zu points)",
                   i + 1, trajectories.size(), traj.joint_trajectory.points.size());
        
        // 等待执行间隔（除了最后一个轨迹）
        if (i < trajectories.size() - 1) {
            rclcpp::sleep_for(config_.execution_delay);
        }
    }
    
    updateExecutionStatus(ExecutionStatus::SUCCESS, "All trajectories executed successfully");
    return true;
}

bool G1MoveItComm::executeWithMoveIt(
    moveit::planning_interface::MoveGroupInterface& move_group,
    const moveit::planning_interface::MoveGroupInterface::Plan& plan
) {
    if (config_.execution_mode == ExecutionMode::ACTION_CLIENT) {
        // 转换为action client模式
        return publishTrajectory(plan.trajectory_);
    }
    
    updateExecutionStatus(ExecutionStatus::EXECUTING, "Executing with MoveIt");
    
    try {
        auto result = move_group.execute(plan);
        
        if (result == moveit::core::MoveItErrorCode::SUCCESS) {
            updateExecutionStatus(ExecutionStatus::SUCCESS, "MoveIt execution completed");
            return true;
        } else {
            std::string error_msg = "MoveIt execution failed with error code: " + std::to_string(result.val);
            updateExecutionStatus(ExecutionStatus::FAILED, error_msg);
            return false;
        }
        
    } catch (const std::exception& e) {
        std::string error_msg = "MoveIt execution exception: " + std::string(e.what());
        updateExecutionStatus(ExecutionStatus::FAILED, error_msg);
        return false;
    }
}

void G1MoveItComm::setupServices() {
    // 创建服务：执行抓取
    execute_grasp_service_ = node_->create_service<std_srvs::srv::Trigger>(
        "/execute_grasp",
        std::bind(&G1MoveItComm::executeGraspService, this,
                  std::placeholders::_1, std::placeholders::_2));

    // 创建服务：移动到home位置
    move_to_home_service_ = node_->create_service<std_srvs::srv::Trigger>(
        "/move_to_home",
        std::bind(&G1MoveItComm::moveToHomeService, this,
                  std::placeholders::_1, std::placeholders::_2));

    RCLCPP_INFO(node_->get_logger(), "🎯 Services registered:");
    RCLCPP_INFO(node_->get_logger(), "  🎮 /execute_grasp");
    RCLCPP_INFO(node_->get_logger(), "  🏠 /move_to_home");
}

void G1MoveItComm::setupSubscriptions() {
    // 订阅抓取位姿
    grasp_pose_sub_ = node_->create_subscription<geometry_msgs::msg::PoseStamped>(
        "/grasp_point", 10,
        std::bind(&G1MoveItComm::graspPoseCallback, this, std::placeholders::_1));

    RCLCPP_INFO(node_->get_logger(), "📡 Subscriptions registered:");
    RCLCPP_INFO(node_->get_logger(), "  📍 /grasp_point");
}

G1MoveItComm::ExecutionStatus G1MoveItComm::getExecutionStatus() const {
    return current_status_;
}

std::string G1MoveItComm::getLastError() const {
    return last_error_;
}

void G1MoveItComm::graspPoseCallback(const geometry_msgs::msg::PoseStamped::SharedPtr msg) {
    // 使用setGraspPose来统一处理
    setGraspPose(*msg);
}

void G1MoveItComm::executeGraspService(
    const std::shared_ptr<std_srvs::srv::Trigger::Request> /*request*/,
    std::shared_ptr<std_srvs::srv::Trigger::Response> response)
{
    RCLCPP_INFO(node_->get_logger(), "🎯 Execute grasp service called");

    if (!has_valid_grasp_pose_) {
        response->success = false;
        response->message = "❌ No valid grasp pose available!";
        updateExecutionStatus(ExecutionStatus::FAILED, "No grasp pose");
        return;
    }

    // 这里应该触发主控制器的规划和执行逻辑
    // 通过回调函数通知主控制器
    if (execution_callback_) {
        execution_callback_(ExecutionStatus::PLANNING, "Starting grasp execution");
    }

    response->success = true;
    response->message = "✅ Grasp execution started";
    RCLCPP_INFO(node_->get_logger(), "✅ Grasp execution initiated");
}

void G1MoveItComm::moveToHomeService(
    const std::shared_ptr<std_srvs::srv::Trigger::Request> /*request*/,
    std::shared_ptr<std_srvs::srv::Trigger::Response> response)
{
    RCLCPP_INFO(node_->get_logger(), "🏠 Move to home service called");

    // 通过回调函数通知主控制器
    if (execution_callback_) {
        execution_callback_(ExecutionStatus::PLANNING, "Starting move to home");
    }

    response->success = true;
    response->message = "✅ Move to home started";
    RCLCPP_INFO(node_->get_logger(), "✅ Move to home initiated");
}

void G1MoveItComm::updateExecutionStatus(ExecutionStatus status, const std::string& message) {
    current_status_ = status;
    
    if (status == ExecutionStatus::FAILED) {
        last_error_ = message;
        RCLCPP_ERROR(node_->get_logger(), "❌ %s", message.c_str());
    } else if (!message.empty()) {
        RCLCPP_INFO(node_->get_logger(), "ℹ️  %s", message.c_str());
    }
    
    // 通知回调函数
    if (execution_callback_) {
        execution_callback_(status, message);
    }
}

bool G1MoveItComm::validateTrajectory(const trajectory_msgs::msg::JointTrajectory& trajectory) {
    if (trajectory.joint_names.empty()) {
        RCLCPP_ERROR(node_->get_logger(), "❌ Trajectory has no joint names");
        return false;
    }
    
    if (trajectory.points.empty()) {
        RCLCPP_ERROR(node_->get_logger(), "❌ Trajectory has no points");
        return false;
    }
    
    // 检查每个点的维度一致性
    size_t expected_size = trajectory.joint_names.size();
    for (const auto& point : trajectory.points) {
        if (point.positions.size() != expected_size) {
            RCLCPP_ERROR(node_->get_logger(), "❌ Trajectory point position size mismatch: expected %zu, got %zu",
                        expected_size, point.positions.size());
            return false;
        }
    }
    
    return true;
}

std::shared_ptr<geometry_msgs::msg::PoseStamped> G1MoveItComm::getLastGraspPose() const {
    return last_grasp_pose_;
}

void G1MoveItComm::setGraspPose(const geometry_msgs::msg::PoseStamped& pose) {
    last_grasp_pose_ = std::make_shared<geometry_msgs::msg::PoseStamped>(pose);
    current_grasp_pose_ = pose;
    has_valid_grasp_pose_ = true;
    
    RCLCPP_INFO(node_->get_logger(), "📍 Grasp pose updated: [%.3f, %.3f, %.3f] in %s",
                pose.pose.position.x, pose.pose.position.y, pose.pose.position.z,
                pose.header.frame_id.c_str());
}

} // namespace g1_control