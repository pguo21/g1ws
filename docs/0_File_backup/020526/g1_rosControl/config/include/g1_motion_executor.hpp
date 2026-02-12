#ifndef G1_MOTION_EXECUTOR_HPP
#define G1_MOTION_EXECUTOR_HPP

/******************************************************************************
 * G1 Motion Executor - 底层轨迹规划层
 * 
 * 架构定位: 运动原语层 / 技能层
 * 
 * 核心职责：
 * 1. 面向决策层的上层接口(API)，提供运动原语
 * 2. 调度 MoveIt，发布轨迹，监控执行
 * 3. 评分系统：IK可行性、Manipulability、距离评估
 * 
 * 输入接口（从g1_control_task.py接收）：
 *   - /grasp_point: 抓取点位姿
 *   - /debug/test_device: 调试用器械类型 (std_msgs/String)
 * 
 * 输出接口：
 *   - 发送轨迹给 g1_controlros (Action Server)
 *   - 调用 Back2GP_State / Back2Home_State 服务
 * 
 * 提供服务（供g1_control_task.py调用）：
 *   - /execute_grasp: 执行抓取
 *   - /move_to_home: 返回Home
 *   - /evaluate_grasp_candidates: 评估候选抓取点（返回分数）
 *****************************************************************************/

#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <geometry_msgs/msg/pose_array.hpp>
#include <control_msgs/action/follow_joint_trajectory.hpp>
#include <std_srvs/srv/trigger.hpp>
#include <std_srvs/srv/set_bool.hpp>
#include <std_msgs/msg/string.hpp>
#include <trajectory_msgs/msg/joint_trajectory.hpp>
#include <moveit_msgs/msg/robot_trajectory.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <moveit_msgs/srv/get_position_ik.hpp>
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
 * @brief 抓取候选点评估结果
 */
struct GraspCandidate {
    geometry_msgs::msg::PoseStamped pose;
    double score;                    // 综合评分 [0.0 - 1.0]
    bool ik_feasible;                // IK是否可解
    double manipulability;           // 可操作度指数
    double distance_to_current;      // 距当前位置的距离
    std::string preferred_arm;       // 推荐使用的手臂
    std::string error_message;       // 如果失败，记录原因
};

/**
 * @brief G1 Motion Executor - 运动原语层
 * 
 * 提供的运动原语服务：
 *   - /execute_grasp: 执行抓取任务
 *   - /move_to_home: 返回Home位置
 *   - /execute_return_to_pre_grasp: 回退并重置状态
 * 
 * 调用的底层服务：
 *   - Back2GP_State: 切换到GRASP_PLACE_STATE
 *   - Back2Home_State: 切换到HOME_STATE
 *   - /set_gripper: 控制夹爪开合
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
        
        // 评分权重
        double score_weight_manipulability;
        double score_weight_distance;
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
    void testDeviceCallback(const std_msgs::msg::String::SharedPtr msg);
    
    // ========== 核心执行流程 ==========
    
    bool executeGraspPlanning();
    bool executeHomePlanning();
    bool executeReturnToPreGraspPlanning();
    
    bool executeTrajectory(
        const moveit::planning_interface::MoveGroupInterface::Plan& plan,
        const std::string& arm_name,
        double timeout);
    
    bool validateTrajectory(const trajectory_msgs::msg::JointTrajectory& trajectory);
    
    // ========== 评分系统 (Scoring System) ==========
    
    /**
     * @brief 评估单个抓取候选点
     * @param pose 候选点位姿
     * @return 评估结果
     */
    GraspCandidate evaluateSingleCandidate(const geometry_msgs::msg::PoseStamped& pose);
    
    /**
     * @brief 批量评估抓取候选点
     * @param poses 候选点位姿数组
     * @return 评估结果数组（按分数降序排列）
     */
    std::vector<GraspCandidate> evaluateGraspCandidates(
        const std::vector<geometry_msgs::msg::PoseStamped>& poses);
    
    /**
     * @brief 计算可操作度指数 (Manipulability Index) - 使用MoveIt IK服务
     * @param arm_name 手臂名称
     * @param pose 目标位姿 (Stamped)
     * @return 可操作度指数 (>0 表示可达，越大越好)
     */
    double computeManipulability(const std::string& arm_name, 
                                  const geometry_msgs::msg::PoseStamped& pose);
    
    /**
     * @brief 打印评估报告到终端
     */
    void printEvaluationReport(const std::vector<GraspCandidate>& candidates,
                               const std::string& device_name);
    
    // ========== 调试功能 ==========
    
    /**
     * @brief 测试器械抓取（调试模式）
     * @param device_name 器械名称（如 "beaker", "bottle"）
     */
    void testDeviceGrasp(const std::string& device_name);
    
    /**
     * @brief 生成模拟抓取点（根据器械类型）
     */
    std::vector<geometry_msgs::msg::PoseStamped> generateMockGraspPoses(
        const std::string& device_name);
    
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
    rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr back_to_home_state_client_;
    rclcpp::Client<std_srvs::srv::SetBool>::SharedPtr gripper_client_;
    rclcpp::Client<moveit_msgs::srv::GetPositionIK>::SharedPtr compute_ik_client_;
    
    // 订阅
    rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr grasp_pose_sub_;
    rclcpp::Subscription<sensor_msgs::msg::JointState>::SharedPtr locked_joint_states_sub_;
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr test_device_sub_;
    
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
