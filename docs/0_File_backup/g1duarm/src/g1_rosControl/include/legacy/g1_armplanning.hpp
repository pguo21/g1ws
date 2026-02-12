#ifndef G1_ARMPLANNING_HPP
#define G1_ARMPLANNING_HPP

#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <string>
#include <vector>
#include <memory>

namespace g1_control {

/**
 * @brief G1机器人双臂规划策略模块
 * 
 * 功能：
 * - 单臂/双臂执行策略选择
 * - 规划器参数配置（速度、加速度、时间、尝试次数）
 * - 多臂容错规划（左臂失败自动尝试右臂）
 * - 姿态约束智能处理
 */
class G1ArmPlanning {
public:
    enum class ArmSelectionMode { 
        LEFT_FIRST,     // 优先左臂，失败则右臂
        RIGHT_FIRST,    // 优先右臂，失败则左臂
        DUAL_ARM,       // 双臂协调（未来扩展）
        SPECIFIC_ARM    // 指定单臂
    };
    
    enum class PlanningResult {
        SUCCESS,
        FAILED_LEFT_ARM,
        FAILED_RIGHT_ARM,
        FAILED_BOTH_ARMS,
        INVALID_POSE
    };
    
    struct PlanningConfig {
        double velocity_scaling = 0.5;
        double acceleration_scaling = 0.5;
        double planning_time = 10.0;
        int planning_attempts = 5;
        double orientation_tolerance = 0.17;  // ~10度
        std::string planner_id = "RRTConnect";
        
        // 抓取策略参数
        double approach_offset = 0.05;         // 预抓取偏移（米）
        double approach_wait_time = 3.0;       // 等待时间（秒）
        double final_approach_velocity = 0.1;  // 最终接近速度（米/秒）
    };

    struct PlanningReport {
        PlanningResult result;
        std::string successful_arm;
        std::string error_message;
        double planning_duration;
    };

    /**
     * @brief 构造函数
     * @param node ROS2节点共享指针
     * @param left_move_group 左臂MoveGroup
     * @param right_move_group 右臂MoveGroup
     */
    G1ArmPlanning(
        rclcpp::Node::SharedPtr node,
        std::shared_ptr<moveit::planning_interface::MoveGroupInterface> left_move_group,
        std::shared_ptr<moveit::planning_interface::MoveGroupInterface> right_move_group
    );

    /**
     * @brief 设置规划策略模式
     */
    void setArmSelectionMode(ArmSelectionMode mode);
    void setPreferredArm(const std::string& arm_name);
    void setPlanningConfig(const PlanningConfig& config);

    /**
     * @brief 核心规划功能：容错规划到目标位姿
     * @param target_pose 目标位姿
     * @return 规划报告
     */
    PlanningReport planToTarget(const geometry_msgs::msg::PoseStamped& target_pose);

    /**
     * @brief 带接近策略的抓取规划（approach + grasp）
     * @param target_pose 最终目标位姿（desired position）
     * @return 规划报告（包含approach和final两段轨迹）
     */
    PlanningReport planApproachAndGrasp(const geometry_msgs::msg::PoseStamped& target_pose);

    /**
     * @brief 规划到预设命名位置（如home）
     * @param target_name 目标命名状态
     * @return 规划报告
     */
    PlanningReport planToNamedTarget(const std::string& target_name);

    /**
     * @brief 获取成功规划的轨迹
     */
    moveit::planning_interface::MoveGroupInterface::Plan getLastSuccessfulPlan() const;
    std::string getLastSuccessfulArm() const;
    
    /**
     * @brief 获取approach-grasp两阶段的轨迹
     */
    moveit::planning_interface::MoveGroupInterface::Plan getApproachPlan() const;  // Phase 1
    moveit::planning_interface::MoveGroupInterface::Plan getFinalApproachPlan() const;  // Phase 2

private:
    rclcpp::Node::SharedPtr node_;
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> left_arm_move_group_;
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> right_arm_move_group_;
    
    ArmSelectionMode arm_selection_mode_;
    std::string preferred_arm_;
    PlanningConfig config_;
    
    // 缓存最后成功的规划结果
    moveit::planning_interface::MoveGroupInterface::Plan last_successful_plan_;
    moveit::planning_interface::MoveGroupInterface::Plan approach_plan_;  // Phase 1: 到approach位置
    moveit::planning_interface::MoveGroupInterface::Plan final_approach_plan_;  // Phase 2: approach到final
    std::string last_successful_arm_;

    /**
     * @brief 内部规划功能
     */
    std::vector<std::string> getArmPlanningOrder();
    bool attemptSingleArmPlanning(
        const std::string& arm_name,
        const geometry_msgs::msg::PoseStamped& target_pose
    );
    bool attemptNamedTargetPlanning(
        const std::string& arm_name,
        const std::string& target_name
    );
    void applyPlanningConfig(moveit::planning_interface::MoveGroupInterface& move_group);
    bool isValidOrientation(const geometry_msgs::msg::Quaternion& quat);
    
    /**
     * @brief 计算预抓取位姿（沿目标z轴偏移）
     */
    geometry_msgs::msg::PoseStamped calculateApproachPose(
        const geometry_msgs::msg::PoseStamped& target_pose,
        double offset_distance
    );
    
    /**
     * @brief 添加碰撞平面（目标位置下方）
     */
    void addCollisionPlane(
        const geometry_msgs::msg::PoseStamped& target_pose,
        moveit::planning_interface::MoveGroupInterface& move_group
    );
};

} // namespace g1_control

#endif // G1_ARMPLANNING_HPP