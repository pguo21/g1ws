/**
 * @file g1_motion_executor.hpp
 * @brief G1 Motion Executor 节点 (底层-轨迹规划层)
 * 
 * 对应文档 底层-轨迹规划层g1_motion_executor.md V2.4
 * 
 * Action Servers (Task -> Executor):
 * - /plan_motion_action (PlanMotion) - 规划请求
 * - /execution_motion_action (ExecutionMotion) - 执行请求
 * 
 * Action Clients (Executor -> Controlros):
 * - /left_arm_controller/execute (LeftArm)
 * - /right_arm_controller/execute (RightArm)
 * - /dual_arm_controller/execute (DualArm)
 * 
 * V2.4 更新 (2026-02-03):
 * - ExecutionMotion 语义: 基于 arm_num 而非 LEFT/RIGHT
 *   - arm_num="single": type_a 有值, type_b 为空
 *   - arm_num="multi": type_a + type_b 都有值 (14DOF 融合)
 * 
 * @version 2.4
 * @date 2026-02-03
 */

#pragma once

#include <vector>
#include <string>
#include <memory>
#include <atomic>
#include <mutex>
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>

// ROS2 Messages
#include <sensor_msgs/msg/joint_state.hpp>
#include <std_msgs/msg/string.hpp>
#include <std_srvs/srv/set_bool.hpp>

// G1 Interfaces - Messages
#include <g1_interfaces/msg/plan_target.hpp>
#include <g1_interfaces/msg/plan_msg.hpp>
#include <g1_interfaces/msg/plan_status.hpp>
#include <g1_interfaces/msg/plan_one_info.hpp>
#include <g1_interfaces/msg/object_ik_sorted.hpp>
#include <g1_interfaces/msg/object_info.hpp>
#include <g1_interfaces/msg/action_info.hpp>
#include <g1_interfaces/msg/action_comp.hpp>
#include <g1_interfaces/msg/traj_data.hpp>
#include <g1_interfaces/msg/execute_status.hpp>
#include <g1_interfaces/msg/execute_msg.hpp>
#include <g1_interfaces/msg/arm_states.hpp>

// G1 Interfaces - Actions (文档定义接口)
#include <g1_interfaces/action/plan_motion.hpp>
#include <g1_interfaces/action/execution_motion.hpp>
#include <g1_interfaces/action/left_arm.hpp>
#include <g1_interfaces/action/right_arm.hpp>
#include <g1_interfaces/action/dual_arm.hpp>

// Local modules
#include "semantic_modules.hpp"
#include "trajectory_holders.hpp"
#include "grasp_module.hpp"
#include "place_module.hpp"

namespace g1_motion {
namespace executor {

// ============================================================================
// Type aliases - Action Servers (Task -> Executor)
// ============================================================================
using PlanMotionAction = g1_interfaces::action::PlanMotion;
using ExecutionMotionAction = g1_interfaces::action::ExecutionMotion;
using GoalHandlePlanMotion = rclcpp_action::ServerGoalHandle<PlanMotionAction>;
using GoalHandleExecutionMotion = rclcpp_action::ServerGoalHandle<ExecutionMotionAction>;

// ============================================================================
// Type aliases - Action Clients (Executor -> Controlros)
// ============================================================================
using LeftArmAction = g1_interfaces::action::LeftArm;
using RightArmAction = g1_interfaces::action::RightArm;
using DualArmAction = g1_interfaces::action::DualArm;
using GoalHandleLeftArm = rclcpp_action::ClientGoalHandle<LeftArmAction>;
using GoalHandleRightArm = rclcpp_action::ClientGoalHandle<RightArmAction>;
using GoalHandleDualArm = rclcpp_action::ClientGoalHandle<DualArmAction>;

using SetBool = std_srvs::srv::SetBool;

/**
 * @brief Executor 状态
 */
enum class ExecutorState {
    IDLE,           // 空闲
    IK_SOLVING,     // IK 求解中
    INIT_PLANNING,  // Init 规划中
    EVAL_PLANNING,  // Evaluate 规划中
    EXECUTING,      // 执行中
    FINISHED,       // 完成
    ERROR           // 错误
};

/**
 * @brief 执行阶段枚举 (V2.3)
 */
enum class ExecutionPhase {
    PHASE_IDLE = 0,
    PHASE_1_GRASP_APPROACH = 1,
    PHASE_2_GRIPPER_CLOSE = 2,
    PHASE_3_RETREAT_AND_APPROACH = 3,
    PHASE_4_GRIPPER_OPEN = 4,
    PHASE_5_PLACE_RETREAT = 5,
    PHASE_COMPLETE = 6
};

/**
 * @class G1MotionExecutor
 * @brief G1 Motion Executor 节点
 * 
 * 实现文档定义的完整处理流程:
 * 1. PlanMotion Action: 接收规划请求，执行 IK 求解和轨迹规划
 * 2. ExecutionMotion Action: 接收执行请求，调用 Controlros 执行轨迹
 */
class G1MotionExecutor : public rclcpp::Node {
public:
    explicit G1MotionExecutor(const rclcpp::NodeOptions& options = rclcpp::NodeOptions());
    ~G1MotionExecutor() override;
    
    /**
     * @brief 初始化节点
     */
    bool initialize();
    
    /**
     * @brief 获取当前状态
     */
    ExecutorState getState() const { return state_; }

private:
    // ========================================================================
    // 状态与配置
    // ========================================================================
    std::atomic<ExecutorState> state_{ExecutorState::IDLE};
    uint32_t op_id_counter_ = 0;
    int32_t last_stage_id_ = -1;
    
    // Parameters
    std::string left_arm_group_;
    std::string right_arm_group_;
    double ik_timeout_;
    int ik_attempts_;
    double planning_time_;
    std::string ik_solve_mode_ = "full";  // V4.0: "full" (solveOneIK, Top-N) or "simple" (TRAC-IK direct)
    
    // Config parameters (loaded from g1_motion_executor.yaml)
    // -- timeouts --
    int cfg_action_server_wait_timeout_ = 5;
    int cfg_action_goal_send_timeout_ = 30;
    int cfg_action_result_wait_timeout_ = 300;
    int cfg_gripper_service_timeout_ = 10;
    int cfg_joint_state_wait_timeout_ = 10;
    // -- retry --
    int cfg_max_retry_count_ = 3;
    // -- smoothing --
    double cfg_jump_threshold_ = 0.08;
    double cfg_max_velocity_ = 0.5;
    int cfg_min_interp_points_ = 5;
    double cfg_hold_time_ = 1.0;
    // -- validation --
    double cfg_place_thresh_exact_deg_ = 0.5;
    double cfg_place_thresh_tolerable_deg_ = 3.0;
    // -- output --
    std::string cfg_csv_dir_;
    
    void LoadExecutorConfig();
    void declareParameters();
    void loadParameters();
    
    // ========================================================================
    // Holders & Modules (文档 C.1/C.2)
    // ========================================================================
    std::unique_ptr<TrajectoryHolderManager> holder_manager_;
    std::unique_ptr<GraspModule> grasp_module_;
    std::unique_ptr<PlaceModule> place_module_;
    
    // ========================================================================
    // 关节状态
    // ========================================================================
    std::vector<double> q_current_left_;
    std::vector<double> q_current_right_;
    std::mutex joint_state_mutex_;
    
    g1_interfaces::msg::ArmStates current_arm_states_;
    std::mutex arm_states_mutex_;
    
    // ========================================================================
    // Action Servers (Task -> Executor)
    // ========================================================================
    rclcpp_action::Server<PlanMotionAction>::SharedPtr plan_motion_server_;
    rclcpp_action::Server<ExecutionMotionAction>::SharedPtr execution_motion_server_;
    
    // ========================================================================
    // Action Clients (Executor -> Controlros)
    // ========================================================================
    rclcpp_action::Client<LeftArmAction>::SharedPtr left_arm_client_;
    rclcpp_action::Client<RightArmAction>::SharedPtr right_arm_client_;
    rclcpp_action::Client<DualArmAction>::SharedPtr dual_arm_client_;
    
    // ========================================================================
    // Publishers & Subscribers
    // ========================================================================
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pub_executor_status_;
    rclcpp::Subscription<sensor_msgs::msg::JointState>::SharedPtr sub_joint_state_;
    rclcpp::Subscription<g1_interfaces::msg::ArmStates>::SharedPtr sub_arm_states_;
    
    // Debug Topic Publishers (文档 2.9.4)
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr debug_init_pub_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr debug_eval_pub_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr debug_exec_pub_;
    
    // ========================================================================
    // Service Clients
    // ========================================================================
    rclcpp::Client<SetBool>::SharedPtr gripper_service_client_;
    
    // traj_execute_Holder (V2.3)
    std::vector<TrajHolderEntry> traj_execute_holder_;
    
    // ========================================================================
    // PlanMotion Action Callbacks (文档 1.1)
    // ========================================================================
    rclcpp_action::GoalResponse handlePlanMotionGoal(
        const rclcpp_action::GoalUUID& uuid,
        std::shared_ptr<const PlanMotionAction::Goal> goal);
    
    rclcpp_action::CancelResponse handlePlanMotionCancel(
        const std::shared_ptr<GoalHandlePlanMotion> goal_handle);
    
    void handlePlanMotionAccepted(
        const std::shared_ptr<GoalHandlePlanMotion> goal_handle);
    
    void executePlanMotion(
        const std::shared_ptr<GoalHandlePlanMotion> goal_handle);
    
    // ========================================================================
    // ExecutionMotion Action Callbacks (文档 1.2)
    // ========================================================================
    rclcpp_action::GoalResponse handleExecutionMotionGoal(
        const rclcpp_action::GoalUUID& uuid,
        std::shared_ptr<const ExecutionMotionAction::Goal> goal);
    
    rclcpp_action::CancelResponse handleExecutionMotionCancel(
        const std::shared_ptr<GoalHandleExecutionMotion> goal_handle);
    
    void handleExecutionMotionAccepted(
        const std::shared_ptr<GoalHandleExecutionMotion> goal_handle);
    
    void executeExecutionMotion(
        const std::shared_ptr<GoalHandleExecutionMotion> goal_handle);
    
    // ========================================================================
    // Subscriber Callbacks
    // ========================================================================
    void jointStateCallback(const sensor_msgs::msg::JointState::SharedPtr msg);
    void armStatesCallback(const g1_interfaces::msg::ArmStates::SharedPtr msg);
    
    // ========================================================================
    // Processing Functions
    // ========================================================================
    
    /**
     * @brief 处理 INIT 阶段
     * @param arm_num 执行模式 ("single" / "multi")
     * @note multi 模式下 IK 按顺序求解，不能并行
     */
    std::pair<std::vector<g1_interfaces::msg::ObjectIKSorted>,
              std::vector<g1_interfaces::msg::PlanMsg>>
    processInitStage(
        const g1_interfaces::msg::ActionInfo& action_info,
        const g1_interfaces::msg::ActionComp& action_comp,
        const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
        const std::string& arm_num,
        const std::shared_ptr<GoalHandlePlanMotion> goal_handle);
    
    /**
     * @brief 解析 14DOF 双臂轨迹 (从 multiArmExecTrajHolder 检索)
     * @param stage_id 阶段 ID
     * @param object_id_left 左臂物体 ID (type_a)
     * @return 解析到的轨迹段数 (预期为 6)
     */
    int parseDualArmTrajectories(int32_t stage_id, int32_t object_id_left);
    
    /**
     * @brief 处理 EVALUATE 阶段
     * @param arm_num 执行模式 ("single" / "multi")
     */
    std::pair<std::vector<g1_interfaces::msg::PlanMsg>,
              std::vector<g1_interfaces::msg::PlanOneInfo>>
    processEvaluateStage(
        const g1_interfaces::msg::ActionInfo& action_info,
        const g1_interfaces::msg::ActionComp& action_comp,
        const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
        const std::string& arm_num,
        const std::shared_ptr<GoalHandlePlanMotion> goal_handle);
    
    /**
     * @brief 发送 LeftArm/RightArm/DualArm Action Goal
     */
    g1_interfaces::msg::ExecuteStatus sendLeftArmGoal(
        const g1_interfaces::msg::ActionInfo& action_info,
        const g1_interfaces::msg::ActionComp& action_comp,
        const g1_interfaces::msg::TrajData& traj_data);
    
    g1_interfaces::msg::ExecuteStatus sendRightArmGoal(
        const g1_interfaces::msg::ActionInfo& action_info,
        const g1_interfaces::msg::ActionComp& action_comp,
        const g1_interfaces::msg::TrajData& traj_data);
    
    /**
     * @brief 发送 DualArm Action Goal (V2.4: 14DOF 融合轨迹)
     * @param action_info_a 物体 A (type_a) 的信息
     * @param action_info_b 物体 B (type_b) 的信息
     * @param action_comp 动作组件
     * @param traj_data 14DOF 融合轨迹 (joints 0-6 左臂, 7-13 右臂)
     * @return 双臂整体执行状态
     */
    g1_interfaces::msg::ExecuteStatus sendDualArmGoal(
        const g1_interfaces::msg::ActionInfo& action_info_a,
        const g1_interfaces::msg::ActionInfo& action_info_b,
        const g1_interfaces::msg::ActionComp& action_comp,
        const g1_interfaces::msg::TrajData& traj_data);
    
    /**
     * @brief 调用 Gripper 服务
     */
    bool callGripperService(const std::string& arm, bool open);
    
    // ========================================================================
    // 5阶段执行函数 (文档 2. ExecutionMotionAction)
    // ========================================================================
    
    /**
     * @brief 分解轨迹为可执行段 (文档 traj_segmentParser)
     * 将 traj_Holder 分解为 traj_execute_Holder[]
     * @return 成功分解的段数
     */
    int trajSegmentParser(const g1_interfaces::msg::PlanOneInfo& plan_info);
    
    /**
     * @brief 从 oneArmExecTrajHolder 或 multiArmExecTrajHolder 中查找轨迹
     * 优先从 oneArmExecTrajHolder 查找，如果找不到再从 multiArmExecTrajHolder 查找
     */
    std::optional<TrajHolderEntry> findExecTrajByTrajId(int32_t traj_id);
    
    /**
     * @brief 从 oneArmExecTrajHolder 或 multiArmExecTrajHolder 中按条件查找轨迹
     */
    std::optional<TrajHolderEntry> findExecTraj(
        int32_t stage_id, int32_t object_id, const std::string& action_type);
    
    /**
     * @brief 按 action_type 和 segment_type 查找轨迹 (用于查找 LINEAR SEG1/SEG2)
     * 
     * 因为 planEvaluate 将 SEG1 和 SEG2 作为独立条目存储，都使用相同的 action_type
     * (如 "GRASP_LINEAR")，需要用 segment_type 来区分：
     *   - segment_type = 1: LINEAR_SEG1 (offset → target)
     *   - segment_type = 2: LINEAR_SEG2 (target → offset)
     */
    std::optional<TrajHolderEntry> findExecTrajBySegmentType(
        int32_t object_id, const std::string& action_type, int32_t segment_type);
    
    /**
     * @brief 从 oneArmExecTrajHolder 和 multiArmExecTrajHolder 中删除轨迹
     */
    void eraseExecTrajByTrajId(int32_t traj_id);
    
    /**
     * @brief 清空所有 exec holder 的指定 stage
     */
    void clearExecHolderStage(int32_t stage_id);
    
    /**
     * @brief 执行5阶段单臂流程 (文档 2. ExecutionMotionAction)
     */
    g1_interfaces::msg::ExecuteMsg executeSingleArmPhases(
        const std::string& arm,
        const g1_interfaces::msg::PlanOneInfo& plan_info,
        const std::shared_ptr<GoalHandleExecutionMotion> goal_handle);
    
    /**
     * @brief 执行5阶段双臂流程 (文档 2. ExecutionMotionAction)
     */
    std::pair<g1_interfaces::msg::ExecuteMsg, g1_interfaces::msg::ExecuteMsg>
    executeDualArmPhases(
        const g1_interfaces::msg::PlanOneInfo& plan_info_a,
        const g1_interfaces::msg::PlanOneInfo& plan_info_b,
        const std::shared_ptr<GoalHandleExecutionMotion> goal_handle);
    
    /**
     * @brief 发送轨迹并处理重试 (文档 2. 错误处理流程)
     */
    g1_interfaces::msg::ExecuteStatus sendTrajWithRetry(
        const std::string& arm,
        const g1_interfaces::msg::ActionInfo& action_info,
        const g1_interfaces::msg::ActionComp& action_comp,
        const g1_interfaces::msg::TrajData& traj_data);
    
    /**
     * @brief 融合多段轨迹
     */
    g1_interfaces::msg::TrajData mergeTrajSegments(
        const std::vector<size_t>& segment_indices);
    
    /**
     * @brief 从指定 holder 融合多段轨迹
     */
    g1_interfaces::msg::TrajData mergeTrajSegmentsFromHolder(
        const std::vector<size_t>& segment_indices,
        const std::vector<TrajHolderEntry>& holder);
    
    /**
     * @brief V3.2: 检测轨迹跳变并进行平滑处理
     * @param traj 原始轨迹
     * @return 平滑后的轨迹
     */
    g1_interfaces::msg::TrajData smoothTrajectoryJumps(
        const g1_interfaces::msg::TrajData& traj);
    
    /**
     * @brief 发送双臂轨迹并处理重试 (V2.4: 14DOF 融合轨迹)
     * @param action_info_a 物体 A (type_a) 的信息
     * @param action_info_b 物体 B (type_b) 的信息
     * @param action_comp 动作组件
     * @param traj_data 14DOF 融合轨迹
     */
    g1_interfaces::msg::ExecuteStatus sendDualArmGoalWithRetry(
        const g1_interfaces::msg::ActionInfo& action_info_a,
        const g1_interfaces::msg::ActionInfo& action_info_b,
        const g1_interfaces::msg::ActionComp& action_comp,
        const g1_interfaces::msg::TrajData& traj_data);
    
    // ========================================================================
    // Utility Functions
    // ========================================================================
    
    /**
     * @brief 验证 PlanOneInfo 是否有效 (非空)
     * @param info 待验证的 PlanOneInfo
     * @return true 如果 traj_id != 0 且 object_id != 0
     */
    static bool isValidPlanInfo(const g1_interfaces::msg::PlanOneInfo& info);
    
    /**
     * @brief 等待 joint_states 数据
     * @param arm 手臂标识 ("LEFT", "RIGHT", "DUAL")
     * @param timeout_sec 超时时间 (秒)
     * @return true 如果收到有效数据
     */
    bool waitForJointStates(const std::string& arm, int timeout_sec = 10);
    
    std::vector<double> getCurrentJoints(const std::string& arm);
    std::string stateToString(ExecutorState state);
    std::string phaseToString(ExecutionPhase phase);
    void setState(ExecutorState state);
    uint32_t generateOpId() { return ++op_id_counter_; }
    void ensureStage(int32_t stage_id);
    
    /**
     * @brief 计算两组关节角的最大差异 (弧度)
     * @param q1 关节角组1
     * @param q2 关节角组2
     * @return 最大差异 (弧度), 如果维度不匹配返回无穷大
     */
    static double computeJointMaxDiff(
        const std::vector<double>& q1, 
        const std::vector<double>& q2);
    
    /**
     * @brief 获取 GRASP 完成后的预期关节位置 (从 INIT 阶段的 IK 结果)
     * 
     * 对于每个物体，返回其 GRASP 完成后应该到达的位置 (q_offset)
     * 这个位置在 INIT 阶段通过 IK 求解得到
     * 
     * @param object_id 物体 ID
     * @param arm 手臂 ("LEFT" / "RIGHT")
     * @return 预期的 q_offset (7DOF)，如果找不到返回空
     */
    std::optional<std::vector<double>> getGraspExpectedQFinal(
        int32_t object_id,
        const std::string& arm);
    
    /**
     * @brief PLACE 规划前的位置验证策略
     * 
     * 比较当前 q_current 与 GRASP 预期结束位置 q_expected:
     * - 差异 < 0.5° (0.00873 rad): 使用 q_current (执行精确)
     * - 差异 0.5°~3° (0.00873~0.0524 rad): 使用 q_expected (轻微偏差，使用规划值)
     * - 差异 > 3° (0.0524 rad): 返回 SKIP (差异过大，放弃此次规划)
     * 
     * @param q_current 当前关节位置
     * @param q_expected GRASP 结束后的预期位置
     * @param object_id 物体 ID (用于日志)
     * @return {valid, q_for_place}: valid=true 时可继续规划, q_for_place 为建议使用的起始位置
     *         valid=false 时应跳过此物体的 PLACE 规划
     */
    struct PlaceStartValidation {
        bool valid;
        std::vector<double> q_for_place;
        std::string reason;
    };
    PlaceStartValidation validatePlaceStart(
        const std::vector<double>& q_current,
        const std::vector<double>& q_expected,
        int32_t object_id);

    void sendPlanMotionFeedback(
        const std::shared_ptr<GoalHandlePlanMotion> goal_handle,
        const g1_interfaces::msg::ActionInfo& action_info,
        const g1_interfaces::msg::ActionComp& action_comp,
        const g1_interfaces::msg::PlanStatus& plan_status);
    
    void sendExecutionMotionFeedback(
        const std::shared_ptr<GoalHandleExecutionMotion> goal_handle,
        const g1_interfaces::msg::ActionInfo& action_info_a,
        const g1_interfaces::msg::ActionComp& action_comp_a,
        const g1_interfaces::msg::ExecuteStatus& status_a,
        const g1_interfaces::msg::ActionInfo& action_info_b,
        const g1_interfaces::msg::ActionComp& action_comp_b,
        const g1_interfaces::msg::ExecuteStatus& status_b);
    
    g1_interfaces::msg::TrajData getTrajDataFromHolder(uint32_t traj_id);
    
    /**
     * @brief 创建 ExecuteStatus
     */
    g1_interfaces::msg::ExecuteStatus createExecuteStatus(
        ExecutionPhase phase,
        const g1_interfaces::msg::ObjectInfo& object_info,
        const std::string& info,
        bool success = true);
    
    // ========================================================================
    // Debug & CSV Export Functions (文档 2.9)
    // ========================================================================
    
    /**
     * @brief 发布 INIT 阶段 Debug 信息
     */
    void publishDebugInit(
        const g1_interfaces::msg::ActionInfo& action_info,
        const g1_interfaces::msg::ActionComp& action_comp,
        const std::vector<g1_interfaces::msg::ObjectIKSorted>& ik_sorted,
        const std::vector<g1_interfaces::msg::PlanMsg>& plan_msgs);
    
    /**
     * @brief 发布 EVALUATE 阶段 Debug 信息
     */
    void publishDebugEvaluate(
        const g1_interfaces::msg::ActionInfo& action_info,
        const g1_interfaces::msg::ActionComp& action_comp,
        const std::vector<g1_interfaces::msg::PlanMsg>& plan_msgs,
        const std::vector<g1_interfaces::msg::PlanOneInfo>& plan_infos);
    
    /**
     * @brief 发布执行阶段 Debug 信息
     */
    void publishDebugExecution(
        const std::string& arm,
        const g1_interfaces::msg::PlanOneInfo& plan_info,
        ExecutionPhase phase,
        bool success,
        const std::string& message);
    
    /**
     * @brief 导出 IK 信息到 CSV
     */
    void exportIKInfoCSV(
        const std::vector<g1_interfaces::msg::ObjectIKSorted>& ik_sorted);
    
    /**
     * @brief 导出轨迹信息到 CSV
     */
    void exportTrajInfoCSV(
        const std::vector<g1_interfaces::msg::PlanOneInfo>& plan_infos);
    
    /**
     * @brief 导出 Init 阶段 Holder 内容到 CSV
     * 
     * 输出 init_cartesian_traj_{timestamp}.csv:
     * - linearTrajHolder 中的所有 Cartesian 轨迹 (SEG1/SEG2, q_start, q_end)
     * 
     * @param prefix 文件名前缀
     */
    void exportInitHolderCSV(const std::string& prefix = "init");
    
    /**
     * @brief 导出 Evaluate 阶段 Holder 内容到 CSV
     * 
     * 输出 evaluate_traj_holder_{oneArm|multiArm}_{timestamp}.csv:
     * - oneArmExecTrajHolder 或 multiArmExecTrajHolder 中的所有轨迹
     * - 包括 GRASP_FREE, GRASP_LINEAR (SEG1/SEG2), PLACE_FREE, PLACE_LINEAR (SEG1/SEG2)
     * 
     * @param arm_num "single" 或 "multi"
     * @param prefix 文件名前缀
     */
    void exportEvaluateHolderCSV(const std::string& arm_num, const std::string& prefix = "evaluate");
    
    /**
     * @brief 导出 Evaluate 阶段 FREE_SPACE 轨迹全量路径点到 CSV
     * 
     * 输出 evaluate_freespace_waypoints_{timestamp}.csv:
     * - 遍历 execTrajHolder 中所有 FREE_SPACE 段 (GRASP_FREE, PLACE_FREE)
     * - 每个轨迹点一行: point_idx, time_from_start, positions (7 joints), velocities, accelerations
     * 
     * @param arm_num "single" 或 "multi"
     */
    void exportFreeSpaceWaypointsCSV(const std::string& arm_num);
    
    /**
     * @brief 导出 Execute 阶段轨迹到 CSV
     * 
     * 输出 execute_traj_segments_{timestamp}.csv:
     * - traj_execute_holder_ 中准备执行的轨迹
     * - 包括执行顺序、段类型、q_start、q_end
     * 
     * @param prefix 文件名前缀
     */
    void exportExecuteHolderCSV(const std::string& prefix = "execute");
    
    /**
     * @brief 打印 Holder 调试信息
     * 
     * 打印 linearTrajHolder, oneArmExecTrajHolder, multiArmExecTrajHolder 的内容摘要
     */
    void debugPrintHolders(const std::string& stage_name);
    
    // CSV 导出路径
    std::string output_dir_;
    
    // 执行计数 (用于判断是否导出 CSV)
    int total_objects_count_ = 0;
    int executed_objects_count_ = 0;
};

}  // namespace executor
}  // namespace g1_motion
