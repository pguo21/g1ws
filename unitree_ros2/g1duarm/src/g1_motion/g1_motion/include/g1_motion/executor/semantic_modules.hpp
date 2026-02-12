/**
 * @file semantic_modules.hpp
 * @brief 语义模块定义
 * 
 * 对应文档 B.1-B.3:
 * - semantic_ikOptimalJoints(): IK 最优解模块
 * - semantic_pathPlanning(): 轨迹规划模块
 * - semantic_planner(): 规划器选择模块
 * 
 * @version 2.0
 * @date 2026-02-02
 * @note v2.0 - 支持对称位姿+偏移的分块解析与组合选择
 */

#pragma once

#include <vector>
#include <string>
#include <optional>
#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <moveit/robot_model_loader/robot_model_loader.h>
#include <moveit/planning_scene/planning_scene.h>
#include <g1_interfaces/msg/plan_target.hpp>
#include <g1_interfaces/msg/object_ik_sorted.hpp>
#include <g1_interfaces/msg/plan_msg.hpp>
#include <g1_interfaces/msg/action_info.hpp>

#include "ik_kinematic_functions.hpp"
#include "trajectory_holders.hpp"

namespace g1_motion {
namespace executor {

/**
 * @brief 规划器类型
 */
enum class PlannerType {
    FREE_SPACE,  // OMPL Joint Space 规划
    LINEAR       // Pilz Cartesian Space 规划
};

/**
 * @brief 规划器算法
 */
enum class PlannerAlgorithm {
    RRT_CONNECT,  // init 阶段默认
    RRT_STAR,     // evaluate 阶段默认
    PILZ_LIN      // Linear 规划
};

/**
 * @brief 规划结果
 */
struct PlanResult {
    bool success = false;
    std::string planner_name;
    double plan_time = 0.0;
    double traj_distance = 0.0;
    trajectory_msgs::msg::JointTrajectory trajectory;
    std::string error_msg;
};

/**
 * @brief Linear 规划结果对 (SEG1 + SEG2)
 * 
 * Linear 规划产生两段轨迹:
 * - SEG1: offset → target (接近目标)
 * - SEG2: target → offset (离开目标)
 */
struct LinearPlanPair {
    g1_interfaces::msg::PlanMsg seg1_result;  // offset → target
    g1_interfaces::msg::PlanMsg seg2_result;  // target → offset
    bool both_success() const { return seg1_result.success && seg2_result.success; }
};

/**
 * @brief Cartesian Approach 规划结果 (V4.0 target-first flow)
 * 
 * 使用 computeCartesianPath 从 offset→target 生成直线轨迹:
 * - q_offset: 从轨迹起点提取 (无需独立 IK 求解)
 * - seg1_trajectory: offset → target (SEG1, 接近)
 * - seg2_trajectory: target → offset (SEG2, 离开，反转 seg1)
 * - fraction: Cartesian path 完成比例 (1.0 = 100%)
 */
struct CartesianApproachResult {
    bool success = false;                                         // 整体是否成功
    std::vector<double> q_offset;                                 // 从轨迹起点提取的 offset 关节角 (7DOF)
    trajectory_msgs::msg::JointTrajectory seg1_trajectory;        // offset → target (SEG1)
    trajectory_msgs::msg::JointTrajectory seg2_trajectory;        // target → offset (SEG2)
    double fraction = 0.0;                                        // computeCartesianPath 完成比例
    double plan_time = 0.0;                                       // 规划耗时
    std::string error_msg;                                        // 错误信息
};

/**
 * @brief 单个 Grasp Combo 的 IK 结果 (用于 GraspModule 内部处理)
 * 
 * V4.0: target-first flow — 每个 combo 只有 q_target,
 * q_offset 由 planCartesianApproach 生成
 */
struct GraspComboIKResult {
    bool ik_success = false;                    // IK 是否成功
    std::string target_variant;                 // "original" or "symmetric"
    std::string offset_variant;                 // "original" or "symmetric"
    std::vector<double> q_target;               // grasp target 的关节角
    std::vector<double> q_offset;               // grasp offset 的关节角 (V4.0: 由 planCartesianApproach 填充)
    g1_interfaces::msg::IKJointsComp ik_target_comp;  // target IK 代价
    g1_interfaces::msg::IKJointsComp ik_offset_comp;  // offset IK 代价
    double total_ik_cost = 0.0;                 // target + offset IK 总代价
    
    // V4.0: Cartesian approach 距离 (从 target/offset pose 差计算)
    double approach_distance = 0.030;           // 默认 30mm
    
    // V3.0: 碰撞检测结果 (在 IK 解之后、Planning 之前进行)
    bool collision_checked = false;             // 是否已进行碰撞检测
    bool target_collision_free = false;         // target 点无碰撞
    bool offset_collision_free = false;         // offset 点无碰撞
    bool combo_collision_free = false;          // 整体无碰撞 (target + offset 都无碰撞)
    std::string collision_error_msg;            // 碰撞信息 (如: "torso_link ↔ shoulder_roll_link")
    
    // Planning 结果 (在 GraspModule 中填充)
    bool linear_plan_success = false;           // Linear Planning 是否成功 (V4.0: Cartesian path 成功)
    bool free_plan_success = false;             // Free Space Planning 是否成功
    
    // V2.9: 记录 Linear 轨迹 ID (用于清理未选中 combo 的轨迹)
    int32_t linear_seg1_traj_id = 0;            // SEG1 的 traj_id (offset→target)
    int32_t linear_seg2_traj_id = 0;            // SEG2 的 traj_id (target→offset)
};

/**
 * @brief 单个物体的所有 Grasp Combo IK 结果
 */
struct ObjectGraspCombosResult {
    g1_interfaces::msg::ObjectInfo object_info;
    g1_interfaces::msg::ActionInfo action_info;
    std::string arm;
    std::string stage;
    
    // 所有有效的 Grasp Combos (最多 4 个)
    std::vector<GraspComboIKResult> combos;
    
    // V3.5: Place Combo 的 IK 结果 (与 grasp combo 相同结构)
    // Place 也有 original/symmetric 两种组合
    // 选用与 grasp 相同的 GraspComboIKResult 结构 (字段含义类推)
    std::vector<GraspComboIKResult> place_combos;
    
    // Place 部分的 IK 结果 - 选中的最优 combo (仅在需要时使用)
    bool place_ik_success = false;
    std::string place_target_variant;               // V3.5: "original" or "symmetric"
    std::string place_offset_variant;               // V3.5: "original" or "symmetric"
    std::vector<double> q_place_target;
    std::vector<double> q_place_offset;
    g1_interfaces::msg::IKJointsComp ik_place_target_comp;
    g1_interfaces::msg::IKJointsComp ik_place_offset_comp;
    double place_total_cost = 0.0;
    std::string error_msg;
};

/**
 * @class SemanticIKOptimal
 * @brief IK 最优解模块 (v2.0 - 支持对称位姿组合选择)
 * 
 * 对应文档 B.1 semantic_ikOptimalJoints()
 * 
 * 算法流程:
 * 1. 解析 plan_target[] 分块数组，按 pose_type/action_type/pose_variant 分类
 * 2. 对每个 object_id，尝试 4 种 Grasp 组合 (target_orig/sym × offset_orig/sym)
 * 3. 选择 cost 最小的 Grasp 组合
 * 4. V3.5: 计算 Place 的 IK (支持对称，2 种组合: orig-orig, sym-sym)
 * 5. sort_cost = grasp_total_cost + place_total_cost
 * 6. 按 sort_cost 升序排列返回
 */
class SemanticIKOptimal {
public:
    explicit SemanticIKOptimal(
        rclcpp::Node::SharedPtr node,
        TrajectoryHolderManager& holder_manager
    );
    
    /**
     * @brief 对所有目标进行 IK 求解与排序 (v2.0)
     * 
     * 输入格式 (分块数组):
     * plan_targets = [
     *   grasp_target_orig, grasp_target_sym,  // 每个物体 2 个
     *   grasp_offset_orig, grasp_offset_sym,  // 每个物体 2 个
     *   place_target,                         // 每个物体 1 个
     *   place_offset                          // 每个物体 1 个
     * ]
     * 
     * @param plan_targets 分块目标列表
     * @param action_info 动作信息
     * @param action_type "grasp" / "place"
     * @param stage "init" / "evaluate" / "execute"
     * @param arm "left" / "right"
     * @param q_current 当前关节角
     * @return IK 排序结果
     */
    std::vector<g1_interfaces::msg::ObjectIKSorted> solve(
        const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
        const g1_interfaces::msg::ActionInfo& action_info,
        const std::string& action_type,
        const std::string& stage,
        const std::string& arm,
        const std::vector<double>& q_current,
        const std::map<int32_t, std::vector<double>>& grasp_offset_map = {}  // V3.7: per-object q_grasp_offset for PLACE IK seed
    );
    
    /**
     * @brief 对所有 Grasp 组合进行 IK 求解 (不做选择)
     * 
     * V4.0: target-first flow
     * 返回每个物体的 Top-N target IK 候选解，供 GraspModule 用 planCartesianApproach 验证
     * 
     * @param plan_targets 分块目标列表 (只包含 grasp 相关的点)
     * @param action_info 动作信息
     * @param stage "init" / "evaluate"
     * @param arm "left" / "right"
     * @param q_current 当前关节角
     * @param ik_solve_mode "full" (Top-N from 40 seeds) / "simple" (1 from q_current seed)
     * @return 每个物体的 Grasp Target IK 候选结果
     */
    std::vector<ObjectGraspCombosResult> solveAllGraspCombos(
        const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
        const g1_interfaces::msg::ActionInfo& action_info,
        const std::string& stage,
        const std::string& arm,
        const std::vector<double>& q_current,
        const std::string& ik_solve_mode = "full"
    );

    /**
     * @brief 检查关节配置是否无碰撞 (V3.0)
     * 
     * 使用 PlanningScene 进行碰撞检测
     * 
     * @param arm "left" / "right"
     * @param joint_positions 7DOF 关节角
     * @param collision_pair 输出碰撞链接对 (可选)
     * @return true 如果无碰撞
     */
    bool checkCollisionFree(
        const std::string& arm,
        const std::vector<double>& joint_positions,
        std::string* collision_pair = nullptr
    );

    /**
     * @brief V4.0: 对所有 Place 组合进行 target-first IK 求解
     * 
     * 与 solveAllGraspCombos 对称，用于 PlaceModule::init()
     * - 只收集 place TARGET poses
     * - 用 solveTopNIK / solveSimpleIK 求解
     * - approach_distance 从 place_h_offset_distance 读取
     * - IK seed 使用 grasp_offset_map (BOTH mode) 或 q_current
     * 
     * @param plan_targets 分块目标列表 (只处理 place 类型)
     * @param action_info 动作信息
     * @param stage "init" / "evaluate"
     * @param arm "LEFT" / "RIGHT"
     * @param q_current 当前关节角 (用于 standalone PLACE 模式的 IK seed)
     * @param ik_solve_mode "full" / "simple"
     * @param grasp_offset_map per-object q_grasp_offset (BOTH 模式下作为 IK seed)
     * @return 每个物体的 Place Target IK 候选结果 (复用 ObjectGraspCombosResult 结构)
     */
    std::vector<ObjectGraspCombosResult> solveAllPlaceCombos(
        const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
        const g1_interfaces::msg::ActionInfo& action_info,
        const std::string& stage,
        const std::string& arm,
        const std::vector<double>& q_current,
        const std::string& ik_solve_mode = "full",
        const std::map<int32_t, std::vector<double>>& grasp_offset_map = {},
        const std::map<int32_t, std::string>& grasp_selected_variants = {}  // V4.1: grasp选中的variant("original"/"symmetric")
    );

private:
    rclcpp::Node::SharedPtr node_;
    TrajectoryHolderManager& holder_manager_;
    
    // V4.1: CSV output directory for IK seed results
    std::string csv_output_dir_;
    
    // MoveIt RobotModel (共享给 IKKinematicFunctions)
    std::shared_ptr<robot_model_loader::RobotModelLoader> robot_model_loader_;
    moveit::core::RobotModelConstPtr robot_model_;
    
    // V3.0: PlanningScene for collision checking
    std::shared_ptr<planning_scene::PlanningScene> planning_scene_;
    moveit::core::RobotStatePtr robot_state_;

    std::unique_ptr<IKKinematicFunctions> ik_left_;
    std::unique_ptr<IKKinematicFunctions> ik_right_;
};

/**
 * @class SemanticPlanner
 * @brief 规划器选择模块
 * 
 * 对应文档 B.3 semantic_planner()
 */
class SemanticPlanner {
public:
    explicit SemanticPlanner(rclcpp::Node::SharedPtr node);
    
    /**
     * @brief 规划单臂轨迹
     * 
     * @param planner_type FREE_SPACE / LINEAR
     * @param algorithm 规划算法
     * @param arm "LEFT" / "RIGHT"
     * @param q_init 起始关节角 (7DOF)
     * @param q_final 目标关节角 (7DOF)
     * @return 规划结果 (7DOF 轨迹)
     */
    PlanResult plan(
        PlannerType planner_type,
        PlannerAlgorithm algorithm,
        const std::string& arm,
        const std::vector<double>& q_init,
        const std::vector<double>& q_final
    );
    
    /**
     * @brief 规划双臂轨迹 (14DOF)
     * 
     * 使用 dual_arm MoveGroup 同时规划左右臂
     * 
     * @param planner_type FREE_SPACE / LINEAR
     * @param algorithm 规划算法
     * @param q_init_left 左臂起始关节角 (7DOF)
     * @param q_final_left 左臂目标关节角 (7DOF)
     * @param q_init_right 右臂起始关节角 (7DOF)
     * @param q_final_right 右臂目标关节角 (7DOF)
     * @return 规划结果 (14DOF 轨迹，joint_names 包含左右臂所有关节)
     */
    PlanResult planDualArm(
        PlannerType planner_type,
        PlannerAlgorithm algorithm,
        const std::vector<double>& q_init_left,
        const std::vector<double>& q_final_left,
        const std::vector<double>& q_init_right,
        const std::vector<double>& q_final_right
    );
    
    /**
     * @brief 计算轨迹距离
     * 
     * 对应文档 traj_INFO_Evaluator()
     */
    double computeTrajectoryDistance(
        const trajectory_msgs::msg::JointTrajectory& trajectory
    );

    /**
     * @brief V4.0 Cartesian Approach: 用 computeCartesianPath 生成 offset↔target 直线轨迹
     * 
     * 算法流程:
     * 1. FK: q_target → TCP_target pose
     * 2. 沿 TCP Z 轴反向偏移 approach_distance → TCP_offset pose
     * 3. 设置 start state = 用 IK 近似 TCP_offset 的关节角 (从轨迹中获取)
     * 4. computeCartesianPath(TCP_offset → TCP_target) → 笛卡尔直线轨迹
     * 5. 提取 q_offset = 轨迹起点, SEG1 = 轨迹, SEG2 = 反转轨迹
     * 
     * @param arm "LEFT" / "RIGHT"
     * @param q_target target 点关节角 (7DOF, 由 solveOneIK 得到)
     * @param approach_distance 接近距离 (m), 通常 = grasp_offset 与 target 的 z 差 (~0.030m)
     * @param eef_step Cartesian path 步长 (m), 默认 0.005
     * @return CartesianApproachResult 包含 q_offset + SEG1/SEG2 轨迹
     */
    CartesianApproachResult planCartesianApproach(
        const std::string& arm,
        const std::vector<double>& q_target,
        double approach_distance,
        double eef_step = 0.005
    );

private:
    rclcpp::Node::SharedPtr node_;
    
    // MoveGroupInterfaces
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> left_arm_group_;
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> right_arm_group_;
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> dual_arm_group_;
    
    std::string getPlannerPluginName(PlannerAlgorithm algorithm);
    std::string getPlannerPipelineName(PlannerAlgorithm algorithm);
};

/**
 * @class SemanticPathPlanning
 * @brief 轨迹规划模块
 * 
 * 对应文档 B.2 semantic_pathPlanning()
 * 
 * Init 阶段流程:
 * 1. Pilz Linear: offset → target → offset (存入 linearTrajHolder)
 * 2. Quick FreeSpace: current → offset (存入 initTempTrajHolder，验证后清除)
 * 3. Quick FreeSpace: grasp_offset → place_offset (存入 initTempTrajHolder，验证后清除)
 * 
 * Evaluate 阶段流程:
 * 1. RRT* FreeSpace: current → offset (存入 freeTrajHolder/execTrajHolder)
 */
class SemanticPathPlanning {
public:
    explicit SemanticPathPlanning(
        rclcpp::Node::SharedPtr node,
        TrajectoryHolderManager& holder_manager
    );
    
    /**
     * @brief Quick Planning 验证 (Free Space, 存入 initTempTrajHolder)
     * 
     * 用于 Init 阶段验证路径可行性，计算后导出并清除
     * 
     * @param store_to_temp 是否存入临时 Holder (默认 true)
     * @return PlanMsg 包含规划结果和统计信息
     */
    g1_interfaces::msg::PlanMsg quickPlanningValidate(
        const std::string& action_type,
        const std::string& arm,
        const std::string& stage,
        const std::vector<double>& q_start,
        const std::vector<double>& q_end,
        const g1_interfaces::msg::ObjectInfo& object_info,
        const g1_interfaces::msg::ActionInfo& action_info,
        const std::string& segment_name,  // "current_to_grasp_offset" / "grasp_to_place_offset"
        PlannerAlgorithm algorithm = PlannerAlgorithm::RRT_CONNECT
    );
    
    /**
     * @brief Linear Planning (offset → target → offset)
     * 
     * 用于 Init 阶段规划 Pilz Linear 轨迹，分别存储两段:
     * - SEG1: offset → target (存入 linearTrajHolder)
     * - SEG2: target → offset (存入 linearTrajHolder)
     * 
     * @return LinearPlanPair 包含两段规划结果
     */
    LinearPlanPair linearPlanningOngoing(
        const std::string& action_type,
        const std::string& arm,
        const std::string& stage,
        const std::vector<double>& q_offset,
        const std::vector<double>& q_target,
        const g1_interfaces::msg::ObjectInfo& object_info,
        const g1_interfaces::msg::ActionInfo& action_info,
        const std::string& segment_name  // "grasp_ongoing" / "place_ongoing"
    );
    
    /**
     * @brief V4.0 Cartesian Approach Planning (替代 linearPlanningOngoing)
     * 
     * 流程:
     * 1. planCartesianApproach(arm, q_target, approach_distance) → SEG1/SEG2 + q_offset
     * 2. 将 SEG1/SEG2 存入 linearTrajHolder
     * 3. 返回 LinearPlanPair (与 linearPlanningOngoing 相同的返回格式)
     * 
     * @param[out] q_offset_out 从 Cartesian path 起点提取的 offset 关节角
     * @return LinearPlanPair 包含两段规划结果 (SEG1: offset→target, SEG2: target→offset)
     */
    LinearPlanPair cartesianApproachOngoing(
        const std::string& action_type,
        const std::string& arm,
        const std::string& stage,
        const std::vector<double>& q_target,
        double approach_distance,
        const g1_interfaces::msg::ObjectInfo& object_info,
        const g1_interfaces::msg::ActionInfo& action_info,
        const std::string& segment_name,
        std::vector<double>& q_offset_out
    );
    
    /**
     * @brief stagePre 规划 (到 offset 点) - Evaluate 阶段用
     * 
     * 对应文档 B.2.1
     * @param arm_num "single" 存入 oneArmExecTrajHolder, "multi" 存入 multiArmExecTrajHolder
     */
    g1_interfaces::msg::PlanMsg stagePre(
        const std::string& action_type,
        const std::string& arm,
        const std::string& stage,
        const std::vector<double>& q_start,
        const std::vector<double>& q_offset,
        const g1_interfaces::msg::ObjectInfo& object_info,
        const g1_interfaces::msg::ActionInfo& action_info,
        const std::string& arm_num = "single",
        PlannerAlgorithm algorithm = PlannerAlgorithm::RRT_CONNECT
    );
    
    /**
     * @brief init 阶段完整规划 (新逻辑)
     * 
     * 流程:
     * 1. Linear: offset → target → offset (存入 linearTrajHolder)
     * 2. Quick: current → offset (存入 initTempTrajHolder)
     * 
     * @note 不再存储 Free Space 轨迹到永久 Holder
     */
    std::vector<g1_interfaces::msg::PlanMsg> planInit(
        const std::string& action_type,  // "GRASP" / "PLACE"
        const std::string& arm,
        const std::string& stage,
        const std::vector<double>& q_start,
        const std::vector<double>& q_offset,
        const std::vector<double>& q_target,
        const g1_interfaces::msg::ObjectInfo& object_info,
        const g1_interfaces::msg::ActionInfo& action_info
    );
    
    /**
     * @brief evaluate 阶段完整规划
     * 
     * 流程:
     * 1. RRT*: current → offset
     *    - arm_num="single": 存入 oneArmExecTrajHolder
     *    - arm_num="multi": 存入 multiArmExecTrajHolder
     * 
     * @note Linear 轨迹从 Init 阶段的 linearTrajHolder 获取
     * @param arm_num 执行模式 ("single" / "multi")
     * @param target_variant 目标点 variant ("original" / "symmetric")
     * @param offset_variant 偏移点 variant ("original" / "symmetric")
     */
    std::vector<g1_interfaces::msg::PlanMsg> planEvaluate(
        const std::string& action_type,
        const std::string& arm,
        const std::string& stage,
        const std::vector<double>& q_start,
        const std::vector<double>& q_offset,
        const std::vector<double>& q_target,
        const g1_interfaces::msg::ObjectInfo& object_info,
        const g1_interfaces::msg::ActionInfo& action_info,
        const std::string& arm_num = "single",
        const std::string& target_variant = "",
        const std::string& offset_variant = ""
    );
    
    /**
     * @brief evaluate 阶段双臂 14DOF 规划 (V2.4 arm_num=multi)
     * 
     * 同时规划两个物体的轨迹，生成 14DOF 融合轨迹
     * 
     * @param q_start_left 左臂当前关节角 (7DOF)
     * @param q_offset_left 左臂物体 offset 关节角 (7DOF)
     * @param q_target_left 左臂物体 target 关节角 (7DOF)
     * @param object_info_left 左臂物体信息
     * @param q_start_right 右臂当前关节角 (7DOF)
     * @param q_offset_right 右臂物体 offset 关节角 (7DOF)
     * @param q_target_right 右臂物体 target 关节角 (7DOF)
     * @param object_info_right 右臂物体信息
     * @param action_info 动作信息
     * @param action_type "GRASP" / "PLACE"
     * @param stage "evaluate"
     * @return PlanMsg 列表 (14DOF 轨迹)
     */
    std::vector<g1_interfaces::msg::PlanMsg> planEvaluateDualArm(
        const std::string& action_type,
        const std::string& stage,
        const std::vector<double>& q_start_left,
        const std::vector<double>& q_offset_left,
        const std::vector<double>& q_target_left,
        const g1_interfaces::msg::ObjectInfo& object_info_left,
        const std::vector<double>& q_start_right,
        const std::vector<double>& q_offset_right,
        const std::vector<double>& q_target_right,
        const g1_interfaces::msg::ObjectInfo& object_info_right,
        const g1_interfaces::msg::ActionInfo& action_info
    );

private:
    rclcpp::Node::SharedPtr node_;
    TrajectoryHolderManager& holder_manager_;
    std::unique_ptr<SemanticPlanner> planner_;
    
    /**
     * @brief 创建 PlanMsg
     */
    g1_interfaces::msg::PlanMsg createPlanMsg(
        bool success,
        const g1_interfaces::msg::ObjectInfo& object_info,
        const g1_interfaces::msg::ActionInfo& action_info,
        const std::string& action_type,
        const std::string& stage,
        const std::string& arm,
        const PlanResult& result,
        int32_t traj_id
    );
    
    /**
     * @brief 将 JointTrajectory 转换为 TrajData
     */
    g1_interfaces::msg::TrajData convertToTrajData(
        const trajectory_msgs::msg::JointTrajectory& trajectory
    );
};

}  // namespace executor
}  // namespace g1_motion
