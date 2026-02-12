/**
 * @file grasp_module.cpp
 * @brief 抓取模块实现
 * 
 * 对应文档 C.1 graspModule(init, evaluate)
 * 
 * @version 2.0
 * @date 2026-02-03
 * @note v2.0 - 先规划所有 combo，再用 IK cost 选择
 */

#include "g1_motion/executor/grasp_module.hpp"
#include <limits>
#include <set>
#include <map>

namespace g1_motion {
namespace executor {

GraspModule::GraspModule(
    rclcpp::Node::SharedPtr node,
    TrajectoryHolderManager& holder_manager,
    const std::string& ik_solve_mode
)
    : node_(node)
    , holder_manager_(holder_manager)
    , ik_solve_mode_(ik_solve_mode)
{
    // 初始化语义模块
    ik_optimal_ = std::make_unique<SemanticIKOptimal>(node_, holder_manager_);
    path_planning_ = std::make_unique<SemanticPathPlanning>(node_, holder_manager_);
    
    RCLCPP_INFO(node_->get_logger(), "[GraspModule] Initialized (ik_solve_mode=%s)", ik_solve_mode_.c_str());
}

GraspModuleResult GraspModule::init(
    const g1_interfaces::msg::ActionInfo& action_info,
    const g1_interfaces::msg::ActionComp& action_comp,
    const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
    const std::vector<double>& q_current,
    const std::string& arm_num,
    FeedbackCallback feedback_cb
) {
    GraspModuleResult result;
    result.success = false;
    
    RCLCPP_INFO(node_->get_logger(), 
               "[GraspModule::init] Starting with %zu targets, arm=%s, arm_num=%s",
               plan_targets.size(), action_comp.arm.c_str(), arm_num.c_str());
    
    g1_interfaces::msg::ObjectInfo dummy_obj;
    
    // ========================================================================
    // V2.4: multi 模式下按顺序求解 IK (先左臂后右臂，不能并行)
    // ========================================================================
    if (arm_num == "multi") {
        return initMultiArm(action_info, action_comp, plan_targets, q_current, feedback_cb);
    }
    
    // ========== Single 模式: 对所有 Grasp Combo 进行 IK 求解 ==========
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Initialization Module: Start IK Solving (All Combos)");
    
    std::vector<ObjectGraspCombosResult> all_combos;
    try {
        // 调用新方法，获取所有有效 combo 的 IK 结果
        all_combos = ik_optimal_->solveAllGraspCombos(
            plan_targets,
            action_info,
            action_comp.stage,
            action_comp.arm,
            q_current,
            ik_solve_mode_
        );
        
        RCLCPP_INFO(node_->get_logger(), 
                   "[GraspModule::init] IK solved for %zu objects",
                   all_combos.size());
        
    } catch (const std::exception& e) {
        result.error_msg = std::string("IK solving failed: ") + e.what();
        RCLCPP_ERROR(node_->get_logger(), "[GraspModule::init] %s", result.error_msg.c_str());
        return result;
    }
    
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Initialization Module: Complete IK Solving");
    
    // ========== Step 2: 对所有有效 Combo 进行 Quick Planning ==========
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Initialization Module: Start Quick Planning (All Combos)");
    
    for (auto& obj_combos : all_combos) {
        if (obj_combos.combos.empty()) {
            RCLCPP_WARN(node_->get_logger(), 
                       "[GraspModule::init] Object %d: No valid IK combos, skipping",
                       obj_combos.object_info.object_id);
            continue;
        }
        
        // V3.0: 统计碰撞检测结果
        size_t collision_free_count = 0;
        for (const auto& combo : obj_combos.combos) {
            if (combo.combo_collision_free) {
                collision_free_count++;
            }
        }
        
        RCLCPP_INFO(node_->get_logger(), 
                   "[GraspModule::init] Object %d: Planning %zu combos (%zu collision-free)",
                   obj_combos.object_info.object_id, obj_combos.combos.size(), collision_free_count);
        
        // 对每个 combo 进行 Planning
        for (auto& combo : obj_combos.combos) {
            // V3.0: 跳过有碰撞的 combo，不进行 Planning
            if (!combo.combo_collision_free) {
                RCLCPP_WARN(node_->get_logger(), 
                           "[GraspModule::init] Object %d, Combo(%s,%s): SKIPPED (collision: %s)",
                           obj_combos.object_info.object_id,
                           combo.target_variant.c_str(), combo.offset_variant.c_str(),
                           combo.collision_error_msg.c_str());
                continue;
            }
            
            std::vector<double> q_target = combo.q_target;
            
            // V4.0: Cartesian Approach Planning (替代 linearPlanningOngoing)
            // planCartesianApproach: FK(q_target) → 沿Z后退 approach_distance → computeCartesianPath
            // 返回 q_offset + SEG1(offset→target) + SEG2(target→offset)
            std::vector<double> q_offset;
            auto linear_pair = path_planning_->cartesianApproachOngoing(
                "GRASP",
                action_comp.arm,
                action_comp.stage,
                q_target,
                combo.approach_distance,
                obj_combos.object_info,
                action_info,
                "grasp_ongoing_" + combo.target_variant + "_" + combo.offset_variant,
                q_offset  // output: offset 关节角
            );
            // 两段都成功才算 Linear 成功
            combo.linear_plan_success = linear_pair.both_success();
            
            // V4.0: 将 Cartesian approach 得到的 q_offset 存入 combo
            if (combo.linear_plan_success) {
                combo.q_offset = q_offset;
                combo.linear_seg1_traj_id = linear_pair.seg1_result.traj_id;
                combo.linear_seg2_traj_id = linear_pair.seg2_result.traj_id;
            }
            
            // Free Space Planning (current → offset) 仅当 Linear 成功时
            if (combo.linear_plan_success) {
                auto free_result = path_planning_->quickPlanningValidate(
                    "GRASP",
                    action_comp.arm,
                    action_comp.stage,
                    q_current,
                    q_offset,
                    obj_combos.object_info,
                    action_info,
                    "current_to_grasp_offset_" + combo.target_variant + "_" + combo.offset_variant,
                    PlannerAlgorithm::RRT_CONNECT
                );
                combo.free_plan_success = free_result.success;
            }
            
            RCLCPP_INFO(node_->get_logger(), 
                       "[GraspModule::init] Object %d, Combo(%s,%s): collision=OK, cartesian=%s, free=%s, ik_cost=%.4f, approach=%.4fm, traj_ids=[%d,%d]",
                       obj_combos.object_info.object_id,
                       combo.target_variant.c_str(), combo.offset_variant.c_str(),
                       combo.linear_plan_success ? "OK" : "FAIL",
                       combo.free_plan_success ? "OK" : "FAIL",
                       combo.total_ik_cost,
                       combo.approach_distance,
                       combo.linear_seg1_traj_id, combo.linear_seg2_traj_id);
        }
    }
    
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Initialization Module: Complete Quick Planning");
    
    // ========== Step 3: 从 Planning 成功的 Combo 中选择 IK Cost 最小的 ==========
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Initialization Module: Selecting Best Combo");
    
    // V2.9: 收集需要保留的轨迹 ID (选中的 combo) 和需要删除的 (未选中的)
    std::set<int32_t> selected_traj_ids;    // 保留的轨迹 ID
    std::set<int32_t> unselected_traj_ids;  // 删除的轨迹 ID
    
    for (auto& obj_combos : all_combos) {
        // V3.0: 找出无碰撞 + Planning 成功（Linear + Free 都成功）且 IK Cost 最小的 combo
        const GraspComboIKResult* best_combo = nullptr;
        
        for (const auto& combo : obj_combos.combos) {
            // V3.0: 必须无碰撞、Linear 和 Free 都成功
            if (combo.combo_collision_free && combo.linear_plan_success && combo.free_plan_success) {
                if (best_combo == nullptr || combo.total_ik_cost < best_combo->total_ik_cost) {
                    best_combo = &combo;
                }
            }
        }
        
        // V2.9: 收集所有 combo 的轨迹 ID，区分选中和未选中
        for (const auto& combo : obj_combos.combos) {
            if (combo.linear_plan_success && combo.linear_seg1_traj_id > 0) {
                if (&combo == best_combo) {
                    // 选中的 combo，保留轨迹
                    selected_traj_ids.insert(combo.linear_seg1_traj_id);
                    selected_traj_ids.insert(combo.linear_seg2_traj_id);
                } else {
                    // 未选中的 combo，标记删除
                    unselected_traj_ids.insert(combo.linear_seg1_traj_id);
                    unselected_traj_ids.insert(combo.linear_seg2_traj_id);
                }
            }
        }
        
        // 构建 ObjectIKSorted 结果
        g1_interfaces::msg::ObjectIKSorted ik_sorted;
        ik_sorted.object_info = obj_combos.object_info;
        ik_sorted.action_info = action_info;
        ik_sorted.action_comp.type = "GRASP";
        ik_sorted.action_comp.stage = action_comp.stage;
        ik_sorted.action_comp.arm = action_comp.arm;
        
        if (best_combo != nullptr) {
            ik_sorted.ik_success = true;
            ik_sorted.grasp_target_variant = best_combo->target_variant;
            ik_sorted.grasp_offset_variant = best_combo->offset_variant;
            ik_sorted.q_grasp_target.assign(best_combo->q_target.begin(), best_combo->q_target.end());
            ik_sorted.q_grasp_offset.assign(best_combo->q_offset.begin(), best_combo->q_offset.end());
            ik_sorted.ik_grasp_target_comp = best_combo->ik_target_comp;
            ik_sorted.ik_grasp_offset_comp = best_combo->ik_offset_comp;
            ik_sorted.grasp_total_cost = best_combo->total_ik_cost;
            ik_sorted.sort_cost = best_combo->total_ik_cost;  // 只有 grasp，place 在 PlaceModule 中添加
            
            RCLCPP_INFO(node_->get_logger(), 
                       "[GraspModule::init] Object %d: Selected combo (%s, %s), cost=%.4f",
                       obj_combos.object_info.object_id,
                       best_combo->target_variant.c_str(),
                       best_combo->offset_variant.c_str(),
                       best_combo->total_ik_cost);
            
            // 添加 PlanMsg (只保留选中 combo 的轨迹信息)
            g1_interfaces::msg::PlanMsg plan_msg;
            plan_msg.success = true;
            plan_msg.object_info = obj_combos.object_info;
            plan_msg.action_info = action_info;
            plan_msg.action_comp.type = "GRASP";
            plan_msg.action_comp.stage = action_comp.stage;
            plan_msg.action_comp.arm = action_comp.arm;
            plan_msg.traj_comp.traj_planner = "CARTESIAN";  // V4.0: computeCartesianPath
            plan_msg.traj_comp.segment_name = "grasp_ongoing";
            plan_msg.traj_comp.planning_stage = action_comp.stage;
            result.plan_msgs.push_back(plan_msg);
            
        } else {
            ik_sorted.ik_success = false;
            ik_sorted.sort_cost = std::numeric_limits<double>::max();
            
            RCLCPP_WARN(node_->get_logger(), 
                       "[GraspModule::init] Object %d: No valid combo after planning "
                       "(all %zu combos failed planning)",
                       obj_combos.object_info.object_id, obj_combos.combos.size());
        }
        
        result.object_ik_sorted.push_back(ik_sorted);
        
        // 注: IK 结果已在 solveAllGraspCombos() 中存入 ikJointsHolder
        // 这里只记录选中的 combo 信息
        if (ik_sorted.ik_success) {
            RCLCPP_INFO(node_->get_logger(),
                       "[GraspModule::init] Object %d: IK stored in holder (target=%s, offset=%s)",
                       obj_combos.object_info.object_id,
                       ik_sorted.grasp_target_variant.c_str(),
                       ik_sorted.grasp_offset_variant.c_str());
        }
    }
    
    // ========== Step 4: 清理未选中 Combo 的轨迹 (V2.9 实现) ==========
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Initialization Module: Cleaning Up Unselected Trajectories");
    
    size_t cleaned_count = 0;
    for (int32_t traj_id : unselected_traj_ids) {
        // 确保不是被选中的轨迹 (避免多物体共享同一轨迹的情况)
        if (selected_traj_ids.find(traj_id) == selected_traj_ids.end()) {
            if (holder_manager_.linearTrajHolder().eraseByTrajId(traj_id)) {
                cleaned_count++;
                RCLCPP_DEBUG(node_->get_logger(), 
                           "[GraspModule::init] Cleaned up unselected trajectory: traj_id=%d", 
                           traj_id);
            }
        }
    }
    
    RCLCPP_INFO(node_->get_logger(), 
               "[GraspModule::init] Step 4: Cleaned %zu unselected trajectories, kept %zu selected",
               cleaned_count, selected_traj_ids.size());

    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Initialization Module: Complete Selection");
    
    result.success = true;
    RCLCPP_INFO(node_->get_logger(), 
               "[GraspModule::init] Completed: %zu objects, %zu plan messages",
               result.object_ik_sorted.size(), result.plan_msgs.size());
    
    return result;
}

GraspModuleResult GraspModule::evaluate(
    const g1_interfaces::msg::ActionInfo& action_info,
    const g1_interfaces::msg::ActionComp& action_comp,
    const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
    const std::vector<double>& q_current,
    const std::string& arm_num,
    FeedbackCallback feedback_cb
) {
    GraspModuleResult result;
    result.success = false;
    result.arm_num = arm_num;
    
    RCLCPP_INFO(node_->get_logger(), 
               "[GraspModule::evaluate] Starting with %zu targets, arm=%s, arm_num=%s",
               plan_targets.size(), action_comp.arm.c_str(), arm_num.c_str());
    
    g1_interfaces::msg::ObjectInfo dummy_obj;
    
    // ========== Step 1: 从 plan_targets 提取 Task 指定的物体 ID ==========
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Evaluation Module: Extracting target object IDs");
    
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
               "[GraspModule::evaluate] Target objects: %zu", target_object_ids.size());
    
    // ========== Step 2: 从 IK Holder 检索对应物体的 IK 解 (基于 PlanTarget 信息) ==========
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Evaluation Module: Start IK Check (PlanTarget-based)");
    
    // V3.1: 首先从 linearTrajHolder 获取 INIT 阶段选中的变体
    // 这样可以确保 EVALUATE 使用与 INIT 相同的 combo
    // V4.0: 同时从 linearTrajHolder 提取 q_offset (SEG2 endpoint = q_offset)
    //        因为 V4.0 不再在 ikJointsHolder 中存储 offset IK
    constexpr int32_t INIT_STAGE_ID = 1;
    std::map<int32_t, std::string> selected_variants;  // object_id -> "target_variant_offset_variant"
    std::map<int32_t, std::vector<double>> traj_q_offsets;  // object_id -> q_offset (from linearTrajHolder)
    
    // 遍历 linearTrajHolder 查找 GRASP 类型的 SEG1/SEG2 轨迹
    RCLCPP_INFO(node_->get_logger(),
        "[GraspModule::evaluate] Scanning linearTrajHolder for selected variants + q_offset...");
    for (const auto& [traj_id, entry] : holder_manager_.linearTrajHolder().getAllEntries()) {
        RCLCPP_DEBUG(node_->get_logger(),
            "[GraspModule::evaluate] linearTrajHolder entry: traj_id=%d, obj=%d, type=%s, seg=%d, variant='%s', stage_id=%d",
            traj_id, entry.getObjectId(), entry.getActionType().c_str(), 
            entry.comp.traj_segment.segment_type, entry.pose_variant.c_str(), entry.getStageId());
        
        if (entry.getActionType() != "GRASP") continue;
        int32_t obj_id = entry.getObjectId();
        
        // SEG1: offset → target  →  记录 variant
        if (entry.comp.traj_segment.segment_type == g1_interfaces::msg::TrajSegment::LINEAR_SEG1) {
            if (selected_variants.find(obj_id) == selected_variants.end()) {
                selected_variants[obj_id] = entry.pose_variant;
                RCLCPP_INFO(node_->get_logger(),
                    "[GraspModule::evaluate] Found INIT selected variant for object %d: '%s' (traj_id=%d)",
                    obj_id, entry.pose_variant.c_str(), traj_id);
            }
        }
        
        // SEG2: target → offset  →  endpoint = q_offset
        if (entry.comp.traj_segment.segment_type == g1_interfaces::msg::TrajSegment::LINEAR_SEG2) {
            if (traj_q_offsets.find(obj_id) == traj_q_offsets.end()) {
                // q_traj_end of SEG2 = q_offset
                if (!entry.data.q_traj_end.empty()) {
                    traj_q_offsets[obj_id] = std::vector<double>(
                        entry.data.q_traj_end.begin(), entry.data.q_traj_end.end());
                    RCLCPP_INFO(node_->get_logger(),
                        "[GraspModule::evaluate] V4.0: Extracted q_offset for object %d from SEG2 endpoint (traj_id=%d, %zu joints)",
                        obj_id, traj_id, traj_q_offsets[obj_id].size());
                }
            }
        }
    }
    
    RCLCPP_INFO(node_->get_logger(),
        "[GraspModule::evaluate] Found %zu objects with selected variants, %zu with q_offsets",
        selected_variants.size(), traj_q_offsets.size());
    
    // 直接遍历 plan_targets，使用完整检索条件获取 IK
    // 检索条件: object_id + stage_id + action_type + arm + pose_type + pose_variant
    for (const auto& target : plan_targets) {
        // 只处理 grasp 类型的目标
        if (target.action_type != "grasp" && target.action_type != "GRASP") {
            continue;
        }
        
        // 确定使用哪只手臂
        std::string arm = target.arm.empty() ? action_comp.arm : target.arm;
        
        // V3.1: 获取选中的变体 (格式: "target_variant_offset_variant")
        std::string selected_target_variant = "original";
        std::string selected_offset_variant = "original";
        auto it = selected_variants.find(target.object_info.object_id);
        if (it != selected_variants.end() && !it->second.empty()) {
            // 解析 "target_offset" 格式
            std::string pose_variant = it->second;
            size_t underscore_pos = pose_variant.find('_');
            if (underscore_pos != std::string::npos) {
                selected_target_variant = pose_variant.substr(0, underscore_pos);
                selected_offset_variant = pose_variant.substr(underscore_pos + 1);
            }
            RCLCPP_INFO(node_->get_logger(),
                "[GraspModule::evaluate] Using INIT selected combo: target=%s, offset=%s",
                selected_target_variant.c_str(), selected_offset_variant.c_str());
        } else {
            RCLCPP_WARN(node_->get_logger(),
                "[GraspModule::evaluate] No selected variant found for object %d, using default 'original'",
                target.object_info.object_id);
        }
        
        // 使用完整检索条件获取该物体的所有 grasp IK
        auto ik_entries = holder_manager_.ikJointsHolder().findAllByObjectAndAction(
            INIT_STAGE_ID,
            target.object_info.object_id,
            "GRASP",
            arm
        );
        
        if (ik_entries.empty()) {
            RCLCPP_WARN(node_->get_logger(), 
                       "[GraspModule::evaluate] No IK found for object %d, arm=%s",
                       target.object_info.object_id, arm.c_str());
            continue;
        }
        
        // 从 IK entries 构建 ObjectIKSorted (简化版，只填充 grasp 相关字段)
        g1_interfaces::msg::ObjectIKSorted ik_sorted;
        ik_sorted.object_info = target.object_info;
        ik_sorted.action_info = action_info;
        ik_sorted.action_comp = action_comp;
        ik_sorted.action_comp.arm = arm;
        ik_sorted.ik_success = true;
        
        // V3.1: 从 IK entries 中提取匹配选中变体的 grasp target
        // V4.0: offset 从 linearTrajHolder 获取，不从 ikJointsHolder
        for (const auto& ik_entry : ik_entries) {
            if (ik_entry.pose_type == "target" && ik_entry.pose_variant == selected_target_variant) {
                ik_sorted.q_grasp_target = ik_entry.data.positions;
                ik_sorted.grasp_target_variant = ik_entry.pose_variant;
                ik_sorted.ik_grasp_target_comp = ik_entry.cost;
            }
        }
        
        // V4.0: 从 linearTrajHolder 提取的 q_offset (SEG2 endpoint)
        auto traj_offset_it = traj_q_offsets.find(target.object_info.object_id);
        if (traj_offset_it != traj_q_offsets.end() && !traj_offset_it->second.empty()) {
            ik_sorted.q_grasp_offset.assign(
                traj_offset_it->second.begin(), traj_offset_it->second.end());
            ik_sorted.grasp_offset_variant = selected_offset_variant;
            // offset 无独立 IK cost (由 Cartesian path 产生，不是独立求解)
            // 保持 ik_grasp_offset_comp 默认值 (cost=0)
            RCLCPP_INFO(node_->get_logger(),
                "[GraspModule::evaluate] V4.0: Object %d: q_offset from linearTrajHolder (%zu joints)",
                target.object_info.object_id, ik_sorted.q_grasp_offset.size());
        }
        
        // 检查是否获取到完整的 grasp IK (target + offset)
        if (ik_sorted.q_grasp_target.empty() || ik_sorted.q_grasp_offset.empty()) {
            RCLCPP_WARN(node_->get_logger(), 
                       "[GraspModule::evaluate] Incomplete IK for object %d (target=%zu, offset=%zu) "
                       "with selected variants (target=%s, offset=%s)",
                       target.object_info.object_id, 
                       ik_sorted.q_grasp_target.size(), 
                       ik_sorted.q_grasp_offset.size(),
                       selected_target_variant.c_str(),
                       selected_offset_variant.c_str());
            continue;
        }
        
        // 计算 grasp 总代价
        ik_sorted.grasp_total_cost = ik_sorted.ik_grasp_target_comp.cost_total + 
                                     ik_sorted.ik_grasp_offset_comp.cost_total;
        ik_sorted.sort_cost = ik_sorted.grasp_total_cost;
        
        result.object_ik_sorted.push_back(ik_sorted);
        
        RCLCPP_INFO(node_->get_logger(), 
                   "[GraspModule::evaluate] Retrieved IK for object %d, arm=%s, variant=%s_%s",
                   target.object_info.object_id, arm.c_str(), 
                   ik_sorted.grasp_target_variant.c_str(),
                   ik_sorted.grasp_offset_variant.c_str());
    }
    
    if (result.object_ik_sorted.empty()) {
        result.error_msg = "No IK solutions found for target objects";
        RCLCPP_ERROR(node_->get_logger(), "[GraspModule::evaluate] %s", result.error_msg.c_str());
        return result;
    }
    
    RCLCPP_INFO(node_->get_logger(), 
               "[GraspModule::evaluate] Found %zu IK solutions for target objects",
               result.object_ik_sorted.size());
    
    // ========== Step 3: 根据 arm_num 决定规划模式 ==========
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Evaluation Module: Start Final Planning (" + arm_num + " mode)");
    
    if (arm_num == "multi") {
        // ========== Multi Arm 模式: 双臂 14DOF 融合规划 ==========
        RCLCPP_INFO(node_->get_logger(), "[GraspModule::evaluate] Multi-arm mode: 14DOF planning");
        
        // V2.4: 从 14DOF q_current 拆分左右臂
        if (q_current.size() != 14) {
            result.error_msg = "Multi-arm mode requires 14DOF q_current (got " + 
                               std::to_string(q_current.size()) + ")";
            RCLCPP_ERROR(node_->get_logger(), "[GraspModule::evaluate] %s", result.error_msg.c_str());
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
            RCLCPP_ERROR(node_->get_logger(), "[GraspModule::evaluate] %s", result.error_msg.c_str());
            return result;
        }
        
        // 提取左右臂的 offset 和 target IK
        std::vector<double> q_offset_left(left_ik->q_grasp_offset.begin(), left_ik->q_grasp_offset.end());
        std::vector<double> q_target_left(left_ik->q_grasp_target.begin(), left_ik->q_grasp_target.end());
        std::vector<double> q_offset_right(right_ik->q_grasp_offset.begin(), right_ik->q_grasp_offset.end());
        std::vector<double> q_target_right(right_ik->q_grasp_target.begin(), right_ik->q_grasp_target.end());
        
        // 调用 planEvaluateDualArm() 进行 14DOF 规划
        auto plan_msgs = path_planning_->planEvaluateDualArm(
            "GRASP",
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
                   "[GraspModule::evaluate] 14DOF planning completed with %zu messages",
                   plan_msgs.size());
        
    } else {
        // ========== Single Arm 模式: 单臂 7DOF 规划 ==========
        RCLCPP_INFO(node_->get_logger(), "[GraspModule::evaluate] Single-arm mode: 7DOF planning");
        
        for (const auto& ik_sorted : result.object_ik_sorted) {
            if (!ik_sorted.ik_success) {
                continue;
            }
            
            // 使用新的 grasp 专用字段
            std::vector<double> q_offset(ik_sorted.q_grasp_offset.begin(), ik_sorted.q_grasp_offset.end());
            std::vector<double> q_target(ik_sorted.q_grasp_target.begin(), ik_sorted.q_grasp_target.end());
            
            // 确定使用哪只手臂
            std::string arm = object_arm_map[ik_sorted.object_info.object_id];
            if (arm.empty()) {
                arm = action_comp.arm;
            }
          
            // 调用 semantic_pathPlanning.planEvaluate (传入 arm_num 和 variant)
            auto plan_msgs = path_planning_->planEvaluate(
                "GRASP",
                arm,
                action_comp.stage,
                q_current,
                q_offset,
                q_target,
                ik_sorted.object_info,
                action_info,
                arm_num,  // 传入 arm_num 决定存入哪个 holder
                ik_sorted.grasp_target_variant,  // target variant
                ik_sorted.grasp_offset_variant   // offset variant
            );
            
            for (const auto& msg : plan_msgs) {
                result.plan_msgs.push_back(msg);
            }
        }
    }
    
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Evaluation Module: Complete Final Planning");
    
    result.success = true;
    RCLCPP_INFO(node_->get_logger(), 
               "[GraspModule::evaluate] Completed with %zu plan messages (arm_num=%s)",
               result.plan_msgs.size(), arm_num.c_str());
    
    return result;
}

void GraspModule::sendFeedback(
    FeedbackCallback& cb,
    const g1_interfaces::msg::ObjectInfo& object_info,
    const std::string& info
) {
    if (cb) {
        cb(createPlanStatus(object_info, info));
    }
    RCLCPP_INFO(node_->get_logger(), "[GraspModule] %s", info.c_str());
}

g1_interfaces::msg::PlanStatus GraspModule::createPlanStatus(
    const g1_interfaces::msg::ObjectInfo& object_info,
    const std::string& info
) {
    g1_interfaces::msg::PlanStatus status;
    status.object_info = object_info;
    status.info = info;
    return status;
}

GraspModuleResult GraspModule::initMultiArm(
    const g1_interfaces::msg::ActionInfo& action_info,
    const g1_interfaces::msg::ActionComp& action_comp,
    const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
    const std::vector<double>& q_current_14dof,
    FeedbackCallback feedback_cb
) {
    GraspModuleResult result;
    result.success = false;
    
    RCLCPP_INFO(node_->get_logger(), 
               "[GraspModule::initMultiArm] Starting dual-arm init with %zu targets",
               plan_targets.size());
    
    g1_interfaces::msg::ObjectInfo dummy_obj;
    
    // ========================================================================
    // Step 0: 检查输入并分割 14DOF 关节
    // ========================================================================
    if (q_current_14dof.size() != 14) {
        result.error_msg = "Multi mode requires 14DOF q_current, got " + 
                          std::to_string(q_current_14dof.size());
        RCLCPP_ERROR(node_->get_logger(), "[GraspModule::initMultiArm] %s", result.error_msg.c_str());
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
               "[GraspModule::initMultiArm] Split targets: left=%zu, right=%zu",
               left_targets.size(), right_targets.size());
    
    // ========================================================================
    // Step 1: 顺序求解左臂 IK (不能并行!)
    // ========================================================================
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Initialization Module (Multi): Start LEFT arm IK Solving");
    
    std::vector<ObjectGraspCombosResult> left_combos;
    if (!left_targets.empty()) {
        try {
            auto left_comp = action_comp;
            left_comp.arm = "LEFT";
            left_combos = ik_optimal_->solveAllGraspCombos(
                left_targets, action_info, left_comp.stage, "LEFT", q_current_left, ik_solve_mode_);
            RCLCPP_INFO(node_->get_logger(), 
                       "[GraspModule::initMultiArm] LEFT arm IK solved for %zu objects",
                       left_combos.size());
        } catch (const std::exception& e) {
            RCLCPP_WARN(node_->get_logger(), 
                       "[GraspModule::initMultiArm] LEFT arm IK failed: %s", e.what());
        }
    }
    
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Initialization Module (Multi): Complete LEFT arm IK Solving");
    
    // ========================================================================
    // Step 2: 顺序求解右臂 IK (在左臂完成后才开始!)
    // ========================================================================
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Initialization Module (Multi): Start RIGHT arm IK Solving");
    
    std::vector<ObjectGraspCombosResult> right_combos;
    if (!right_targets.empty()) {
        try {
            auto right_comp = action_comp;
            right_comp.arm = "RIGHT";
            right_combos = ik_optimal_->solveAllGraspCombos(
                right_targets, action_info, right_comp.stage, "RIGHT", q_current_right, ik_solve_mode_);
            RCLCPP_INFO(node_->get_logger(), 
                       "[GraspModule::initMultiArm] RIGHT arm IK solved for %zu objects",
                       right_combos.size());
        } catch (const std::exception& e) {
            RCLCPP_WARN(node_->get_logger(), 
                       "[GraspModule::initMultiArm] RIGHT arm IK failed: %s", e.what());
        }
    }
    
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Initialization Module (Multi): Complete RIGHT arm IK Solving");
    
    // ========================================================================
    // Step 3: 对左臂进行 Quick Planning
    // ========================================================================
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Initialization Module (Multi): Start LEFT arm Quick Planning");
    
    for (auto& obj_combos : left_combos) {
        if (obj_combos.combos.empty()) continue;
        
        for (auto& combo : obj_combos.combos) {
            if (!combo.combo_collision_free) continue;  // V4.0
            
            std::vector<double> q_target = combo.q_target;
            
            // V4.0: Cartesian Approach Planning (替代 linearPlanningOngoing)
            std::vector<double> q_offset;
            auto linear_pair = path_planning_->cartesianApproachOngoing(
                "GRASP", "LEFT", action_comp.stage,
                q_target, combo.approach_distance,
                obj_combos.object_info, action_info,
                "grasp_ongoing_" + combo.target_variant + "_" + combo.offset_variant,
                q_offset);
            combo.linear_plan_success = linear_pair.both_success();
            
            if (combo.linear_plan_success) {
                combo.q_offset = q_offset;
                combo.linear_seg1_traj_id = linear_pair.seg1_result.traj_id;
                combo.linear_seg2_traj_id = linear_pair.seg2_result.traj_id;
            }
            
            // Free Space Planning
            if (combo.linear_plan_success) {
                auto free_result = path_planning_->quickPlanningValidate(
                    "GRASP", "LEFT", action_comp.stage,
                    q_current_left, q_offset, obj_combos.object_info, action_info,
                    "current_to_grasp_offset_" + combo.target_variant + "_" + combo.offset_variant,
                    PlannerAlgorithm::RRT_CONNECT);
                combo.free_plan_success = free_result.success;
            }
        }
    }
    
    // ========================================================================
    // Step 4: 对右臂进行 Quick Planning
    // ========================================================================
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Initialization Module (Multi): Start RIGHT arm Quick Planning");
    
    for (auto& obj_combos : right_combos) {
        if (obj_combos.combos.empty()) continue;
        
        for (auto& combo : obj_combos.combos) {
            if (!combo.combo_collision_free) continue;  // V4.0
            
            std::vector<double> q_target = combo.q_target;
            
            // V4.0: Cartesian Approach Planning (替代 linearPlanningOngoing)
            std::vector<double> q_offset;
            auto linear_pair = path_planning_->cartesianApproachOngoing(
                "GRASP", "RIGHT", action_comp.stage,
                q_target, combo.approach_distance,
                obj_combos.object_info, action_info,
                "grasp_ongoing_" + combo.target_variant + "_" + combo.offset_variant,
                q_offset);
            combo.linear_plan_success = linear_pair.both_success();
            
            if (combo.linear_plan_success) {
                combo.q_offset = q_offset;
                combo.linear_seg1_traj_id = linear_pair.seg1_result.traj_id;
                combo.linear_seg2_traj_id = linear_pair.seg2_result.traj_id;
            }
            
            // Free Space Planning
            if (combo.linear_plan_success) {
                auto free_result = path_planning_->quickPlanningValidate(
                    "GRASP", "RIGHT", action_comp.stage,
                    q_current_right, q_offset, obj_combos.object_info, action_info,
                    "current_to_grasp_offset_" + combo.target_variant + "_" + combo.offset_variant,
                    PlannerAlgorithm::RRT_CONNECT);
                combo.free_plan_success = free_result.success;
            }
        }
    }
    
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Initialization Module (Multi): Complete Quick Planning");
    
    // ========================================================================
    // Step 5: 选择最佳 Combo 并构建结果
    // ========================================================================
    auto selectBestCombo = [this](std::vector<ObjectGraspCombosResult>& all_combos,
                                  const g1_interfaces::msg::ActionInfo& act_info,
                                  const std::string& arm,
                                  const std::string& stage) {
        std::vector<g1_interfaces::msg::ObjectIKSorted> ik_sorted_list;
        
        for (auto& obj_combos : all_combos) {
            const GraspComboIKResult* best_combo = nullptr;
            
            for (const auto& combo : obj_combos.combos) {
                if (combo.linear_plan_success && combo.free_plan_success) {
                    if (best_combo == nullptr || combo.total_ik_cost < best_combo->total_ik_cost) {
                        best_combo = &combo;
                    }
                }
            }
            
            g1_interfaces::msg::ObjectIKSorted ik_sorted;
            ik_sorted.object_info = obj_combos.object_info;
            ik_sorted.action_info = act_info;
            ik_sorted.action_comp.type = "GRASP";
            ik_sorted.action_comp.stage = stage;
            ik_sorted.action_comp.arm = arm;
            
            if (best_combo != nullptr) {
                ik_sorted.ik_success = true;
                ik_sorted.grasp_target_variant = best_combo->target_variant;
                ik_sorted.grasp_offset_variant = best_combo->offset_variant;
                ik_sorted.q_grasp_target.assign(best_combo->q_target.begin(), best_combo->q_target.end());
                ik_sorted.q_grasp_offset.assign(best_combo->q_offset.begin(), best_combo->q_offset.end());
                ik_sorted.ik_grasp_target_comp = best_combo->ik_target_comp;
                ik_sorted.ik_grasp_offset_comp = best_combo->ik_offset_comp;
                ik_sorted.grasp_total_cost = best_combo->total_ik_cost;
                ik_sorted.sort_cost = best_combo->total_ik_cost;
                
                RCLCPP_INFO(node_->get_logger(), 
                           "[GraspModule::initMultiArm] %s arm Object %d: Selected combo (%s, %s), cost=%.4f",
                           arm.c_str(), obj_combos.object_info.object_id,
                           best_combo->target_variant.c_str(), best_combo->offset_variant.c_str(),
                           best_combo->total_ik_cost);
            } else {
                ik_sorted.ik_success = false;
                ik_sorted.sort_cost = std::numeric_limits<double>::max();
                RCLCPP_WARN(node_->get_logger(), 
                           "[GraspModule::initMultiArm] %s arm Object %d: No valid combo found",
                           arm.c_str(), obj_combos.object_info.object_id);
            }
            
            ik_sorted_list.push_back(ik_sorted);
        }
        
        return ik_sorted_list;
    };
    
    // 选择左臂最佳 combo
    auto left_ik_sorted = selectBestCombo(left_combos, action_info, "LEFT", action_comp.stage);
    // 选择右臂最佳 combo
    auto right_ik_sorted = selectBestCombo(right_combos, action_info, "RIGHT", action_comp.stage);
    
    // 合并结果
    for (const auto& ik : left_ik_sorted) {
        result.object_ik_sorted.push_back(ik);
    }
    for (const auto& ik : right_ik_sorted) {
        result.object_ik_sorted.push_back(ik);
    }
    
    sendFeedback(feedback_cb, dummy_obj, 
                "INFO - Grasping Initialization Module (Multi): Complete");
    
    result.success = true;
    RCLCPP_INFO(node_->get_logger(), 
               "[GraspModule::initMultiArm] Completed: left=%zu, right=%zu IK results",
               left_ik_sorted.size(), right_ik_sorted.size());
    
    return result;
}

}  // namespace executor
}  // namespace g1_motion
