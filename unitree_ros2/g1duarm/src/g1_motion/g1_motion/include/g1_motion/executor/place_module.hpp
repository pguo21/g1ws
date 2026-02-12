/**
 * @file place_module.hpp
 * @brief 放置模块定义
 * 
 * 对应文档 C.2 placeModule(init, evaluate)
 * 
 * @version 1.0
 * @date 2026-01-31
 */

#pragma once

#include <rclcpp/rclcpp.hpp>
#include <vector>
#include <string>
#include <map>
#include <functional>

#include <g1_interfaces/msg/action_info.hpp>
#include <g1_interfaces/msg/action_comp.hpp>
#include <g1_interfaces/msg/plan_target.hpp>
#include <g1_interfaces/msg/plan_msg.hpp>
#include <g1_interfaces/msg/plan_status.hpp>
#include <g1_interfaces/msg/object_ik_sorted.hpp>

#include "ik_joints_holder.hpp"
#include "trajectory_holders.hpp"
#include "semantic_modules.hpp"

namespace g1_motion {
namespace executor {

/**
 * @brief 反馈回调类型
 */
using FeedbackCallback = std::function<void(const g1_interfaces::msg::PlanStatus&)>;

/**
 * @brief Place 模块输出结果
 */
struct PlaceModuleResult {
    bool success = false;
    std::string error_msg;
    
    // IK 结果
    std::vector<g1_interfaces::msg::ObjectIKSorted> object_ik_sorted;
    
    // 轨迹规划结果
    std::vector<g1_interfaces::msg::PlanMsg> plan_msgs;
    
    // 执行模式 ("single" / "multi")
    std::string arm_num;
};

/**
 * @class PlaceModule
 * @brief 放置模块
 * 
 * 对应文档 C.2:
 * - placeModule.init(): IK 求解 + 快速规划
 * - placeModule.evaluate(): IK 检查 + 精细规划
 */
class PlaceModule {
public:
    /**
     * @brief 构造函数
     * @param node ROS2 节点
     * @param holder_manager Holder 管理器
     */
    PlaceModule(
        rclcpp::Node::SharedPtr node,
        TrajectoryHolderManager& holder_manager,
        const std::string& ik_solve_mode = "full"  // V4.0: "full" or "simple"
    );
    
    ~PlaceModule() = default;
    
    /**
     * @brief Init 阶段: IK 求解 + 快速规划
     * 
     * 对应文档 C.2.1 placeModule.init()
     * 
     * 流程:
     * 1. 调用 semantic_ikOptimalJoints() 对所有目标进行 IK 求解与排序
     * 2. 写入 ikJoints_Holder, 更新 object_iKSorted
     * 3. 调用 semantic_pathPlanning(init, PLACE) 进行快速规划
     * 4. 输出: plan_free_Msg[], linear_traj_Holder[], plan_linear_Msg[]
     * 
     * @param action_info 场景信息
     * @param action_comp 操作信息 (type=PLACE, stage=init, arm)
     * @param plan_targets 待处理目标列表
     * @param q_current 当前关节角 (single: 7DOF, multi: 14DOF)
     * @param arm_num 执行模式 ("single" / "multi")
     * @param feedback_cb 反馈回调 (可选)
     * @return 模块执行结果
     * @note multi 模式下 IK 按顺序求解 (先左臂后右臂)，不能并行
     */
    PlaceModuleResult init(
        const g1_interfaces::msg::ActionInfo& action_info,
        const g1_interfaces::msg::ActionComp& action_comp,
        const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
        const std::vector<double>& q_current,
        const std::string& arm_num = "single",
        FeedbackCallback feedback_cb = nullptr,
        const std::map<int32_t, std::vector<double>>& grasp_offset_map = {},  // V3.7: per-object q_grasp_offset
        const std::map<int32_t, std::string>& grasp_selected_variants = {}   // V4.1: per-object grasp selected variant
    );
    
    /**
     * @brief Evaluate 阶段: IK 检查 + 精细规划
     * 
     * 对应文档 C.2.2 placeModule.evaluate()
     * 
     * 流程:
     * 1. 从 plan_targets 提取 Task 指定的物体 ID
     * 2. 从 IK Holder 检索对应物体的 IK 解
     * 3. 根据 arm_num 决定规划模式:
     *    - "single": 单臂 7DOF 规划，结果存入 oneArmExecTraj
     *    - "multi": 双臂 14DOF 融合规划，结果存入 multiArmExecTraj
     * 4. 输出: plan_Msg[]
     * 
     * @param action_info 场景信息
     * @param action_comp 操作信息 (type=PLACE, stage=evaluate, arm)
     * @param plan_targets 待处理目标 (从 Task 指定的物体)
     * @param q_current 当前关节角
     * @param arm_num 执行模式 ("single" / "multi")
     * @param feedback_cb 反馈回调 (可选)
     * @return 模块执行结果
     */
    PlaceModuleResult evaluate(
        const g1_interfaces::msg::ActionInfo& action_info,
        const g1_interfaces::msg::ActionComp& action_comp,
        const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
        const std::vector<double>& q_current,
        const std::string& arm_num = "single",
        FeedbackCallback feedback_cb = nullptr
    );

private:
    rclcpp::Node::SharedPtr node_;
    TrajectoryHolderManager& holder_manager_;
    std::string ik_solve_mode_;  // V4.0: "full" or "simple"
    
    // 语义模块
    std::unique_ptr<SemanticIKOptimal> ik_optimal_;
    std::unique_ptr<SemanticPathPlanning> path_planning_;
    
    /**
     * @brief Multi 模式 Init (双臂顺序求解 IK，不能并行)
     * 
     * 流程:
     * 1. 将 14DOF q_current 分割为左臂 7DOF 和右臂 7DOF
     * 2. 对左臂物体 (type_a) 顺序求解 IK
     * 3. 对右臂物体 (type_b) 顺序求解 IK
     * 4. 分别进行 Linear + Quick Planning
     * 
     * @note IK 按顺序求解，不能并行，避免资源竞争
     */
    PlaceModuleResult initMultiArm(
        const g1_interfaces::msg::ActionInfo& action_info,
        const g1_interfaces::msg::ActionComp& action_comp,
        const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
        const std::vector<double>& q_current_14dof,
        FeedbackCallback feedback_cb,
        const std::map<int32_t, std::vector<double>>& grasp_offset_map = {},  // V3.7
        const std::map<int32_t, std::string>& grasp_selected_variants = {}   // V4.1
    );
    
    /**
     * @brief 发送反馈
     */
    void sendFeedback(
        FeedbackCallback& cb,
        const g1_interfaces::msg::ObjectInfo& object_info,
        const std::string& info
    );
    
    /**
     * @brief 创建 PlanStatus 消息
     */
    g1_interfaces::msg::PlanStatus createPlanStatus(
        const g1_interfaces::msg::ObjectInfo& object_info,
        const std::string& info
    );
};

}  // namespace executor
}  // namespace g1_motion
