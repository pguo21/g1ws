#ifndef G1_MOVEITCOMM_HPP
#define G1_MOVEITCOMM_HPP

#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <trajectory_msgs/msg/joint_trajectory.hpp>
#include <control_msgs/action/follow_joint_trajectory.hpp>
#include <std_srvs/srv/trigger.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <chrono>
#include <functional>

namespace g1_control {

using FollowJointTrajectory = control_msgs::action::FollowJointTrajectory;
using GoalHandleFollowJointTrajectory = rclcpp_action::ClientGoalHandle<FollowJointTrajectory>;

/**
 * @brief G1机器人MoveIt通讯模块
 * 
 * 功能：
 * - 轨迹执行与发布（通过action client到g1_controlros）
 * - MoveIt服务接口管理
 * - 与外部节点的通讯桥接
 * - 执行状态监控与反馈
 */
class G1MoveItComm {
public:
    enum class ExecutionMode {
        ACTION_CLIENT,        // 通过action client执行（推荐）
        MOVEIT_EXECUTE,       // 直接使用MoveIt执行
        HYBRID                // 混合模式
    };

    enum class ExecutionStatus {
        IDLE,
        PLANNING,
        EXECUTING, 
        SUCCESS,
        FAILED
    };

    struct CommConfig {
        ExecutionMode execution_mode = ExecutionMode::ACTION_CLIENT;
        std::chrono::milliseconds execution_delay{500};  // 双臂执行间隔
        std::chrono::seconds action_timeout{60};         // action执行超时（增加到60秒以适应归零过程）
        bool enable_execution_monitoring = true;
    };

    using ExecutionCallback = std::function<void(ExecutionStatus, const std::string&)>;

    /**
     * @brief 构造函数
     * @param node ROS2节点共享指针
     */
    explicit G1MoveItComm(rclcpp::Node::SharedPtr node);

    /**
     * @brief 配置通讯参数
     */
    void setCommConfig(const CommConfig& config);
    void setExecutionCallback(ExecutionCallback callback);

    /**
     * @brief 轨迹执行接口
     */
    bool publishTrajectory(const moveit_msgs::msg::RobotTrajectory& trajectory);
    bool publishSequentialTrajectories(const std::vector<moveit_msgs::msg::RobotTrajectory>& trajectories);
    bool executeWithMoveIt(moveit::planning_interface::MoveGroupInterface& move_group,
                          const moveit::planning_interface::MoveGroupInterface::Plan& plan);

    /**
     * @brief 服务接口管理
     */
    void setupServices();
    void setupSubscriptions();

    /**
     * @brief 状态查询
     */
    ExecutionStatus getExecutionStatus() const;
    std::string getLastError() const;
    
    /**
     * @brief 获取抓取位姿
     */
    std::shared_ptr<geometry_msgs::msg::PoseStamped> getLastGraspPose() const;
    void setGraspPose(const geometry_msgs::msg::PoseStamped& pose);

private:
    rclcpp::Node::SharedPtr node_;
    CommConfig config_;
    ExecutionCallback execution_callback_;
    
    // 执行状态
    ExecutionStatus current_status_;
    std::string last_error_;
    
    // ROS2通讯接口
    rclcpp_action::Client<FollowJointTrajectory>::SharedPtr left_arm_action_client_;
    rclcpp_action::Client<FollowJointTrajectory>::SharedPtr right_arm_action_client_;
    rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr grasp_pose_sub_;
    rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr execute_grasp_service_;
    rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr move_to_home_service_;
    
    // 内部缓存
    geometry_msgs::msg::PoseStamped current_grasp_pose_;
    bool has_valid_grasp_pose_;
    
    // 抓取位姿存储
    std::shared_ptr<geometry_msgs::msg::PoseStamped> last_grasp_pose_;

    /**
     * @brief ROS2回调函数
     */
    void graspPoseCallback(const geometry_msgs::msg::PoseStamped::SharedPtr msg);
    void executeGraspService(
        const std::shared_ptr<std_srvs::srv::Trigger::Request> request,
        std::shared_ptr<std_srvs::srv::Trigger::Response> response);
    void moveToHomeService(
        const std::shared_ptr<std_srvs::srv::Trigger::Request> request,
        std::shared_ptr<std_srvs::srv::Trigger::Response> response);

    /**
     * @brief 内部辅助函数
     */
    void updateExecutionStatus(ExecutionStatus status, const std::string& message = "");
    bool validateTrajectory(const trajectory_msgs::msg::JointTrajectory& trajectory);
};

} // namespace g1_control

#endif // G1_MOVEITCOMM_HPP