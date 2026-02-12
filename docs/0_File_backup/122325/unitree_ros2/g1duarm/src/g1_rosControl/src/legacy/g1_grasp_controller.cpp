#include "g1_grasp_controller.hpp"
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <tf2/LinearMath/Quaternion.h>

namespace g1_grasp {

G1GraspController::G1GraspController(const rclcpp::NodeOptions& options)
  : Node("g1_grasp_controller", options),
    has_valid_grasp_pose_(false)
{
  // ========== 参数声明 ==========
  this->declare_parameter("robot_base_frame", "torso_link");
  this->declare_parameter("camera_frame", "camera_color_optical_frame");
  this->declare_parameter("active_arm", "left_arm");
  this->declare_parameter("smoothing_window_size", 5);
  this->declare_parameter("pre_grasp_offset_z", 0.15);      // 预抓取位置：目标上方15cm
  this->declare_parameter("retreat_offset_z", 0.15);        // 退出位置：上升15cm
  this->declare_parameter("approach_velocity_scaling", 0.1); // 接近时10%速度
  this->declare_parameter("retreat_velocity_scaling", 0.2);  // 退出时20%速度

  robot_base_frame_ = this->get_parameter("robot_base_frame").as_string();
  camera_frame_ = this->get_parameter("camera_frame").as_string();
  active_arm_ = this->get_parameter("active_arm").as_string();
  smoothing_window_size_ = this->get_parameter("smoothing_window_size").as_int();
  pre_grasp_offset_z_ = this->get_parameter("pre_grasp_offset_z").as_double();
  retreat_offset_z_ = this->get_parameter("retreat_offset_z").as_double();
  approach_velocity_scaling_ = this->get_parameter("approach_velocity_scaling").as_double();
  retreat_velocity_scaling_ = this->get_parameter("retreat_velocity_scaling").as_double();

  RCLCPP_INFO(this->get_logger(), "🤖 G1 Grasp Controller Initializing...");
  RCLCPP_INFO(this->get_logger(), "  📍 Robot base frame: %s", robot_base_frame_.c_str());
  RCLCPP_INFO(this->get_logger(), "  📷 Camera frame: %s", camera_frame_.c_str());
  RCLCPP_INFO(this->get_logger(), "  🦾 Active arm: %s", active_arm_.c_str());

  // ========== 初始化TF2 ==========
  tf_buffer_ = std::make_shared<tf2_ros::Buffer>(this->get_clock());
  tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

  // ========== ROS2通信 ==========
  grasp_point_sub_ = this->create_subscription<geometry_msgs::msg::PointStamped>(
    "/grasp_point", 10,
    std::bind(&G1GraspController::graspPointCallback, this, std::placeholders::_1));

  execute_grasp_service_ = this->create_service<std_srvs::srv::Trigger>(
    "/execute_grasp",
    std::bind(&G1GraspController::executeGraspService, this,
              std::placeholders::_1, std::placeholders::_2));

  target_pose_pub_ = this->create_publisher<geometry_msgs::msg::PoseStamped>(
    "/target_grasp_pose", 10);

  // ========== 延迟初始化MoveIt（等待节点完全激活）==========
  RCLCPP_INFO(this->get_logger(), "⏳ Waiting for node activation before initializing MoveIt...");
  init_timer_ = this->create_wall_timer(
    std::chrono::milliseconds(100),
    std::bind(&G1GraspController::initializeMoveIt, this));
}

// ========== MoveIt延迟初始化 ==========

void G1GraspController::initializeMoveIt()
{
  // 只执行一次
  init_timer_->cancel();
  
  RCLCPP_INFO(this->get_logger(), "⚙️  Initializing MoveIt interfaces...");
  
  try {
    left_arm_move_group_ = std::make_shared<moveit::planning_interface::MoveGroupInterface>(
      shared_from_this(), "left_arm");
    right_arm_move_group_ = std::make_shared<moveit::planning_interface::MoveGroupInterface>(
      shared_from_this(), "right_arm");

    // 设置末端执行器link（手掌中心）
    left_arm_move_group_->setEndEffectorLink("L_hand_base_link");
    right_arm_move_group_->setEndEffectorLink("R_hand_base_link");

    // 设置规划参数
    left_arm_move_group_->setPlanningTime(10.0);
    left_arm_move_group_->setNumPlanningAttempts(5);
    right_arm_move_group_->setPlanningTime(10.0);
    right_arm_move_group_->setNumPlanningAttempts(5);

    RCLCPP_INFO(this->get_logger(), "  ✅ Left arm end-effector: %s", 
                left_arm_move_group_->getEndEffectorLink().c_str());
    RCLCPP_INFO(this->get_logger(), "  ✅ Right arm end-effector: %s",
                right_arm_move_group_->getEndEffectorLink().c_str());
    
    // 打印planning frame（关键调试信息）
    std::string left_planning_frame = left_arm_move_group_->getPlanningFrame();
    std::string right_planning_frame = right_arm_move_group_->getPlanningFrame();
    
    RCLCPP_INFO(this->get_logger(), "  📐 Left arm planning frame: %s", left_planning_frame.c_str());
    RCLCPP_INFO(this->get_logger(), "  📐 Right arm planning frame: %s", right_planning_frame.c_str());
    
    // ⚠️ 关键修复：如果planning frame不是torso_link，更新robot_base_frame_
    if (left_planning_frame != robot_base_frame_) {
      RCLCPP_WARN(this->get_logger(), "  ⚠️ Planning frame (%s) 与 robot_base_frame (%s) 不一致！",
                  left_planning_frame.c_str(), robot_base_frame_.c_str());
      RCLCPP_WARN(this->get_logger(), "  ⚠️ 自动切换到MoveIt的planning frame: %s", left_planning_frame.c_str());
      robot_base_frame_ = left_planning_frame;  // 使用MoveIt的planning frame
    }

    RCLCPP_INFO(this->get_logger(), "✅ G1 Grasp Controller Ready!");
    RCLCPP_INFO(this->get_logger(), "📡 Subscribed to: /grasp_point");
    RCLCPP_INFO(this->get_logger(), "🎯 Call service: ros2 service call /execute_grasp std_srvs/srv/Trigger");
    
  } catch (const std::exception& e) {
    RCLCPP_ERROR(this->get_logger(), "❌ Failed to initialize MoveIt: %s", e.what());
    RCLCPP_ERROR(this->get_logger(), "   Please ensure 'demo_pure_bridge.launch.py' is running!");
  }
}

// ========== 回调函数实现 ==========

void G1GraspController::graspPointCallback(const geometry_msgs::msg::PointStamped::SharedPtr msg)
{
  std::lock_guard<std::mutex> lock(grasp_mutex_);

  // 将 PointStamped 转换为 PoseStamped（补充垂直向下的姿态）
  geometry_msgs::msg::PoseStamped pose_msg;
  pose_msg.header = msg->header;
  
  // ⚠️ Frame映射：YOLO发布camera_link，但TF树中实际是d435_link
  if (pose_msg.header.frame_id == "camera_link") {
    pose_msg.header.frame_id = "d435_link";
    RCLCPP_DEBUG(this->get_logger(), "🔄 Frame映射: camera_link → d435_link");
  }
  
  pose_msg.pose.position = msg->point;
  
  // 设置垂直向下的姿态（gripper朝向-Z方向）
  // 四元数 [x, y, z, w] = [0, 0, 0, 1] 表示无旋转（Z轴向上）
  // 需要绕X轴旋转180度，使gripper朝下
  tf2::Quaternion q;
  q.setRPY(M_PI, 0, 0);  // Roll=180度（绕X轴），Pitch=0, Yaw=0
  pose_msg.pose.orientation = tf2::toMsg(q);

  // ⚠️ 尝试转换到planning frame（odom）
  geometry_msgs::msg::PoseStamped transformed_pose;
  try {
    // 如果源frame和目标frame不同，进行TF转换
    if (pose_msg.header.frame_id != robot_base_frame_) {
      tf_buffer_->transform(pose_msg, transformed_pose, robot_base_frame_,
                            tf2::durationFromSec(0.5));
      RCLCPP_DEBUG(this->get_logger(), "✅ TF转换成功: %s → %s",
                   pose_msg.header.frame_id.c_str(), robot_base_frame_.c_str());
    } else {
      transformed_pose = pose_msg;
    }
  } catch (const tf2::TransformException& ex) {
    RCLCPP_WARN_THROTTLE(this->get_logger(), *this->get_clock(), 2000,
                         "⚠️ TF转换失败 (%s → %s): %s",
                         pose_msg.header.frame_id.c_str(),
                         robot_base_frame_.c_str(), ex.what());
    // 转换失败时，假设数据已经在正确坐标系（fallback）
    transformed_pose = pose_msg;
    transformed_pose.header.frame_id = robot_base_frame_;
  }

  grasp_pose_buffer_.push_back(transformed_pose);
  if (grasp_pose_buffer_.size() > static_cast<size_t>(smoothing_window_size_)) {
    grasp_pose_buffer_.pop_front();
  }

  has_valid_grasp_pose_ = true;
  last_grasp_update_ = this->get_clock()->now();

  // 发布平滑后的目标位置（用于RViz可视化）
  if (grasp_pose_buffer_.size() >= 3) {  // 至少3个点才开始发布
    auto smoothed_pose = getSmoothedGraspPose();
    target_pose_pub_->publish(smoothed_pose);

    // 偶尔打印调试信息
    static int counter = 0;
    if (++counter % 10 == 0) {
      RCLCPP_INFO(this->get_logger(), 
                  "📍 平滑后的抓取点 [%s]: X=%.3f, Y=%.3f, Z=%.3f (垂直向下)",
                  robot_base_frame_.c_str(),
                  smoothed_pose.pose.position.x,
                  smoothed_pose.pose.position.y,
                  smoothed_pose.pose.position.z);
    }
  }
}

void G1GraspController::executeGraspService(
  const std::shared_ptr<std_srvs::srv::Trigger::Request> /*request*/,
  std::shared_ptr<std_srvs::srv::Trigger::Response> response)
{
  RCLCPP_INFO(this->get_logger(), "🎯 收到抓取执行请求!");

  // 检查MoveIt是否已初始化
  if (!left_arm_move_group_ || !right_arm_move_group_) {
    response->success = false;
    response->message = "❌ MoveIt接口未初始化！请等待几秒后重试。";
    RCLCPP_ERROR(this->get_logger(), "%s", response->message.c_str());
    return;
  }

  if (!has_valid_grasp_pose_) {
    response->success = false;
    response->message = "❌ 没有有效的抓取点！请确保YOLO节点正在运行。";
    RCLCPP_ERROR(this->get_logger(), "%s", response->message.c_str());
    return;
  }

  // 检查抓取点是否过时（超过2秒没更新）
  auto time_since_update = (this->get_clock()->now() - last_grasp_update_).seconds();
  if (time_since_update > 2.0) {
    response->success = false;
    response->message = "⚠️ 抓取点数据过时（" + std::to_string(time_since_update) + "秒前）";
    RCLCPP_WARN(this->get_logger(), "%s", response->message.c_str());
    return;
  }

  // 使用智能手臂选择策略
  bool success = executeSmartGrasp();

  response->success = success;
  response->message = success ? "✅ 抓取执行成功!" : "❌ 抓取执行失败!";
  RCLCPP_INFO(this->get_logger(), "%s", response->message.c_str());
}

// ========== 核心功能实现 ==========

bool G1GraspController::executeSmartGrasp()
{
  RCLCPP_INFO(this->get_logger(), "🤖 智能手臂选择策略：优先右臂 → 失败则左臂");

  // 获取目标抓取点
  geometry_msgs::msg::PoseStamped grasp_pose;
  {
    std::lock_guard<std::mutex> lock(grasp_mutex_);
    grasp_pose = getSmoothedGraspPose();
  }

  RCLCPP_INFO(this->get_logger(), "  📍 目标抓取点 [%s]: [%.3f, %.3f, %.3f]",
              grasp_pose.header.frame_id.c_str(),
              grasp_pose.pose.position.x,
              grasp_pose.pose.position.y,
              grasp_pose.pose.position.z);
  
  RCLCPP_INFO(this->get_logger(), "  🎯 姿态 (Quat): [%.3f, %.3f, %.3f, %.3f]",
              grasp_pose.pose.orientation.x,
              grasp_pose.pose.orientation.y,
              grasp_pose.pose.orientation.z,
              grasp_pose.pose.orientation.w);

  // ===== 策略1: 优先尝试右臂 =====
  RCLCPP_INFO(this->get_logger(), "🔍 Step 1: 检查右臂可达性...");
  
  // 生成右臂的侧向准备位置（Y轴负方向）
  auto right_lateral_pose = grasp_pose;
  right_lateral_pose.pose.position.y -= 0.20;
  right_lateral_pose.pose.position.z += pre_grasp_offset_z_;

  bool right_arm_reachable = checkReachability(*right_arm_move_group_, right_lateral_pose);

  if (right_arm_reachable) {
    RCLCPP_INFO(this->get_logger(), "  ✅ 右臂可达，使用右臂执行抓取");
    bool success = executeRightArmGrasp();
    
    if (success) {
      RCLCPP_INFO(this->get_logger(), "🎉 右臂抓取成功!");
      return true;
    } else {
      RCLCPP_WARN(this->get_logger(), "  ⚠️ 右臂规划/执行失败，尝试左臂...");
    }
  } else {
    RCLCPP_WARN(this->get_logger(), "  ⚠️ 右臂无法到达目标位置（超出工作空间或存在碰撞）");
  }

  // ===== 策略2: 回退到左臂 =====
  RCLCPP_INFO(this->get_logger(), "🔍 Step 2: 检查左臂可达性...");
  
  // 生成左臂的侧向准备位置（Y轴正方向）
  auto left_lateral_pose = grasp_pose;
  left_lateral_pose.pose.position.y += 0.20;
  left_lateral_pose.pose.position.z += pre_grasp_offset_z_;

  bool left_arm_reachable = checkReachability(*left_arm_move_group_, left_lateral_pose);

  if (left_arm_reachable) {
    RCLCPP_INFO(this->get_logger(), "  ✅ 左臂可达，使用左臂执行抓取");
    bool success = executeLeftArmGrasp();
    
    if (success) {
      RCLCPP_INFO(this->get_logger(), "🎉 左臂抓取成功!");
      return true;
    } else {
      RCLCPP_ERROR(this->get_logger(), "  ❌ 左臂规划/执行也失败了");
    }
  } else {
    RCLCPP_ERROR(this->get_logger(), "  ❌ 左臂也无法到达目标位置");
  }

  // ===== 两个手臂都失败 =====
  RCLCPP_ERROR(this->get_logger(), "❌ 左右臂都无法完成抓取任务！");
  RCLCPP_ERROR(this->get_logger(), "   可能原因：");
  RCLCPP_ERROR(this->get_logger(), "   1. 目标点超出机器人工作空间");
  RCLCPP_ERROR(this->get_logger(), "   2. 存在碰撞无法规划");
  RCLCPP_ERROR(this->get_logger(), "   3. 目标位置需要调整");
  
  return false;
}

bool G1GraspController::checkReachability(
  moveit::planning_interface::MoveGroupInterface& move_group,
  const geometry_msgs::msg::PoseStamped& target_pose_stamped)  // ✅ 改为接收PoseStamped
{
  // 验证frame_id
  if (target_pose_stamped.header.frame_id != robot_base_frame_) {
    RCLCPP_WARN(this->get_logger(), "    ⚠️ Target frame (%s) != planning frame (%s)", 
                target_pose_stamped.header.frame_id.c_str(), robot_base_frame_.c_str());
  }
  
  // 🔍 调试：打印发送给MoveIt的详细信息
  RCLCPP_INFO(this->get_logger(), "    📤 发送给MoveIt的目标:");
  RCLCPP_INFO(this->get_logger(), "       Frame: %s", target_pose_stamped.header.frame_id.c_str());
  RCLCPP_INFO(this->get_logger(), "       Position: [%.3f, %.3f, %.3f]",
              target_pose_stamped.pose.position.x, target_pose_stamped.pose.position.y, target_pose_stamped.pose.position.z);
  RCLCPP_INFO(this->get_logger(), "       Orientation: [%.3f, %.3f, %.3f, %.3f]",
              target_pose_stamped.pose.orientation.x, target_pose_stamped.pose.orientation.y,
              target_pose_stamped.pose.orientation.z, target_pose_stamped.pose.orientation.w);
  RCLCPP_INFO(this->get_logger(), "       Planning group: %s", move_group.getName().c_str());
  RCLCPP_INFO(this->get_logger(), "       End effector: %s", move_group.getEndEffectorLink().c_str());
  
  // 使用PoseStamped版本的setPoseTarget，确保frame_id正确
  bool set_success = move_group.setPoseTarget(target_pose_stamped);
  if (!set_success) {
    RCLCPP_ERROR(this->get_logger(), "    ❌ setPoseTarget失败！");
    return false;
  }
  
  // 使用plan()而不是move()，只检查是否能规划出路径
  RCLCPP_INFO(this->get_logger(), "    🔄 开始规划...");
  moveit::planning_interface::MoveGroupInterface::Plan plan;
  auto result = move_group.plan(plan);

  if (result == moveit::core::MoveItErrorCode::SUCCESS) {
    RCLCPP_INFO(this->get_logger(), "    ✅ IK有解且可规划路径");
    return true;
  } else {
    RCLCPP_WARN(this->get_logger(), "    ❌ 无法规划到目标位置 (错误码: %d)", result.val);
    return false;
  }
}

bool G1GraspController::executeLeftArmGrasp()
{
  RCLCPP_INFO(this->get_logger(), "🦾 开始执行左臂抓取 (侧向接近策略)...");

  auto& move_group = *left_arm_move_group_;
  
  // 1. 获取平滑后的抓取位置
  geometry_msgs::msg::PoseStamped grasp_pose;
  {
    std::lock_guard<std::mutex> lock(grasp_mutex_);
    grasp_pose = getSmoothedGraspPose();
  }

  RCLCPP_INFO(this->get_logger(), "  📍 目标抓取点: [%.3f, %.3f, %.3f]",
              grasp_pose.pose.position.x,
              grasp_pose.pose.position.y,
              grasp_pose.pose.position.z);

  // ===== 新策略：侧向接近 =====
  // 由于垫子离躯干很近，我们采用三段式路径：
  // Step 1: 移动到侧向位置（Y方向偏移，远离垫子）
  // Step 2: 向前伸展到目标上方
  // Step 3: 下降到抓取点

  // 2. 生成侧向准备位置（左臂：Y轴正方向偏移20cm，Z轴上方15cm）
  auto lateral_pose = grasp_pose;
  lateral_pose.pose.position.y += 0.20;  // 左侧偏移20cm（远离躯干中心）
  lateral_pose.pose.position.z += pre_grasp_offset_z_;  // 上方15cm
  // X保持不变，还在躯干附近
  lateral_pose.header.stamp = this->get_clock()->now();  // 更新时间戳

  RCLCPP_INFO(this->get_logger(), "  ⬅️  Step 1: 移动到侧向准备位置 (Y+0.20m, Z+%.2fm)...", 
              pre_grasp_offset_z_);
  move_group.setMaxVelocityScalingFactor(0.3);  // ✅ 添加速度控制
  move_group.setPoseTarget(lateral_pose);
  auto result = move_group.move();
  
  if (result != moveit::core::MoveItErrorCode::SUCCESS) {
    RCLCPP_ERROR(this->get_logger(), "    ❌ 移动到侧向位置失败!");
    return false;
  }
  RCLCPP_INFO(this->get_logger(), "    ✅ 到达侧向准备位置 [%.3f, %.3f, %.3f]",
              lateral_pose.pose.position.x,
              lateral_pose.pose.position.y,
              lateral_pose.pose.position.z);

  // 3. 从侧向位置移动到目标正上方（收回Y偏移，保持Z高度）
  auto above_target_pose = grasp_pose;
  above_target_pose.pose.position.z += pre_grasp_offset_z_;  // 保持高度
  above_target_pose.header.stamp = this->get_clock()->now();  // 更新时间戳

  RCLCPP_INFO(this->get_logger(), "  ➡️  Step 2: 向前伸展到目标上方 (X方向)...");
  std::vector<geometry_msgs::msg::Pose> extend_waypoints;
  extend_waypoints.push_back(lateral_pose.pose);
  extend_waypoints.push_back(above_target_pose.pose);
  
  if (!executeCartesianPath(move_group, extend_waypoints, 0.15)) {  // ✅ 速度参数会生效
    RCLCPP_ERROR(this->get_logger(), "    ❌ 向前伸展失败!");
    return false;
  }
  RCLCPP_INFO(this->get_logger(), "    ✅ 到达目标正上方");

  // 4. 垂直下降到抓取位置
  RCLCPP_INFO(this->get_logger(), "  ⬇️  Step 3: 垂直下降到抓取点...");
  std::vector<geometry_msgs::msg::Pose> descend_waypoints;
  descend_waypoints.push_back(above_target_pose.pose);
  descend_waypoints.push_back(grasp_pose.pose);
  
  if (!executeCartesianPath(move_group, descend_waypoints, approach_velocity_scaling_)) {
    RCLCPP_ERROR(this->get_logger(), "    ❌ 下降到抓取点失败!");
    return false;
  }
  RCLCPP_INFO(this->get_logger(), "    ✅ 到达抓取点");

  // 5. [预留] 执行gripper闭合
  RCLCPP_INFO(this->get_logger(), "  🤏 Step 4: 执行抓取动作...");
  closeGripper("left_arm");
  RCLCPP_INFO(this->get_logger(), "    ✅ Gripper闭合完成 (预留功能)");

  // 6. 逆向退出：上升 → 收回 → 侧向
  RCLCPP_INFO(this->get_logger(), "  ⬆️  Step 5: 垂直上升...");
  std::vector<geometry_msgs::msg::Pose> ascend_waypoints;
  ascend_waypoints.push_back(grasp_pose.pose);
  ascend_waypoints.push_back(above_target_pose.pose);
  
  if (!executeCartesianPath(move_group, ascend_waypoints, retreat_velocity_scaling_)) {
    RCLCPP_WARN(this->get_logger(), "    ⚠️ 上升失败，尝试常规运动...");
    move_group.setPoseTarget(above_target_pose.pose);
    move_group.move();
  }
  RCLCPP_INFO(this->get_logger(), "    ✅ 上升完成");

  RCLCPP_INFO(this->get_logger(), "  ⬅️  Step 6: 收回到侧向安全位置...");
  move_group.setPoseTarget(lateral_pose.pose);
  move_group.move();
  RCLCPP_INFO(this->get_logger(), "    ✅ 收回到侧向位置");

  RCLCPP_INFO(this->get_logger(), "🎉 左臂抓取流程完成!");
  return true;
}

bool G1GraspController::executeRightArmGrasp()
{
  RCLCPP_INFO(this->get_logger(), "🦾 开始执行右臂抓取 (侧向接近策略)...");

  auto& move_group = *right_arm_move_group_;
  
  // 1. 获取平滑后的抓取位置
  geometry_msgs::msg::PoseStamped grasp_pose;
  {
    std::lock_guard<std::mutex> lock(grasp_mutex_);
    grasp_pose = getSmoothedGraspPose();
  }

  RCLCPP_INFO(this->get_logger(), "  📍 目标抓取点: [%.3f, %.3f, %.3f]",
              grasp_pose.pose.position.x,
              grasp_pose.pose.position.y,
              grasp_pose.pose.position.z);

  // ===== 右臂策略：镜像对称（Y方向相反）=====
  
  // 2. 生成侧向准备位置（右臂：Y轴负方向偏移20cm，Z轴上方15cm）
  auto lateral_pose = grasp_pose;
  lateral_pose.pose.position.y -= 0.20;  // 右侧偏移20cm（远离躯干中心）
  lateral_pose.pose.position.z += pre_grasp_offset_z_;
  lateral_pose.header.stamp = this->get_clock()->now();  // 更新时间戳

  RCLCPP_INFO(this->get_logger(), "  ➡️  Step 1: 移动到侧向准备位置 (Y-0.20m, Z+%.2fm)...", 
              pre_grasp_offset_z_);
  move_group.setMaxVelocityScalingFactor(0.3);  // ✅ 添加速度控制
  move_group.setPoseTarget(lateral_pose);
  auto result = move_group.move();
  
  if (result != moveit::core::MoveItErrorCode::SUCCESS) {
    RCLCPP_ERROR(this->get_logger(), "    ❌ 移动到侧向位置失败!");
    return false;
  }
  RCLCPP_INFO(this->get_logger(), "    ✅ 到达侧向准备位置");

  // 3. 从侧向位置移动到目标正上方
  auto above_target_pose = grasp_pose;
  above_target_pose.pose.position.z += pre_grasp_offset_z_;
  above_target_pose.header.stamp = this->get_clock()->now();  // 更新时间戳

  RCLCPP_INFO(this->get_logger(), "  ⬅️  Step 2: 向前伸展到目标上方...");
  std::vector<geometry_msgs::msg::Pose> extend_waypoints;
  extend_waypoints.push_back(lateral_pose.pose);
  extend_waypoints.push_back(above_target_pose.pose);
  
  if (!executeCartesianPath(move_group, extend_waypoints, 0.15)) {
    RCLCPP_ERROR(this->get_logger(), "    ❌ 向前伸展失败!");
    return false;
  }
  RCLCPP_INFO(this->get_logger(), "    ✅ 到达目标正上方");

  // 4. 垂直下降到抓取位置
  RCLCPP_INFO(this->get_logger(), "  ⬇️  Step 3: 垂直下降到抓取点...");
  std::vector<geometry_msgs::msg::Pose> descend_waypoints;
  descend_waypoints.push_back(above_target_pose.pose);
  descend_waypoints.push_back(grasp_pose.pose);
  
  if (!executeCartesianPath(move_group, descend_waypoints, approach_velocity_scaling_)) {
    RCLCPP_ERROR(this->get_logger(), "    ❌ 下降到抓取点失败!");
    return false;
  }
  RCLCPP_INFO(this->get_logger(), "    ✅ 到达抓取点");

  // 5. [预留] 执行gripper闭合
  RCLCPP_INFO(this->get_logger(), "  🤏 Step 4: 执行抓取动作...");
  closeGripper("right_arm");
  RCLCPP_INFO(this->get_logger(), "    ✅ Gripper闭合完成 (预留功能)");

  // 6. 逆向退出
  RCLCPP_INFO(this->get_logger(), "  ⬆️  Step 5: 垂直上升...");
  std::vector<geometry_msgs::msg::Pose> ascend_waypoints;
  ascend_waypoints.push_back(grasp_pose.pose);
  ascend_waypoints.push_back(above_target_pose.pose);
  
  if (!executeCartesianPath(move_group, ascend_waypoints, retreat_velocity_scaling_)) {
    RCLCPP_WARN(this->get_logger(), "    ⚠️ 上升失败，尝试常规运动...");
    move_group.setPoseTarget(above_target_pose.pose);
    move_group.move();
  }
  RCLCPP_INFO(this->get_logger(), "    ✅ 上升完成");

  RCLCPP_INFO(this->get_logger(), "  ➡️  Step 6: 收回到侧向安全位置...");
  move_group.setPoseTarget(lateral_pose.pose);
  move_group.move();
  RCLCPP_INFO(this->get_logger(), "    ✅ 收回到侧向位置");

  RCLCPP_INFO(this->get_logger(), "🎉 右臂抓取流程完成!");
  return true;
}

// ========== 辅助函数实现 ==========

geometry_msgs::msg::PoseStamped G1GraspController::transformToRobotFrame(
  const geometry_msgs::msg::PoseStamped& pose_in)
{
  geometry_msgs::msg::PoseStamped pose_out;

  try {
    // 等待transform
    if (!tf_buffer_->canTransform(robot_base_frame_, pose_in.header.frame_id,
                                  tf2::TimePointZero, tf2::durationFromSec(0.5))) {
      RCLCPP_WARN_THROTTLE(this->get_logger(), *this->get_clock(), 2000,
                           "⚠️ Transform from %s to %s not available",
                           pose_in.header.frame_id.c_str(), robot_base_frame_.c_str());
      return pose_in;
    }

    // 执行变换
    pose_out = tf_buffer_->transform(pose_in, robot_base_frame_, tf2::durationFromSec(0.5));

  } catch (tf2::TransformException& ex) {
    RCLCPP_ERROR(this->get_logger(), "❌ Transform failed: %s", ex.what());
    pose_out = pose_in;
    pose_out.header.frame_id = robot_base_frame_;
  }

  return pose_out;
}

geometry_msgs::msg::PoseStamped G1GraspController::getSmoothedGraspPose()
{
  // 注意：调用此函数前需要加锁
  if (grasp_pose_buffer_.empty()) {
    return geometry_msgs::msg::PoseStamped();
  }

  geometry_msgs::msg::PoseStamped smoothed_pose;
  smoothed_pose.header = grasp_pose_buffer_.back().header;
  
  // 计算滑动窗口平均
  double sum_x = 0.0, sum_y = 0.0, sum_z = 0.0;
  for (const auto& pose : grasp_pose_buffer_) {
    sum_x += pose.pose.position.x;
    sum_y += pose.pose.position.y;
    sum_z += pose.pose.position.z;
  }

  size_t n = grasp_pose_buffer_.size();
  smoothed_pose.pose.position.x = sum_x / n;
  smoothed_pose.pose.position.y = sum_y / n;
  smoothed_pose.pose.position.z = sum_z / n;

  // 姿态直接使用最新的（也可以做四元数平均，但比较复杂）
  smoothed_pose.pose.orientation = grasp_pose_buffer_.back().pose.orientation;

  return smoothed_pose;
}

geometry_msgs::msg::PoseStamped G1GraspController::generatePreGraspPose(
  const geometry_msgs::msg::PoseStamped& grasp_pose,
  double offset_z)
{
  auto pre_grasp_pose = grasp_pose;
  pre_grasp_pose.pose.position.z += offset_z;  // Z轴上移
  return pre_grasp_pose;
}

bool G1GraspController::executeCartesianPath(
  moveit::planning_interface::MoveGroupInterface& move_group,
  const std::vector<geometry_msgs::msg::Pose>& waypoints,
  double velocity_scaling)
{
  moveit_msgs::msg::RobotTrajectory trajectory;
  const double jump_threshold = 0.0;  // 禁用跳跃检测
  const double eef_step = 0.01;       // 1cm步长

  double fraction = move_group.computeCartesianPath(
    waypoints, eef_step, jump_threshold, trajectory);

  if (fraction < 0.9) {  // 至少90%的路径可行
    RCLCPP_WARN(this->get_logger(), 
                "⚠️ 笛卡尔路径规划不完整: %.1f%%", fraction * 100.0);
    return false;
  }

  RCLCPP_INFO(this->get_logger(), 
              "  ✅ 笛卡尔路径规划成功: %.1f%%，应用速度缩放 %.2f", 
              fraction * 100.0, velocity_scaling);

  // ✅ 关键修复：应用速度缩放到轨迹
  auto plan = moveit::planning_interface::MoveGroupInterface::Plan();
  plan.trajectory_ = trajectory;
  
  // 重新计算轨迹时间戳（应用速度缩放）
  robot_trajectory::RobotTrajectory rt(
      move_group.getRobotModel(), 
      move_group.getName());
  
  rt.setRobotTrajectoryMsg(*move_group.getCurrentState(), trajectory);
  
  trajectory_processing::TimeOptimalTrajectoryGeneration totg;
  bool time_param_success = totg.computeTimeStamps(rt, velocity_scaling, velocity_scaling);
  
  if (!time_param_success) {
    RCLCPP_WARN(this->get_logger(), "⚠️ 时间参数化失败，使用默认速度");
  } else {
    rt.getRobotTrajectoryMsg(plan.trajectory_);
  }

  // 执行
  auto result = move_group.execute(plan);
  return (result == moveit::core::MoveItErrorCode::SUCCESS);
}

// ========== Gripper控制（预留）==========

void G1GraspController::openGripper(const std::string& arm_name)
{
  RCLCPP_INFO(this->get_logger(), "  [预留] 打开 %s gripper", arm_name.c_str());
  // TODO: 根据你的gripper控制方式实现
  // 可能的方式：
  // 1. 发布到gripper控制话题
  // 2. 调用gripper控制服务
  // 3. 通过硬件接口直接控制
  rclcpp::sleep_for(std::chrono::milliseconds(500));  // 模拟gripper动作时间
}

void G1GraspController::closeGripper(const std::string& arm_name)
{
  RCLCPP_INFO(this->get_logger(), "  [预留] 闭合 %s gripper", arm_name.c_str());
  // TODO: 根据你的gripper控制方式实现
  rclcpp::sleep_for(std::chrono::milliseconds(500));  // 模拟gripper动作时间
}

} // namespace g1_grasp

// ========== 主函数 ==========

int main(int argc, char** argv)
{
  rclcpp::init(argc, argv);

  auto node = std::make_shared<g1_grasp::G1GraspController>();

  // 使用多线程executor（MoveIt需要）
  rclcpp::executors::MultiThreadedExecutor executor;
  executor.add_node(node);

  RCLCPP_INFO(node->get_logger(), "🚀 G1 Grasp Controller is running...");

  executor.spin();

  rclcpp::shutdown();
  return 0;
}
