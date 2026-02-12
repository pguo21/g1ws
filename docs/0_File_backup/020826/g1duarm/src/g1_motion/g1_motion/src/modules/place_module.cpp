/**
 * @file place_module.cpp
 * @brief 放置模块实现
 * 
 * 对应文档 C.2 placeModule(init, evaluate)
 * 
 * @version 2.0
 * @date 2026-02-03
 * @note v2.0 - Planning 失败时标记整个物体失败
 */

#include "g1_motion/executor/place_module.hpp"
#include <limits>
#include <set>
#include <map>

namespace g1_motion {
namespace executor {

PlaceModule::PlaceModule(
    rclcpp::Node::SharedPtr node,
    TrajectoryHolderManager& holder_manager
)
    : node_(node)
    , holder_manager_(holder_manager)
{
    // 初始化语义模块
    ik_optimal_ = std::make_unique<SemanticIKOptimal>(node_, holder_manager_);
    path_planning_ = std::make_unique<SemanticPathPlanning>(node_, holder_manager_);
    
    RCLCPP_INFO(node_->get_logger(), "[PlaceModule] Initialized");
}

PlaceModuleResult PlaceModule::init(
    const g1_interfaces::msg::ActionInfo& action_info,
    const g1_interfaces::msg::ActionComp& action_comp,
    const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
    const std::vector<double>& q_current,
    const std::string& arm_num,
    FeedbackCallback feedback_cb,
    const std::map<int32_t, std::vector<double>>& grasp_offset_map
) {
    PlaceModuleResult result;
    result.success = false;
    
    RCLCPP_INFO(node_->get_logger(), 
               "[PlaceModule::init] Starting with %zu targets, arm=%s, arm_num=%s",
               plan_targets.size(), action_comp.arm.c_str(), arm_num.c_str());
    
    // ========================================================================
    // V2.4: multi 模式下按顺序求解 IK (先左臂后右臂，不能并行)
    // ========================================================================
    if (arm_num == "multi") {
        return initMultiArm(action_info, action_comp, plan_targets, q_current, feedback_cb, grasp_offset_map);
    }
    
    // ========== Single 模式: IK 求解 ==========
    g1_interfaces::msg::ObjectInfo dummy_obj;
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Initialization Module: Start IK Solving");
    
    std::vector<g1_interfaces::msg::ObjectIKSorted> ik_results;
    try {
        // 注意: V3.7 - 使用 grasp_offset_map 提供 per-object 的 IK seed
        ik_results = ik_optimal_->solve(
            plan_targets,
            action_info,
            "PLACE",
            action_comp.stage,
            action_comp.arm,
            q_current,
            grasp_offset_map
        );
        
        RCLCPP_INFO(node_->get_logger(), 
                   "[PlaceModule::init] IK solved for %zu objects",
                   ik_results.size());
        
    } catch (const std::exception& e) {
        result.error_msg = std::string("IK solving failed: ") + e.what();
        RCLCPP_ERROR(node_->get_logger(), "[PlaceModule::init] %s", result.error_msg.c_str());
        return result;
    }
    
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Initialization Module: Complete IK Solving");
    
    // ========== Step 2: 快速规划 + Planning 失败检测 ==========
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Initialization Module: Start Quick Planning");
    
    // 对每个 IK 成功的物体进行轨迹规划
    for (auto& ik_sorted : ik_results) {
        if (!ik_sorted.ik_success) {
            RCLCPP_WARN(node_->get_logger(), 
                       "[PlaceModule::init] Object %d: IK failed, marking as failed",
                       ik_sorted.object_info.object_id);
            ik_sorted.sort_cost = std::numeric_limits<double>::max();
            result.object_ik_sorted.push_back(ik_sorted);
            continue;
        }
        
        // 获取 IK 解 (使用新的 place 专用字段)
        std::vector<double> q_offset(ik_sorted.q_place_offset.begin(), ik_sorted.q_place_offset.end());
        std::vector<double> q_target(ik_sorted.q_place_target.begin(), ik_sorted.q_place_target.end());
        
        // Linear Planning (产生两段独立轨迹: SEG1 + SEG2)
        auto linear_pair = path_planning_->linearPlanningOngoing(
            "PLACE",
            action_comp.arm,
            action_comp.stage,
            q_offset,
            q_target,
            ik_sorted.object_info,
            action_info,
            "place_ongoing"
        );
        
        // 两段都成功才算 Linear 成功
        bool linear_success = linear_pair.both_success();
        bool free_success = false;
        
        // Free Space Planning (grasp_offset → place_offset) 仅当 Linear 成功时
        // V3.7: 起点应为该 object 的 q_grasp_offset，而非 q_current (idle)
        if (linear_success) {
            int32_t obj_id = ik_sorted.object_info.object_id;
            std::vector<double> free_start;
            bool free_start_valid = true;
            
            if (!grasp_offset_map.empty()) {
                // BOTH 模式: 必须有对应的 grasp_offset
                auto map_it = grasp_offset_map.find(obj_id);
                if (map_it != grasp_offset_map.end() && !map_it->second.empty()) {
                    free_start = map_it->second;
                    RCLCPP_INFO(node_->get_logger(), 
                        "[PlaceModule::init] V3.7: obj=%d free space start = q_grasp_offset from map", obj_id);
                } else {
                    free_start_valid = false;
                    RCLCPP_ERROR(node_->get_logger(), 
                        "[PlaceModule::init] V3.7: obj=%d grasp failed, no valid free space start, marking FAILED", obj_id);
                }
            } else {
                // 单独 PLACE 模式: q_current 是合法起点
                free_start = q_current;
                RCLCPP_INFO(node_->get_logger(), 
                    "[PlaceModule::init] V3.7: obj=%d standalone PLACE mode, free space start = q_current", obj_id);
            }
            
            if (!free_start_valid) {
                // grasp 失败，标记整个 object place 失败
                ik_sorted.ik_success = false;
                ik_sorted.sort_cost = std::numeric_limits<double>::max();
                result.object_ik_sorted.push_back(ik_sorted);
                continue;
            }
            auto free_result = path_planning_->quickPlanningValidate(
                "PLACE",
                action_comp.arm,
                action_comp.stage,
                free_start,
                q_offset,
                ik_sorted.object_info,
                action_info,
                "grasp_to_place_offset",
                PlannerAlgorithm::RRT_CONNECT
            );
            free_success = free_result.success;
        }
        
        RCLCPP_INFO(node_->get_logger(), 
                   "[PlaceModule::init] Object %d: linear=%s, free=%s",
                   ik_sorted.object_info.object_id,
                   linear_success ? "OK" : "FAIL",
                   free_success ? "OK" : "FAIL");
        
        // ========== 关键逻辑: Planning 失败则标记整个物体失败 ==========
        if (!linear_success || !free_success) {
            RCLCPP_WARN(node_->get_logger(), 
                       "[PlaceModule::init] Object %d: Planning FAILED, marking entire object as failed "
                       "(including corresponding grasp points)",
                       ik_sorted.object_info.object_id);
            
            ik_sorted.ik_success = false;  // 标记为失败
            ik_sorted.sort_cost = std::numeric_limits<double>::max();
            result.object_ik_sorted.push_back(ik_sorted);
            
            // 不添加 PlanMsg
            continue;
        }
        
        // Planning 成功，添加到结果
        result.object_ik_sorted.push_back(ik_sorted);
       
        // 注: IK 结果已在 ik_optimal_->solve() 中存入 ikJointsHolder
        RCLCPP_INFO(node_->get_logger(),
                   "[PlaceModule::init] Object %d: IK already stored in holder",
                   ik_sorted.object_info.object_id);
        
        // 添加 PlanMsg
        g1_interfaces::msg::PlanMsg plan_msg;
        plan_msg.success = true;
        plan_msg.object_info = ik_sorted.object_info;
        plan_msg.action_info = action_info;
        plan_msg.action_comp.type = "PLACE";
        plan_msg.action_comp.stage = action_comp.stage;
        plan_msg.action_comp.arm = action_comp.arm;
        plan_msg.traj_comp.traj_planner = "PILZ_LIN";
        plan_msg.traj_comp.segment_name = "place_ongoing";
        plan_msg.traj_comp.planning_stage = action_comp.stage;
        result.plan_msgs.push_back(plan_msg);
        
        RCLCPP_INFO(node_->get_logger(), 
                   "[PlaceModule::init] Object %d: Planning SUCCESS",
                   ik_sorted.object_info.object_id);
    }

    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Initialization Module: Complete Quick Planning");
    
    result.success = true;
    RCLCPP_INFO(node_->get_logger(), 
               "[PlaceModule::init] Completed: %zu objects, %zu successful plans",
               result.object_ik_sorted.size(), result.plan_msgs.size());
    
    return result;
}

PlaceModuleResult PlaceModule::evaluate(
    const g1_interfaces::msg::ActionInfo& action_info,
    const g1_interfaces::msg::ActionComp& action_comp,
    const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
    const std::vector<double>& q_current,
    const std::string& arm_num,
    FeedbackCallback feedback_cb
) {
    PlaceModuleResult result;
    result.success = false;
    result.arm_num = arm_num;
    
    RCLCPP_INFO(node_->get_logger(), 
               "[PlaceModule::evaluate] Starting with %zu targets, arm=%s, arm_num=%s",
               plan_targets.size(), action_comp.arm.c_str(), arm_num.c_str());
    
    g1_interfaces::msg::ObjectInfo dummy_obj;
    
    // ========== Step 1: 从 plan_targets 提取 Task 指定的物体 ID ==========
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Evaluation Module: Extracting target object IDs");
    
    std::set<int32_t> target_object_ids;
    std::map<int32_t, std::string> object_arm_map;  // object_id -> arm ("LEFT"/"RIGHT")
    
    for (const auto& target : plan_targets) {
        int32_t obj_id = target.object_info.object_id;
        target_object_ids.insert(obj_id);
        
        // 记录每个物体对应的手臂 (multi 模式下使用)
        if (!target.arm.empty()) {
            object_arm_map[obj_id] = target.arm;
        } else {
            object_arm_map[obj_id] = action_comp.arm;  // 使用默认 arm
        }
    }
    
    RCLCPP_INFO(node_->get_logger(), 
               "[PlaceModule::evaluate] Target objects: %zu", target_object_ids.size());
    
    // ========== Step 2: 从 IK Holder 检索对应物体的 IK 解 (基于 PlanTarget 信息) ==========
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Evaluation Module: Start IK Check (PlanTarget-based)");
    
    // 直接遍历 plan_targets，使用完整检索条件获取 IK
    // 检索条件: object_id + stage_id + action_type + arm + pose_type + pose_variant
    for (const auto& target : plan_targets) {
        // 只处理 place 类型的目标
        if (target.action_type != "place" && target.action_type != "PLACE") {
            continue;
        }
        
        // 确定使用哪只手臂
        std::string arm = target.arm.empty() ? action_comp.arm : target.arm;
        
        // 使用完整检索条件获取该物体的所有 place IK
        // 注: EVALUATE 阶段需要从 INIT 阶段 (stage_id=1) 的 holder 中获取 IK
        constexpr int32_t INIT_STAGE_ID = 1;
        auto ik_entries = holder_manager_.ikJointsHolder().findAllByObjectAndAction(
            INIT_STAGE_ID,
            target.object_info.object_id,
            "PLACE",
            arm
        );
        
        if (ik_entries.empty()) {
            RCLCPP_WARN(node_->get_logger(), 
                       "[PlaceModule::evaluate] No IK found for object %d, arm=%s",
                       target.object_info.object_id, arm.c_str());
            continue;
        }
        
        // 从 IK entries 构建 ObjectIKSorted (简化版，只填充 place 相关字段)
        g1_interfaces::msg::ObjectIKSorted ik_sorted;
        ik_sorted.object_info = target.object_info;
        ik_sorted.action_info = action_info;
        ik_sorted.action_comp = action_comp;
        ik_sorted.action_comp.arm = arm;
        ik_sorted.ik_success = true;
        
        // 从 IK entries 中提取 place target 和 offset
        for (const auto& ik_entry : ik_entries) {
            if (ik_entry.pose_type == "target") {
                ik_sorted.q_place_target = ik_entry.data.positions;
                ik_sorted.ik_place_target_comp = ik_entry.cost;
            } else if (ik_entry.pose_type == "offset") {
                ik_sorted.q_place_offset = ik_entry.data.positions;
                ik_sorted.ik_place_offset_comp = ik_entry.cost;
            }
        }
        
        // 检查是否获取到完整的 place IK (target + offset)
        if (ik_sorted.q_place_target.empty() || ik_sorted.q_place_offset.empty()) {
            RCLCPP_WARN(node_->get_logger(), 
                       "[PlaceModule::evaluate] Incomplete IK for object %d (target=%zu, offset=%zu)",
                       target.object_info.object_id, 
                       ik_sorted.q_place_target.size(), 
                       ik_sorted.q_place_offset.size());
            continue;
        }
        
        // 计算 place 总代价
        ik_sorted.place_total_cost = ik_sorted.ik_place_target_comp.cost_total + 
                                     ik_sorted.ik_place_offset_comp.cost_total;
        ik_sorted.sort_cost = ik_sorted.place_total_cost;
        
        result.object_ik_sorted.push_back(ik_sorted);
        
        RCLCPP_INFO(node_->get_logger(), 
                   "[PlaceModule::evaluate] Retrieved IK for object %d, arm=%s",
                   target.object_info.object_id, arm.c_str());
    }
    
    if (result.object_ik_sorted.empty()) {
        result.error_msg = "No IK solutions found for target objects";
        RCLCPP_ERROR(node_->get_logger(), "[PlaceModule::evaluate] %s", result.error_msg.c_str());
        return result;
    }
    
    RCLCPP_INFO(node_->get_logger(), 
               "[PlaceModule::evaluate] Found %zu IK solutions for target objects",
               result.object_ik_sorted.size());
    
    // ========== Step 3: 根据 arm_num 决定规划模式 ==========
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Evaluation Module: Start Final Planning (" + arm_num + " mode)");
    
    if (arm_num == "multi") {
        // ========== Multi Arm 模式: 双臂 14DOF 融合规划 ==========
        RCLCPP_INFO(node_->get_logger(), "[PlaceModule::evaluate] Multi-arm mode: 14DOF planning");
        
        // V2.4: 从 14DOF q_current 拆分左右臂
        if (q_current.size() != 14) {
            result.error_msg = "Multi-arm mode requires 14DOF q_current (got " + 
                               std::to_string(q_current.size()) + ")";
            RCLCPP_ERROR(node_->get_logger(), "[PlaceModule::evaluate] %s", result.error_msg.c_str());
            return result;
        }
        
        std::vector<double> q_current_left(q_current.begin(), q_current.begin() + 7);
        std::vector<double> q_current_right(q_current.begin() + 7, q_current.end());
        
        // 分离左右臂物体的 IK
        g1_interfaces::msg::ObjectIKSorted* left_ik = nullptr;
        g1_interfaces::msg::ObjectIKSorted* right_ik = nullptr;
        
        for (auto& ik : result.object_ik_sorted) {
            if (!ik.ik_success) continue;
            
            std::string arm = object_arm_map[ik.object_info.object_id];
            if (arm == "LEFT" || arm == "left") {
                left_ik = &ik;
            } else if (arm == "RIGHT" || arm == "right") {
                right_ik = &ik;
            }
        }
        
        if (!left_ik || !right_ik) {
            result.error_msg = "Multi-arm mode requires both LEFT and RIGHT arm objects";
            RCLCPP_ERROR(node_->get_logger(), "[PlaceModule::evaluate] %s", result.error_msg.c_str());
            return result;
        }
        
        // 提取左右臂的 offset 和 target IK
        std::vector<double> q_offset_left(left_ik->q_place_offset.begin(), left_ik->q_place_offset.end());
        std::vector<double> q_target_left(left_ik->q_place_target.begin(), left_ik->q_place_target.end());
        std::vector<double> q_offset_right(right_ik->q_place_offset.begin(), right_ik->q_place_offset.end());
        std::vector<double> q_target_right(right_ik->q_place_target.begin(), right_ik->q_place_target.end());
        
        // 调用 planEvaluateDualArm() 进行 14DOF 规划
        auto plan_msgs = path_planning_->planEvaluateDualArm(
            "PLACE",
            action_comp.stage,
            q_current_left,
            q_offset_left,
            q_target_left,
            left_ik->object_info,
            q_current_right,
            q_offset_right,
            q_target_right,
            right_ik->object_info,
            action_info
        );
        
        for (const auto& msg : plan_msgs) {
            result.plan_msgs.push_back(msg);
        }
        
        RCLCPP_INFO(node_->get_logger(), 
                   "[PlaceModule::evaluate] 14DOF planning completed with %zu messages",
                   plan_msgs.size());
        
    } else {
        // ========== Single Arm 模式: 单臂 7DOF 规划 ==========
        RCLCPP_INFO(node_->get_logger(), "[PlaceModule::evaluate] Single-arm mode: 7DOF planning");
        
        for (const auto& ik_sorted : result.object_ik_sorted) {
            if (!ik_sorted.ik_success) {
                continue;
            }

            // 使用新的 place 专用字段
            std::vector<double> q_offset(ik_sorted.q_place_offset.begin(), ik_sorted.q_place_offset.end());
            std::vector<double> q_target(ik_sorted.q_place_target.begin(), ik_sorted.q_place_target.end());
            
            // 确定使用哪只手臂
            std::string arm = object_arm_map[ik_sorted.object_info.object_id];
            if (arm.empty()) {
                arm = action_comp.arm;
            }

            // 调用 semantic_pathPlanning.planEvaluate (传入 arm_num 和 variant)
            // Place 没有 variant 区分，使用空字符串
            auto plan_msgs = path_planning_->planEvaluate(
                "PLACE",
                arm,
                action_comp.stage,
                q_current,
                q_offset,
                q_target,
                ik_sorted.object_info,
                action_info,
                arm_num,  // 传入 arm_num 决定存入哪个 holder
                "",       // target variant (Place 不区分)
                ""        // offset variant (Place 不区分)
            );
            
            for (const auto& msg : plan_msgs) {
                result.plan_msgs.push_back(msg);
            }
        }
    }
    
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Evaluation Module: Complete Final Planning");
    
    result.success = true;
    RCLCPP_INFO(node_->get_logger(), 
               "[PlaceModule::evaluate] Completed with %zu plan messages (arm_num=%s)",
               result.plan_msgs.size(), arm_num.c_str());
    
    return result;
}

void PlaceModule::sendFeedback(
    FeedbackCallback& cb,
    const g1_interfaces::msg::ObjectInfo& object_info,
    const std::string& info
) {
    if (cb) {
        cb(createPlanStatus(object_info, info));
    }
    RCLCPP_INFO(node_->get_logger(), "[PlaceModule] %s", info.c_str());
}

g1_interfaces::msg::PlanStatus PlaceModule::createPlanStatus(
    const g1_interfaces::msg::ObjectInfo& object_info,
    const std::string& info
) {
    g1_interfaces::msg::PlanStatus status;
    status.object_info = object_info;
    status.info = info;
    return status;
}

PlaceModuleResult PlaceModule::initMultiArm(
    const g1_interfaces::msg::ActionInfo& action_info,
    const g1_interfaces::msg::ActionComp& action_comp,
    const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
    const std::vector<double>& q_current_14dof,
    FeedbackCallback feedback_cb,
    const std::map<int32_t, std::vector<double>>& grasp_offset_map
) {
    PlaceModuleResult result;
    result.success = false;
    
    RCLCPP_INFO(node_->get_logger(), 
               "[PlaceModule::initMultiArm] Starting dual-arm init with %zu targets",
               plan_targets.size());
    
    g1_interfaces::msg::ObjectInfo dummy_obj;
    
    // ========================================================================
    // Step 0: 检查输入并分割 14DOF 关节
    // ========================================================================
    if (q_current_14dof.size() != 14) {
        result.error_msg = "Multi mode requires 14DOF q_current, got " + 
                          std::to_string(q_current_14dof.size());
        RCLCPP_ERROR(node_->get_logger(), "[PlaceModule::initMultiArm] %s", result.error_msg.c_str());
        return result;
    }
    
    // 分割为左臂 7DOF 和右臂 7DOF
    std::vector<double> q_current_left(q_current_14dof.begin(), q_current_14dof.begin() + 7);
    std::vector<double> q_current_right(q_current_14dof.begin() + 7, q_current_14dof.end());
    
    // 分离左右臂的 plan_targets
    std::vector<g1_interfaces::msg::PlanTarget> left_targets, right_targets;
    for (const auto& target : plan_targets) {
        std::string arm = target.arm;
        std::transform(arm.begin(), arm.end(), arm.begin(), ::toupper);
        if (arm == "LEFT") {
            left_targets.push_back(target);
        } else if (arm == "RIGHT") {
            right_targets.push_back(target);
        }
    }
    
    RCLCPP_INFO(node_->get_logger(), 
               "[PlaceModule::initMultiArm] Split targets: left=%zu, right=%zu",
               left_targets.size(), right_targets.size());
    
    // ========================================================================
    // Step 1: 顺序求解左臂 IK (不能并行!)
    // ========================================================================
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Initialization Module (Multi): Start LEFT arm IK Solving");
    
    std::vector<g1_interfaces::msg::ObjectIKSorted> left_ik_results;
    if (!left_targets.empty()) {
        try {
            auto left_comp = action_comp;
            left_comp.arm = "LEFT";
            left_ik_results = ik_optimal_->solve(
                left_targets, action_info, "PLACE", left_comp.stage, "LEFT", q_current_left, grasp_offset_map);
            RCLCPP_INFO(node_->get_logger(), 
                       "[PlaceModule::initMultiArm] LEFT arm IK solved for %zu objects",
                       left_ik_results.size());
        } catch (const std::exception& e) {
            RCLCPP_WARN(node_->get_logger(), 
                       "[PlaceModule::initMultiArm] LEFT arm IK failed: %s", e.what());
        }
    }
    
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Initialization Module (Multi): Complete LEFT arm IK Solving");
    
    // ========================================================================
    // Step 2: 顺序求解右臂 IK (在左臂完成后才开始!)
    // ========================================================================
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Initialization Module (Multi): Start RIGHT arm IK Solving");
    
    std::vector<g1_interfaces::msg::ObjectIKSorted> right_ik_results;
    if (!right_targets.empty()) {
        try {
            auto right_comp = action_comp;
            right_comp.arm = "RIGHT";
            right_ik_results = ik_optimal_->solve(
                right_targets, action_info, "PLACE", right_comp.stage, "RIGHT", q_current_right, grasp_offset_map);
            RCLCPP_INFO(node_->get_logger(), 
                       "[PlaceModule::initMultiArm] RIGHT arm IK solved for %zu objects",
                       right_ik_results.size());
        } catch (const std::exception& e) {
            RCLCPP_WARN(node_->get_logger(), 
                       "[PlaceModule::initMultiArm] RIGHT arm IK failed: %s", e.what());
        }
    }
    
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Initialization Module (Multi): Complete RIGHT arm IK Solving");
    
    // ========================================================================
    // Step 3: 对左臂进行 Quick Planning
    // ========================================================================
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Initialization Module (Multi): Start LEFT arm Quick Planning");
    
    for (auto& ik_sorted : left_ik_results) {
        if (!ik_sorted.ik_success) {
            ik_sorted.sort_cost = std::numeric_limits<double>::max();
            continue;
        }
        
        std::vector<double> q_offset(ik_sorted.q_place_offset.begin(), ik_sorted.q_place_offset.end());
        std::vector<double> q_target(ik_sorted.q_place_target.begin(), ik_sorted.q_place_target.end());
        
        // Linear Planning
        auto linear_pair = path_planning_->linearPlanningOngoing(
            "PLACE", "LEFT", action_comp.stage,
            q_offset, q_target, ik_sorted.object_info, action_info, "place_ongoing");
        bool linear_success = linear_pair.both_success();
        
        // Free Space Planning
        // V3.7: 起点应为该 object 的 q_grasp_offset
        bool free_success = false;
        if (linear_success) {
            int32_t obj_id = ik_sorted.object_info.object_id;
            std::vector<double> free_start;
            bool free_start_valid = true;
            
            if (!grasp_offset_map.empty()) {
                auto map_it = grasp_offset_map.find(obj_id);
                if (map_it != grasp_offset_map.end() && !map_it->second.empty()) {
                    free_start = map_it->second;
                    RCLCPP_INFO(node_->get_logger(), 
                        "[PlaceModule::initMultiArm] V3.7: LEFT obj=%d free space start = q_grasp_offset", obj_id);
                } else {
                    free_start_valid = false;
                    RCLCPP_ERROR(node_->get_logger(), 
                        "[PlaceModule::initMultiArm] V3.7: LEFT obj=%d grasp failed, skipping free space", obj_id);
                }
            } else {
                free_start = q_current_left;
            }
            
            if (free_start_valid) {
                auto free_result = path_planning_->quickPlanningValidate(
                    "PLACE", "LEFT", action_comp.stage,
                    free_start, q_offset, ik_sorted.object_info, action_info,
                    "grasp_to_place_offset", PlannerAlgorithm::RRT_CONNECT);
                free_success = free_result.success;
            }
        }
        
        if (!linear_success || !free_success) {
            ik_sorted.sort_cost = std::numeric_limits<double>::max();
            RCLCPP_WARN(node_->get_logger(), 
                       "[PlaceModule::initMultiArm] LEFT Object %d: Planning failed",
                       ik_sorted.object_info.object_id);
        }
    }
    
    // ========================================================================
    // Step 4: 对右臂进行 Quick Planning
    // ========================================================================
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Initialization Module (Multi): Start RIGHT arm Quick Planning");
    
    for (auto& ik_sorted : right_ik_results) {
        if (!ik_sorted.ik_success) {
            ik_sorted.sort_cost = std::numeric_limits<double>::max();
            continue;
        }
        
        std::vector<double> q_offset(ik_sorted.q_place_offset.begin(), ik_sorted.q_place_offset.end());
        std::vector<double> q_target(ik_sorted.q_place_target.begin(), ik_sorted.q_place_target.end());
        
        // Linear Planning
        auto linear_pair = path_planning_->linearPlanningOngoing(
            "PLACE", "RIGHT", action_comp.stage,
            q_offset, q_target, ik_sorted.object_info, action_info, "place_ongoing");
        bool linear_success = linear_pair.both_success();
        
        // Free Space Planning
        // V3.7: 起点应为该 object 的 q_grasp_offset
        bool free_success = false;
        if (linear_success) {
            int32_t obj_id = ik_sorted.object_info.object_id;
            std::vector<double> free_start;
            bool free_start_valid = true;
            
            if (!grasp_offset_map.empty()) {
                auto map_it = grasp_offset_map.find(obj_id);
                if (map_it != grasp_offset_map.end() && !map_it->second.empty()) {
                    free_start = map_it->second;
                    RCLCPP_INFO(node_->get_logger(), 
                        "[PlaceModule::initMultiArm] V3.7: RIGHT obj=%d free space start = q_grasp_offset", obj_id);
                } else {
                    free_start_valid = false;
                    RCLCPP_ERROR(node_->get_logger(), 
                        "[PlaceModule::initMultiArm] V3.7: RIGHT obj=%d grasp failed, skipping free space", obj_id);
                }
            } else {
                free_start = q_current_right;
            }
            
            if (free_start_valid) {
                auto free_result = path_planning_->quickPlanningValidate(
                    "PLACE", "RIGHT", action_comp.stage,
                    free_start, q_offset, ik_sorted.object_info, action_info,
                    "grasp_to_place_offset", PlannerAlgorithm::RRT_CONNECT);
                free_success = free_result.success;
            }
        }
        
        if (!linear_success || !free_success) {
            ik_sorted.sort_cost = std::numeric_limits<double>::max();
            RCLCPP_WARN(node_->get_logger(), 
                       "[PlaceModule::initMultiArm] RIGHT Object %d: Planning failed",
                       ik_sorted.object_info.object_id);
        }
    }
    
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Initialization Module (Multi): Complete Quick Planning");
    
    // ========================================================================
    // Step 5: 合并结果
    // ========================================================================
    for (const auto& ik : left_ik_results) {
        result.object_ik_sorted.push_back(ik);
    }
    for (const auto& ik : right_ik_results) {
        result.object_ik_sorted.push_back(ik);
    }
    
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Placing Initialization Module (Multi): Complete");
    
    result.success = true;
    RCLCPP_INFO(node_->get_logger(), 
               "[PlaceModule::initMultiArm] Completed: left=%zu, right=%zu IK results",
               left_ik_results.size(), right_ik_results.size());
    
    return result;
}

}  // namespace executor
}  // namespace g1_motion
