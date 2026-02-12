#ifndef G1_MOTION_EXECUTOR_HPP
#define G1_MOTION_EXECUTOR_HPP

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

namespace g1_control {

/**
 * @brief G1 Motion Executor - 任务编排与执行模块 (大脑)
 * 
 * 职责：
 * 1. 调用 G1MotionPlanner 获取轨迹规划
 * 2. 发布轨迹到 Action Server 执行
 * 3. 监控执行状态（成功/失败/超时）
 * 4. 提供高层服务接口 (/execute_grasp, /move_to_home)
 * 5. 管理执行状态机
 * 
 * 架构：
 * - 内部封装 Action Client 通讯细节
 * - 使用 G1MotionPlanner 进行规划
 * - 对外提供简洁的服务接口
 */
class G1MotionExecutor : public rclcpp::Node {
public:
    // ========== 枚举定义 ==========
    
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
    
    /**
     * @brief 构造函数
     * @param options ROS2节点选项
     */
    explicit G1MotionExecutor(const rclcpp::NodeOptions& options = rclcpp::NodeOptions());
    
    ~G1MotionExecutor() = default;

private:
    // ========== 类型定义 ==========
    using FollowJointTrajectory = control_msgs::action::FollowJointTrajectory;
    using GoalHandleFollowJointTrajectory = rclcpp_action::ClientGoalHandle<FollowJointTrajectory>;
    
    // ========== 初始化函数 ==========
    
    /**
     * @brief 延迟初始化MoveIt和规划器
     */
    void initializeMoveIt();
    
    /**
     * @brief 初始化Action Clients
     */
    void initializeActionClients();
    
    /**
     * @brief 从YAML加载配置参数
     */
    void loadConfigFromParams();
    
    /**
     * @brief 设置服务接口
     */
    void setupServices();
    
    /**
     * @brief 设置订阅
     */
    void setupSubscriptions();
    
    // ========== 服务回调 ==========
    
    /**
     * @brief 执行抓取服务回调
     */
    void executeGraspService(
        const std::shared_ptr<std_srvs::srv::Trigger::Request> request,
        std::shared_ptr<std_srvs::srv::Trigger::Response> response);
    
    /**
     * @brief 回Home服务回调
     */
    void moveToHomeService(
        const std::shared_ptr<std_srvs::srv::Trigger::Request> request,
        std::shared_ptr<std_srvs::srv::Trigger::Response> response);
    
    /**
     * @brief 返回到PRE_GRASP服务回调（先抬升30mm再回收）
     */
    void executeReturnToPreGraspService(
        const std::shared_ptr<std_srvs::srv::Trigger::Request> request,
        std::shared_ptr<std_srvs::srv::Trigger::Response> response);
    
    // ========== 话题回调 ==========
    
    /**
     * @brief 抓取位姿订阅回调
     */
    void graspPoseCallback(const geometry_msgs::msg::PoseStamped::SharedPtr msg);
    
    // ========== 核心执行流程 ==========
    
    /**
     * @brief 执行抓取规划与执行
     */
    bool executeGraspPlanning();
    
    /**
     * @brief 执行回Home规划与执行
     */
    bool executeHomePlanning();
    
    /**
     * @brief 执行返回到PRE_GRASP规划与执行（先抬升30mm再回收）
     */
    bool executeReturnToPreGraspPlanning();
    
    /**
     * @brief 执行单个轨迹
     * @param plan 规划的轨迹
     * @param arm_name 手臂名称 ("left_arm" 或 "right_arm")
     * @param timeout 超时时间（秒）
     * @return 执行是否成功
     */
    bool executeTrajectory(
        const moveit::planning_interface::MoveGroupInterface::Plan& plan,
        const std::string& arm_name,
        double timeout);
    
    /**
     * @brief 等待轨迹执行完成
     * @param timeout_sec 超时时间（秒）
     * @return 是否在超时前完成
     */
    bool waitForExecution(double timeout_sec);
    
    /**
     * @brief 验证轨迹有效性
     */
    bool validateTrajectory(const trajectory_msgs::msg::JointTrajectory& trajectory);
    
    // ========== Action Client 回调 ==========
    
    /**
     * @brief Goal响应回调
     */
    void onGoalResponse(
        const std::string& arm_name,
        std::shared_ptr<GoalHandleFollowJointTrajectory> goal_handle);
    
    /**
     * @brief 反馈回调
     */
    void onFeedback(
        std::shared_ptr<GoalHandleFollowJointTrajectory> goal_handle,
        const std::shared_ptr<const FollowJointTrajectory::Feedback> feedback);
    
    /**
     * @brief 结果回调
     */
    void onResult(
        const std::string& arm_name,
        const GoalHandleFollowJointTrajectory::WrappedResult& result);
    
    // ========== 状态管理 ==========
    
    /**
     * @brief 更新执行状态
     */
    void updateExecutionStatus(ExecutionStatus status, const std::string& message);
    
    /**
     * @brief 状态转字符串
     */
    std::string statusToString(ExecutionStatus status) const;
    
    // ========== 成员变量 ==========
    
    // MoveIt接口
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> left_arm_move_group_;
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> right_arm_move_group_;
    
    // 规划器模块
    std::unique_ptr<G1MotionPlanner> motion_planner_;
    
    // Action Clients
    rclcpp_action::Client<FollowJointTrajectory>::SharedPtr left_arm_action_client_;
    rclcpp_action::Client<FollowJointTrajectory>::SharedPtr right_arm_action_client_;
    
    // 服务
    rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr execute_grasp_service_;
    rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr move_to_home_service_;
    rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr safe_return_service_;
    
    // 客户端 - 调用 controlros 触发 Phase2（joint interpolation）
    rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr back_to_gp_state_client_;
    rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr back_to_gp_hold_client_;
    
    // 订阅
    rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr grasp_pose_sub_;
    rclcpp::Subscription<sensor_msgs::msg::JointState>::SharedPtr locked_joint_states_sub_;  // NEW: Subscribe to locked positions
    
    // 定时器
    rclcpp::TimerBase::SharedPtr init_timer_;
    
    // 配置参数
    ExecutorConfig config_;
    
    // 状态管理
    std::atomic<ExecutionStatus> current_status_;
    std::mutex status_mutex_;
    std::string last_error_message_;
    
    // 抓取位姿缓存
    std::shared_ptr<geometry_msgs::msg::PoseStamped> last_grasp_pose_;
    bool has_valid_grasp_pose_;
    std::mutex grasp_pose_mutex_;
    
    // Locked joint states缓存 (command targets from g1_controlros)
    sensor_msgs::msg::JointState::SharedPtr cached_locked_joint_state_;
    std::mutex locked_joint_state_mutex_;
    
    /**
     * @brief locked_joint_states回调函数
     */
    void lockedJointStatesCallback(const sensor_msgs::msg::JointState::SharedPtr msg);
};

} // namespace g1_control

#endif // G1_MOTION_EXECUTOR_HPP
