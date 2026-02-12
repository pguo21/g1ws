#ifndef G1_MOTION_PLANNER_HPP
#define G1_MOTION_PLANNER_HPP

#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <string>
#include <vector>
#include <memory>

namespace g1_control {

/**
 * @brief G1机器人运动规划策略模块 (纯算法库)
 * 
 * 功能：
 * - 双臂选择策略（LEFT_FIRST/RIGHT_FIRST/SPECIFIC_ARM/DUAL_ARM）
 * - 双臂容错规划（左臂失败自动尝试右臂）
 * - 接近策略计算（approach + final grasp两阶段）
 * - 碰撞管理（添加/移除虚拟障碍物）
 * - 轨迹存储（缓存成功的规划结果）
 * 
 * 特点：
 * - 纯函数式设计，不涉及ROS通讯（发布/订阅/服务）
 * - 所有参数从YAML配置文件加载
 * - 返回PlanningReport，由Executor负责执行
 */
class G1MotionPlanner {
public:
    // ========== 枚举定义 ==========
    
    enum class ArmSelectionMode { 
        LEFT_FIRST,     // 优先左臂，失败则尝试右臂
        RIGHT_FIRST,    // 优先右臂，失败则尝试左臂
        DUAL_ARM,       // 双臂协调规划（未来扩展）
        SPECIFIC_ARM    // 仅使用指定单臂
    };
    
    enum class PlanningResult {
        SUCCESS,              // 规划成功
        FAILED_LEFT_ARM,      // 左臂规划失败
        FAILED_RIGHT_ARM,     // 右臂规划失败
        FAILED_BOTH_ARMS,     // 双臂均失败
        INVALID_POSE          // 目标位姿无效
    };
    
    // ========== 配置结构体 ==========
    
    /**
     * @brief 规划器配置参数（从YAML加载）
     */
    struct PlanningConfig {
        // 基础规划参数
        double velocity_scaling;
        double acceleration_scaling;
        double planning_time;
        int planning_attempts;
        double orientation_tolerance;
        std::string planner_id;
        
        // 抓取策略参数
        double approach_offset;
        double approach_wait_time;
        double final_approach_velocity;
        
        // 归零参数
        double home_velocity_scaling;
        double home_acceleration_scaling;
        
        // 碰撞管理参数
        double collision_plane_size_x;
        double collision_plane_size_y;
        double collision_plane_thickness;
        int collision_scene_update_delay_ms;
        
        // 手臂选择参数
        std::string arm_selection_mode_str;
        std::string preferred_arm;
    };
    
    /**
     * @brief 规划报告（返回给Executor）
     */
    struct PlanningReport {
        PlanningResult result;
        std::string successful_arm;
        std::string error_message;
        double planning_duration;
    };

    // ========== 构造函数 ==========
    
    /**
     * @brief 构造函数
     * @param node ROS2节点共享指针（用于日志输出和参数加载）
     * @param left_move_group 左臂MoveGroup接口
     * @param right_move_group 右臂MoveGroup接口
     */
    G1MotionPlanner(
        rclcpp::Node::SharedPtr node,
        std::shared_ptr<moveit::planning_interface::MoveGroupInterface> left_move_group,
        std::shared_ptr<moveit::planning_interface::MoveGroupInterface> right_move_group
    );

    // ========== 配置管理 ==========
    
    /**
     * @brief 从ROS参数服务器加载YAML配置
     * 
     * 功能：读取g1_motion_planner_config.yaml中的所有参数并应用到规划器
     * 
     * @param config_namespace YAML根命名空间（默认: "motion_planner"）
     * 
     * 读取的参数包括：
     * - planning.velocity_scaling          → 速度缩放因子
     * - planning.acceleration_scaling      → 加速度缩放因子
     * - planning.planning_time             → 规划超时时间
     * - planning.planning_attempts         → 规划尝试次数
     * - planning.orientation_tolerance     → 姿态容差
     * - planning.planner_id                → 规划器算法ID
     * - grasp_strategy.approach_offset     → 预抓取偏移
     * - grasp_strategy.approach_wait_time  → 等待时间
     * - grasp_strategy.final_approach_velocity → 最终接近速度
     * - home.velocity_scaling              → 归零速度
     * - home.acceleration_scaling          → 归零加速度
     * - collision.plane_size_x/y           → 碰撞平面尺寸
     * - collision.plane_thickness          → 碰撞平面厚度
     * - collision.scene_update_delay_ms    → 场景更新延迟
     * - arm_selection.mode                 → 手臂选择模式
     * - arm_selection.preferred_arm        → 首选手臂
     * 
     * 使用示例：
     * @code
     * auto planner = std::make_unique<G1MotionPlanner>(node, left_mg, right_mg);
     * planner->loadConfigFromParams();  // 自动从motion_planner命名空间加载
     * @endcode
     * 
     * @note 必须在launch文件中加载对应的YAML文件到参数服务器
     * @throws 如果参数缺失，将使用代码中的默认值并输出警告
     */
    void loadConfigFromParams(const std::string& config_namespace = "motion_planner");
    
    /**
     * @brief 手动设置规划配置（运行时动态调整）
     * 
     * @param config 完整的规划配置结构体
     * 
     * 使用场景：
     * - 需要在代码中动态修改参数
     * - 不通过YAML文件配置
     * - 测试不同参数组合
     */
    void setPlanningConfig(const PlanningConfig& config);
    
    /**
     * @brief 设置手臂选择模式（快捷方法）
     * @param mode 手臂选择策略枚举
     */
    void setArmSelectionMode(ArmSelectionMode mode);
    
    /**
     * @brief 设置首选手臂（快捷方法）
     * @param arm_name 手臂名称 ("left_arm" 或 "right_arm")
     */
    void setPreferredArm(const std::string& arm_name);

    // ========== SECTION 1: 核心规划器 (Core Planners) ==========
    
    /**
     * @brief 【核心规划器1】关节空间规划
     * 
     * 功能：使用RRT/RRTConnect等算法在关节空间规划轨迹
     * 
     * @param arm_name 手臂名称 ("left_arm" 或 "right_arm")
     * @param target_pose 目标位姿
     * @param start_state 起始机器人状态（nullptr则使用当前状态）
     * @return 规划报告
     * 
     * 应用场景：
     * - 长距离运动（joint space更高效）
     * - 需要避障的复杂路径
     * - 抓取Phase1：到达接近位置
     * 
     * 使用后续调用：
     * - getLastSuccessfulPlan() 获取规划的轨迹
     */
    PlanningReport planJointSpace(
        const std::string& arm_name,
        const geometry_msgs::msg::PoseStamped& target_pose,
        const moveit::core::RobotStatePtr& start_state = nullptr
    );
    
    /**
     * @brief 【核心规划器2】笛卡尔空间直线运动
     * 
     * 功能：从当前末端执行器位姿沿指定方向移动指定距离，保持姿态不变
     * 
     * @param arm_name 手臂名称 ("left_arm" 或 "right_arm")
     * @param direction 运动方向向量 {x, y, z}，会自动归一化
     * @param distance 运动距离（米），正数表示沿direction方向
     * @param current_state 当前机器人状态（用于FK计算起点）
     * @param eef_step 笛卡尔路径步长（默认5mm）
     * @param min_fraction 最小完成度要求（默认0.95，即95%）
     * @return 规划报告
     * 
     * 应用场景：
     * - 抓取后抬升：direction={0,0,1}, distance=0.03 （抬升30mm）
     * - 抓取前下降：direction={0,0,-1}, distance=0.05 （下降50mm）
     * - 横向避障：direction={0,1,0}, distance=0.1 （右移100mm）
     * 
     * 技术特点：
     * - 使用MoveIt的computeCartesianPath保持姿态
     * - 自动检测关节限位和碰撞
     * - 返回fraction表示路径完成度
     * 
     * 使用后续调用：
     * - getLastSuccessfulPlan() 获取规划的轨迹
     * 
     * @note 如果fraction < min_fraction，规划失败
     */
    PlanningReport planCartesianMove(
        const std::string& arm_name,
        const std::vector<double>& direction,
        double distance,
        const moveit::core::RobotStatePtr& current_state,
        double eef_step = 0.005,
        double min_fraction = 0.95
    );

    // ========== SECTION 2: 任务规划 (Planning Tasks) ==========
    
    /**
     * @brief 【任务规划1a】Phase1 - 规划到接近位置
     * 
     * 功能：规划从当前位置到approach位置的轨迹
     * 
     * @param target_pose 最终抓取位姿（物体位置）
     * @return 规划报告
     * 
     * 任务流程：
     * Step 1: 计算approach位姿（target上方approach_offset米）
     * Step 2: 调用planJointSpace() - 规划到approach位置
     * 
     * 使用后续调用：
     * - getApproachPlan() 获取Phase1轨迹
     * - getLastSuccessfulArm() 获取使用的手臂
     */
    PlanningReport planGraspPhase1Approach(
        const geometry_msgs::msg::PoseStamped& target_pose
    );
    
    /**
     * @brief 【任务规划1b】Phase2 - 基于Phase1终点规划最终下降
     * 
     * 功能：从Phase1轨迹的终点状态规划笛卡尔下降到最终抓取位置
     * 
     * @param arm_name 使用的手臂名称（应与Phase1相同）
     * @return 规划报告
     * 
     * 任务流程：
     * Step 1: 提取Phase1轨迹的终点状态
     * Step 2: 笛卡尔路径规划到最终目标位置
     * 
     * 使用后续调用：
     * - getFinalApproachPlan() 获取Phase2轨迹
     * 
     * @note 使用Phase1的规划终点（理论值），不依赖实际执行位置
     */
    PlanningReport planGraspPhase2FinalGrasp(const std::string& arm_name);
    
    /**
     * @brief 【任务规划1 - 废弃】两阶段抓取任务（一次性规划）
     * 
     * @deprecated 使用 planGraspPhase1Approach() + planGraspPhase2FinalGrasp() 替代
     * 
     * 功能：规划完整的抓取动作（接近 + 最终抓取）
     * 
     * @param target_pose 最终抓取位姿（物体位置）
     * @return 规划报告
     * 
     * 任务流程：
     * Step 1: 计算approach位姿（target上方approach_offset米）
     * Step 2: 调用planJointSpace() - Phase1轨迹（当前→approach）
     * Step 3: 提取Phase1终点关节状态
     * Step 4: 调用planCartesianMove() - Phase2轨迹（approach→target，笛卡尔下降）
     * 
     * 执行流程（由Executor负责）：
     * 1. 执行Phase1轨迹
     * 2. 等待approach_wait_time秒
     * 3. 执行Phase2轨迹
     * 
     * 使用后续调用：
     * - getApproachPlan() 获取Phase1轨迹
     * - getFinalApproachPlan() 获取Phase2轨迹
     */
    PlanningReport planGraspTask(const geometry_msgs::msg::PoseStamped& target_pose);
    
    /**
     * @brief 【任务规划2】返回到PRE_GRASP任务（抓取后抬升）
     * 
     * 功能：规划抓取后的安全抬升动作（Null-space笛卡尔运动）
     * 
     * @param locked_joint_state 当前关节状态（从g1_controlros的locked_joint_states获取）
     * @param lift_height 抬升高度（米，默认30mm）
     * @return 规划报告
     * 
     * 任务流程：
     * Step 1: 从locked_joint_state构造RobotState
     * Step 2: 调用planCartesianMove() - 向上抬升lift_height米
     * 
     * 技术要点：
     * - 使用locked_joint_states而非joint_states避免tracking error（~7°）
     * - 保持末端执行器姿态不变，只改变position.z
     * - Phase2（返回PRE_GRASP）由g1_controlros的关节插值完成
     * 
     * 使用后续调用：
     * - getLastSuccessfulPlan() 获取抬升轨迹
     */
    PlanningReport planReturnToPreGraspTask(
        const sensor_msgs::msg::JointState::SharedPtr& locked_joint_state,
        double lift_height = 0.030
    );
    
    /**
     * @brief 【任务规划3】归零任务（回到Home位置）
     * 
     * 功能：规划到SRDF文件中定义的命名关节状态
     * 
     * @param target_name 目标命名状态（定义在MoveIt配置的SRDF中）
     * @return 规划报告
     * 
     * 常用命名状态：
     * - "home" - 机器人归零姿态
     * - 其他自定义姿态（需在SRDF中定义）
     * 
     * 特点：
     * - 通常需要双臂协调（两个手臂同时规划）
     * - 使用较慢的速度/加速度（home_velocity_scaling）
     * 
     * @note 命名状态需要在MoveIt SRDF配置文件中预先定义
     */
    PlanningReport planHomeTask(const std::string& target_name = "home");

    // ========== 向后兼容接口（Deprecated） ==========
    
    /**
     * @deprecated 使用planJointSpace()代替
     * @brief 规划到目标位姿（单段轨迹）
     */
    PlanningReport planToTarget(const geometry_msgs::msg::PoseStamped& target_pose);

    /**
     * @deprecated 使用planGraspTask()代替
     * @brief 规划两阶段接近与抓取（approach + final grasp）
     */
    PlanningReport planApproachAndGrasp(const geometry_msgs::msg::PoseStamped& target_pose);

    /**
     * @deprecated 使用planHomeTask()代替
     * @brief 规划到预设命名位置（如home、pre_grasp等）
     */
    PlanningReport planToNamedTarget(const std::string& target_name);

    // ========== 结果查询接口 ==========
    
    /**
     * @brief 获取最后成功的规划轨迹
     */
    moveit::planning_interface::MoveGroupInterface::Plan getLastSuccessfulPlan() const;
    
    /**
     * @brief 获取最后成功的手臂名称
     */
    std::string getLastSuccessfulArm() const;
    
    /**
     * @brief 获取两阶段抓取的轨迹
     */
    moveit::planning_interface::MoveGroupInterface::Plan getApproachPlan() const;        // Phase 1
    moveit::planning_interface::MoveGroupInterface::Plan getFinalApproachPlan() const;   // Phase 2

private:
    // ========== 成员变量 ==========
    
    rclcpp::Node::SharedPtr node_;
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> left_arm_move_group_;
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> right_arm_move_group_;
    
    ArmSelectionMode arm_selection_mode_;
    std::string preferred_arm_;
    PlanningConfig config_;
    
    // 缓存最后成功的规划结果
    moveit::planning_interface::MoveGroupInterface::Plan last_successful_plan_;
    moveit::planning_interface::MoveGroupInterface::Plan approach_plan_;         // Phase 1
    moveit::planning_interface::MoveGroupInterface::Plan final_approach_plan_;   // Phase 2
    std::string last_successful_arm_;
    
    // 缓存目标位姿（供Phase2使用）
    geometry_msgs::msg::PoseStamped last_grasp_target_;

    // ========== SECTION 3: 内部辅助函数 (Helper Functions) ==========
    
    /**
     * @brief 提取轨迹终点的关节状态
     * @param plan 规划轨迹
     * @param move_group MoveGroup接口（用于获取RobotModel）
     * @return 轨迹终点的RobotState
     */
    moveit::core::RobotStatePtr extractEndState(
        const moveit::planning_interface::MoveGroupInterface::Plan& plan,
        const moveit::planning_interface::MoveGroupInterface& move_group
    );
    
    /**
     * @brief 从JointState消息创建RobotState
     * @param joint_state 关节状态消息
     * @param move_group MoveGroup接口（用于获取RobotModel）
     * @return 对应的RobotState
     */
    moveit::core::RobotStatePtr createRobotStateFromJoints(
        const sensor_msgs::msg::JointState::SharedPtr& joint_state,
        const moveit::planning_interface::MoveGroupInterface& move_group
    );
    
    /**
     * @brief 获取手臂规划顺序（根据arm_selection_mode决定）
     */
    std::vector<std::string> getArmPlanningOrder();
    
    /**
     * @brief 尝试单臂规划
     */
    bool attemptSingleArmPlanning(
        const std::string& arm_name,
        const geometry_msgs::msg::PoseStamped& target_pose
    );
    
    /**
     * @brief 尝试规划到命名目标
     */
    bool attemptNamedTargetPlanning(
        const std::string& arm_name,
        const std::string& target_name
    );
    
    /**
     * @brief 应用规划配置到MoveGroup
     */
    void applyPlanningConfig(
        moveit::planning_interface::MoveGroupInterface& move_group,
        bool use_home_config = false
    );
    
    /**
     * @brief 验证四元数有效性
     */
    bool isValidOrientation(const geometry_msgs::msg::Quaternion& quat);
    
    /**
     * @brief 计算预抓取位姿（沿世界坐标系z轴偏移）
     */
    geometry_msgs::msg::PoseStamped calculateApproachPose(
        const geometry_msgs::msg::PoseStamped& target_pose,
        double offset_distance
    );
    
    /**
     * @brief 添加碰撞平面到规划场景（目标位置下方）
     */
    void addCollisionPlane(
        const geometry_msgs::msg::PoseStamped& target_pose,
        moveit::planning_interface::MoveGroupInterface& move_group
    );
    
    /**
     * @brief 移除碰撞平面
     */
    void removeCollisionPlane();
    
    /**
     * @brief 字符串转ArmSelectionMode枚举
     */
    ArmSelectionMode stringToArmSelectionMode(const std::string& mode_str);
};

} // namespace g1_control

#endif // G1_MOTION_PLANNER_HPP
