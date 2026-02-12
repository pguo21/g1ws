#ifndef G1_MOTION_EXECUTOR_HPP
#define G1_MOTION_EXECUTOR_HPP

/******************************************************************************
 * G1 Motion Executor - 底层轨迹规划层
 * 
 * 架构定位: 运动原语层 / 技能层
 * 
 * 核心职责：
 * 1. 面向决策层的上层接口(API)，提供运动原语
 * 2. 调度 MoveIt，发布轨迹，监控执行，反馈结果
 * 
 * 输入接口（从g1_control_task.py接收）：
 *   - plan_point: 抓取点/放置点位姿
 *   - plan_Traj: 关节空间规划请求
 *   - plan_Cart: 笛卡尔空间规划请求
 * 
 * 输出接口：
 *   - 通过MoveIt执行 execute_Traj / execute_Cart
 *   - 发送轨迹给 g1_controlros (Action Server)
 *   - 调用 Back2GP_State / Back2GP_HOLD / Gripper服务
 *****************************************************************************/

#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <control_msgs/action/follow_joint_trajectory.hpp>
#include <std_srvs/srv/trigger.hpp>
#include <trajectory_msgs/msg/joint_trajectory.hpp>
#include <moveit_msgs/msg/robot_trajectory.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include "g1_motion_planner.hpp"
#include <memory>
#include <string>
#include <mutex>
#include <atomic>
#include <vector>
#include <optional>
#include <map>

namespace g1_control {

/**
 * @brief 执行状态枚举
 */
enum class ExecutionStatus {
    IDLE,           // 空闲状态
    PLANNING,       // 规划中
    EXECUTING,      // 执行中
    SUCCESS,        // 执行成功
    FAILED,         // 执行失败
    TIMEOUT         // 执行超时
};

/**
 * @brief G1 Motion Executor - 运动原语层
 * 
 * 提供的运动原语服务：
 *   - /execute_grasp: 执行抓取任务（两阶段：接近→抓取）
 *   - /move_to_home: 返回Home位置
 *   - /execute_return_to_pre_grasp: 返回预抓取位置
 * 
 * 调用的底层服务：
 *   - Back2GP_State: 切换到GRASP_PLACE_STATE
 *   - Back2GP_HOLD: 停止轨迹执行
 */
class G1MotionExecutor : public rclcpp::Node {
public:
    /**
     * @brief 执行配置参数（从YAML加载）
     */
    struct ExecutorConfig {
        // 超时配置
        double default_timeout;
        double approach_timeout;
        double final_grasp_timeout;
        double home_timeout;
        
        // 重试策略
        int max_retry_attempts;
        double retry_delay;
        
        // Action Server配置
        std::string left_arm_action_server;
        std::string right_arm_action_server;
        double action_connection_timeout;
        
        // 监控配置
        double feedback_rate;
        double position_tolerance;
        double velocity_tolerance;
        
        // 等待时间
        double approach_wait_time;
        double trajectory_safety_margin;
    };
    
    // ========== 构造函数 ==========
    
    explicit G1MotionExecutor(const rclcpp::NodeOptions& options = rclcpp::NodeOptions());
    ~G1MotionExecutor() = default;

private:
    // ========== 类型定义 ==========
    using FollowJointTrajectory = control_msgs::action::FollowJointTrajectory;
    using GoalHandleFollowJointTrajectory = rclcpp_action::ClientGoalHandle<FollowJointTrajectory>;
    
    // ========== 初始化函数 ==========
    
    void initializeMoveIt();
    void initializeActionClients();
    void loadConfigFromParams();
    void setupServices();
    void setupSubscriptions();
    
    // ========== 服务回调 ==========
    
    void executeGraspService(
        const std::shared_ptr<std_srvs::srv::Trigger::Request> request,
        std::shared_ptr<std_srvs::srv::Trigger::Response> response);
    
    void moveToHomeService(
        const std::shared_ptr<std_srvs::srv::Trigger::Request> request,
        std::shared_ptr<std_srvs::srv::Trigger::Response> response);
    
    void executeReturnToPreGraspService(
        const std::shared_ptr<std_srvs::srv::Trigger::Request> request,
        std::shared_ptr<std_srvs::srv::Trigger::Response> response);
    
    // ========== 话题回调 ==========
    
    void graspPoseCallback(const geometry_msgs::msg::PoseStamped::SharedPtr msg);
    void lockedJointStatesCallback(const sensor_msgs::msg::JointState::SharedPtr msg);
    
    // ========== 核心执行流程 ==========
    
    bool executeGraspPlanning();
    bool executeHomePlanning();
    bool executeReturnToPreGraspPlanning();
    
    bool executeTrajectory(
        const moveit::planning_interface::MoveGroupInterface::Plan& plan,
        const std::string& arm_name,
        double timeout);
    
    bool validateTrajectory(const trajectory_msgs::msg::JointTrajectory& trajectory);
    
    // ========== Action Client 回调 ==========
    
    void onGoalResponse(
        const std::string& arm_name,
        std::shared_ptr<GoalHandleFollowJointTrajectory> goal_handle);
    
    void onFeedback(
        std::shared_ptr<GoalHandleFollowJointTrajectory> goal_handle,
        const std::shared_ptr<const FollowJointTrajectory::Feedback> feedback);
    
    void onResult(
        const std::string& arm_name,
        const GoalHandleFollowJointTrajectory::WrappedResult& result);
    
    // ========== 状态管理 ==========
    
    void updateExecutionStatus(ExecutionStatus status, const std::string& message);
    std::string statusToString(ExecutionStatus status) const;
    
    // ========== 成员变量 ==========
    
    // MoveIt接口
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> left_arm_move_group_;
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> right_arm_move_group_;
    
    // 规划器模块
    std::unique_ptr<G1MotionPlanner> motion_planner_;
    
    // Action Clients (发送轨迹到controlros)
    rclcpp_action::Client<FollowJointTrajectory>::SharedPtr left_arm_action_client_;
    rclcpp_action::Client<FollowJointTrajectory>::SharedPtr right_arm_action_client_;
    
    // 服务 (提供给g1_control_task.py调用)
    rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr execute_grasp_service_;
    rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr move_to_home_service_;
    rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr safe_return_service_;
    
    // 客户端 (调用controlros的服务)
    rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr back_to_gp_state_client_;
    rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr back_to_gp_hold_client_;
    
    // 订阅
    rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr grasp_pose_sub_;
    rclcpp::Subscription<sensor_msgs::msg::JointState>::SharedPtr locked_joint_states_sub_;
    
    // 定时器
    rclcpp::TimerBase::SharedPtr init_timer_;
    
    // 配置参数
    ExecutorConfig config_;
    
    // 状态管理
    std::atomic<ExecutionStatus> current_status_;
    std::mutex status_mutex_;
    std::string last_error_message_;
    
    // 抓取位姿缓存 (从/grasp_point接收)
    std::shared_ptr<geometry_msgs::msg::PoseStamped> last_grasp_pose_;
    bool has_valid_grasp_pose_;
    std::mutex grasp_pose_mutex_;
    
    // Locked joint states缓存 (从controlros接收)
    sensor_msgs::msg::JointState::SharedPtr cached_locked_joint_state_;
    std::mutex locked_joint_state_mutex_;
};

} // namespace g1_control

#endif // G1_MOTION_EXECUTOR_HPP
