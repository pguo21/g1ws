#ifndef G1_GRASP_CONTROLLER_HPP
#define G1_GRASP_CONTROLLER_HPP

#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <moveit/robot_trajectory/robot_trajectory.h>
#include <moveit/trajectory_processing/time_optimal_trajectory_generation.h>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <geometry_msgs/msg/point_stamped.hpp>
#include <std_srvs/srv/trigger.hpp>
#include <tf2_ros/buffer.h>
#include <tf2_ros/transform_listener.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <deque>
#include <mutex>

namespace g1_grasp {

/**
 * @brief G1抓取控制器 - 简洁版
 * 
 * 功能：
 * 1. 订阅YOLO发布的抓取点 (/grasp_point)
 * 2. 坐标转换 (camera → torso_link)
 * 3. 平滑滤波（避免抓取点抖动）
 * 4. 提供服务触发抓取动作
 * 5. 预留gripper控制接口
 */
class G1GraspController : public rclcpp::Node {
public:
  explicit G1GraspController(const rclcpp::NodeOptions& options = rclcpp::NodeOptions());
  ~G1GraspController() = default;

private:
  // ========== 初始化 ==========
  
  /**
   * @brief 延迟初始化MoveIt接口
   * 在节点完全激活后调用，避免 bad_weak_ptr 错误
   */
  void initializeMoveIt();

  // ========== 回调函数 ==========
  
  /**
   * @brief 抓取点订阅回调
   * 持续接收YOLO发布的抓取点（PointStamped），进行滤波和存储
   * 自动补充垂直向下的姿态
   */
  void graspPointCallback(const geometry_msgs::msg::PointStamped::SharedPtr msg);

  /**
   * @brief 执行抓取服务回调
   * 服务名: /execute_grasp
   * 触发后执行完整抓取流程
   * 策略：优先右臂 → 失败则左臂
   */
  void executeGraspService(
    const std::shared_ptr<std_srvs::srv::Trigger::Request> request,
    std::shared_ptr<std_srvs::srv::Trigger::Response> response);

  // ========== 核心功能 ==========
  
  /**
   * @brief 智能手臂选择执行抓取
   * 策略：优先右臂 → 失败则左臂
   * @return 是否成功
   */
  bool executeSmartGrasp();

  /**
   * @brief 检查目标位置是否在手臂工作空间内
   * @param move_group MoveIt move group
   * @param target_pose 目标位置
   * @return 是否可达（有IK解）
   */
  bool checkReachability(
    moveit::planning_interface::MoveGroupInterface& move_group,
    const geometry_msgs::msg::PoseStamped& target_pose_stamped);  // ✅ 改为PoseStamped

  /**
   * @brief 执行抓取流程（左臂）
   * 1. 侧向移动（Y+20cm，肩膀先动）
   * 2. 向前伸展到目标上方
   * 3. 垂直下降到抓取位置
   * 4. [预留] 执行gripper闭合
   * 5. 垂直上升
   * 6. 收回到侧向位置
   */
  bool executeLeftArmGrasp();

  /**
   * @brief 执行抓取流程（右臂）
   * 镜像对称（Y方向相反）
   */
  bool executeRightArmGrasp();

  /**
   * @brief 坐标转换：相机坐标系 → 机器人基座坐标系
   */
  geometry_msgs::msg::PoseStamped transformToRobotFrame(
    const geometry_msgs::msg::PoseStamped& pose_in);

  /**
   * @brief 平滑滤波：使用滑动窗口平均
   * 减少YOLO检测抖动
   */
  geometry_msgs::msg::PoseStamped getSmoothedGraspPose();

  /**
   * @brief 生成预抓取位置（目标上方offset距离）
   */
  geometry_msgs::msg::PoseStamped generatePreGraspPose(
    const geometry_msgs::msg::PoseStamped& grasp_pose,
    double offset_z);

  /**
   * @brief 执行笛卡尔直线运动
   * 用于接近和退出阶段
   */
  bool executeCartesianPath(
    moveit::planning_interface::MoveGroupInterface& move_group,
    const std::vector<geometry_msgs::msg::Pose>& waypoints,
    double velocity_scaling = 0.1);

  // ========== Gripper控制接口（预留）==========
  
  /**
   * @brief 打开gripper
   * TODO: 根据你的gripper控制方式实现
   */
  void openGripper(const std::string& arm_name);

  /**
   * @brief 闭合gripper
   * TODO: 根据你的gripper控制方式实现  
   */
  void closeGripper(const std::string& arm_name);

  // ========== 成员变量 ==========
  
  // 初始化定时器
  rclcpp::TimerBase::SharedPtr init_timer_;
  
  // MoveIt接口
  std::shared_ptr<moveit::planning_interface::MoveGroupInterface> left_arm_move_group_;
  std::shared_ptr<moveit::planning_interface::MoveGroupInterface> right_arm_move_group_;

  // TF2
  std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
  std::shared_ptr<tf2_ros::TransformListener> tf_listener_;

  // ROS2通信
  rclcpp::Subscription<geometry_msgs::msg::PointStamped>::SharedPtr grasp_point_sub_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr execute_grasp_service_;
  rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr target_pose_pub_;  // 调试用

  // 抓取点缓存（用于平滑滤波）
  std::deque<geometry_msgs::msg::PoseStamped> grasp_pose_buffer_;
  std::mutex grasp_mutex_;

  // 参数
  std::string robot_base_frame_;      // 机器人基座坐标系 (默认: torso_link)
  std::string camera_frame_;          // 相机坐标系 (默认: camera_color_optical_frame)
  std::string active_arm_;            // 当前使用的手臂 (left_arm/right_arm)
  
  int smoothing_window_size_;         // 平滑窗口大小
  double pre_grasp_offset_z_;         // 预抓取偏移距离（Z方向）
  double retreat_offset_z_;           // 退出偏移距离（Z方向）
  double approach_velocity_scaling_;  // 接近速度缩放
  double retreat_velocity_scaling_;   // 退出速度缩放
  
  bool has_valid_grasp_pose_;         // 是否有有效抓取点
  rclcpp::Time last_grasp_update_;    // 最后更新时间
};

} // namespace g1_grasp

#endif // G1_GRASP_CONTROLLER_HPP
