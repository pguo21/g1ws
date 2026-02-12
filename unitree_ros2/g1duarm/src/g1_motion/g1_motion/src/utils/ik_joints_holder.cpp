/**
 * @file ik_joints_holder.cpp
 * @brief IK 关节缓存管理实现
 * 
 * 对应文档 0.5 ikJoints_Holder
 * 
 * @version 1.2
 * @date 2026-02-04
 * @note v1.2 - 重构存储结构，使用 q_sol_id 作为主键（符合文档要求）
 *       v1.1 - 更新 toObjectIKSorted() 适配新的 grasp/place 分离结构
 */

#include "g1_motion/executor/ik_joints_holder.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <utility>  // for std::pair

namespace g1_motion {
namespace executor {

// ============================================================
// IKJointsHolderEntry 实现
// ============================================================

/**
 * @brief 转换为 ObjectIKSorted 消息 (部分填充)
 * 
 * @note IKJointsHolderEntry 存储的是单个 IK 解，而 ObjectIKSorted 现在
 *       包含完整的 grasp+place 多解结构。此方法只填充基础字段和 deprecated 字段，
 *       完整的 ObjectIKSorted 应由 SemanticIKOptimal::solve() 直接构建。
 */
g1_interfaces::msg::ObjectIKSorted IKJointsHolderEntry::toObjectIKSorted() const {
    g1_interfaces::msg::ObjectIKSorted msg;
    
    msg.ik_success = true;
    msg.object_info = object_info;
    msg.action_info = action_info;
    msg.action_comp = action_comp;
    msg.q_sol_id = q_sol_id;
    
    // 填充 deprecated 字段 (向后兼容)
    msg.q_offset = data.positions;
    msg.q_target = data.positions;
    msg.ik_offset_comp = cost;
    msg.ik_target_comp = cost;
    
    // 根据 action_type 填充对应的新字段
    std::string type = action_comp.type;
    std::transform(type.begin(), type.end(), type.begin(), ::tolower);
    
    if (type == "grasp") {
        // 作为 grasp target 填充
        msg.grasp_target_variant = "original";
        msg.grasp_offset_variant = "original";
        msg.q_grasp_target = data.positions;
        msg.q_grasp_offset = data.positions;
        msg.ik_grasp_target_comp = cost;
        msg.ik_grasp_offset_comp = cost;
        msg.grasp_total_cost = cost.cost_total * 2;  // 估算值
    } else if (type == "place") {
        // 作为 place target 填充
        msg.q_place_target = data.positions;
        msg.q_place_offset = data.positions;
        msg.ik_place_target_comp = cost;
        msg.ik_place_offset_comp = cost;
        msg.place_total_cost = cost.cost_total * 2;  // 估算值
    }
    
    msg.sort_cost = cost.cost_total;
    
    return msg;
}

// ============================================================
// IKJointsHolder 实现
// ============================================================

IKHolderKey IKJointsHolder::makeKey(const IKJointsHolderEntry& entry) const {
    IKHolderKey key;
    // action_INFO
    key.stage_id = entry.getStageId();
    key.op_id = entry.getOpId();
    // object_INFO
    key.object_id = entry.getObjectId();
    // action_COMP (完整)
    key.action_type = entry.action_comp.type;
    key.action_stage = entry.action_comp.stage;
    key.arm = entry.action_comp.arm;
    // 扩展字段
    key.pose_type = entry.pose_type;
    key.pose_variant = entry.pose_variant;
    return key;
}

int32_t IKJointsHolder::add(const IKJointsHolderEntry& entry) {
    IKJointsHolderEntry new_entry = entry;
    int32_t q_sol_id = next_q_sol_id_++;
    new_entry.q_sol_id = q_sol_id;
    
    // 以 q_sol_id 作为主键存储（文档要求 q_sol_id 唯一）
    entries_[q_sol_id] = new_entry;
    
    return q_sol_id;
}

std::optional<IKJointsHolderEntry> IKJointsHolder::findById(int32_t q_sol_id) const {
    auto it = entries_.find(q_sol_id);
    if (it != entries_.end()) {
        return it->second;
    }
    return std::nullopt;
}

std::optional<IKJointsHolderEntry> IKJointsHolder::find(
    int32_t stage_id,
    int32_t object_id,
    const std::string& action_type
) const {
    for (const auto& pair : entries_) {
        const auto& entry = pair.second;
        if (entry.action_info.stage_id == stage_id &&
            entry.object_info.object_id == object_id &&
            entry.action_comp.type == action_type) {
            return entry;
        }
    }
    return std::nullopt;
}

std::optional<IKJointsHolderEntry> IKJointsHolder::findByPlanTarget(
    int32_t stage_id,
    int32_t object_id,
    const std::string& action_type,
    const std::string& arm,
    const std::string& pose_type,
    const std::string& pose_variant
) const {
    for (const auto& pair : entries_) {
        const auto& entry = pair.second;
        if (entry.action_info.stage_id == stage_id &&
            entry.object_info.object_id == object_id &&
            entry.action_comp.type == action_type &&
            entry.action_comp.arm == arm &&
            entry.pose_type == pose_type &&
            entry.pose_variant == pose_variant) {
            return entry;
        }
    }
    return std::nullopt;
}

std::vector<IKJointsHolderEntry> IKJointsHolder::findAllByObjectAndAction(
    int32_t stage_id,
    int32_t object_id,
    const std::string& action_type,
    const std::string& arm
) const {
    std::vector<IKJointsHolderEntry> result;
    for (const auto& pair : entries_) {
        const auto& entry = pair.second;
        if (entry.action_info.stage_id == stage_id &&
            entry.object_info.object_id == object_id &&
            entry.action_comp.type == action_type &&
            entry.action_comp.arm == arm) {
            result.push_back(entry);
        }
    }
    return result;
}

int32_t IKJointsHolder::addFromObjectIKSorted(
    const g1_interfaces::msg::ObjectIKSorted& ik_sorted,
    const std::string& action_type
) {
    if (!ik_sorted.ik_success) {
        return -1;  // 不存储失败的 IK 结果
    }
    
    IKJointsHolderEntry entry;
    
    // 填充 INFO
    entry.object_info = ik_sorted.object_info;
    entry.action_info = ik_sorted.action_info;
    entry.action_comp = ik_sorted.action_comp;
    entry.action_comp.type = action_type;  // 确保 action_type 正确
    
    // 根据 action_type 填充 data 和 cost
    std::string type = action_type;
    std::transform(type.begin(), type.end(), type.begin(), ::tolower);
    
    if (type == "grasp") {
        // 存储 grasp offset (作为 FREE_SPACE 规划的目标点)
        entry.data.joint_names = {"joint1", "joint2", "joint3", "joint4", "joint5", "joint6", "joint7"};
        entry.data.positions.assign(ik_sorted.q_grasp_offset.begin(), ik_sorted.q_grasp_offset.end());
        entry.cost = ik_sorted.ik_grasp_offset_comp;
        entry.cost.cost_total = ik_sorted.grasp_total_cost;
    } else if (type == "place") {
        // 存储 place offset
        entry.data.joint_names = {"joint1", "joint2", "joint3", "joint4", "joint5", "joint6", "joint7"};
        entry.data.positions.assign(ik_sorted.q_place_offset.begin(), ik_sorted.q_place_offset.end());
        entry.cost = ik_sorted.ik_place_offset_comp;
        entry.cost.cost_total = ik_sorted.place_total_cost;
    } else {
        return -1;  // 不支持的 action_type
    }
    
    return add(entry);
}

std::vector<IKJointsHolderEntry> IKJointsHolder::getByStage(int32_t stage_id) const {
    std::vector<IKJointsHolderEntry> result;
    for (const auto& pair : entries_) {
        if (pair.second.action_info.stage_id == stage_id) {
            result.push_back(pair.second);
        }
    }
    return result;
}

std::vector<g1_interfaces::msg::ObjectIKSorted> IKJointsHolder::getObjectIKSortedByStage(
    int32_t stage_id
) const {
    std::vector<g1_interfaces::msg::ObjectIKSorted> result;
    
    // 按 object_id + arm 分组（不同 arm 应该分开）
    std::map<std::pair<int32_t, std::string>, std::vector<IKJointsHolderEntry>> grouped;
    for (const auto& pair : entries_) {
        const auto& entry = pair.second;
        if (entry.action_info.stage_id == stage_id) {
            auto key = std::make_pair(entry.object_info.object_id, entry.action_comp.arm);
            grouped[key].push_back(entry);
        }
    }
    
    // 为每个物体+arm 组合聚合 IK 结果
    for (const auto& [group_key, entries] : grouped) {
        g1_interfaces::msg::ObjectIKSorted ik_sorted;
        ik_sorted.ik_success = true;
        
        double grasp_target_cost = 0.0;
        double grasp_offset_cost = 0.0;
        double place_target_cost = 0.0;
        double place_offset_cost = 0.0;
        bool has_grasp = false;
        bool has_place = false;
        
        for (const auto& entry : entries) {
            // 复制基础信息 (从第一条)
            if (ik_sorted.object_info.object_id == 0) {
                ik_sorted.object_info = entry.object_info;
                ik_sorted.action_info = entry.action_info;
                ik_sorted.action_comp = entry.action_comp;
            }
            
            std::string type = entry.action_comp.type;
            std::transform(type.begin(), type.end(), type.begin(), ::tolower);
            
            if (type == "grasp") {
                has_grasp = true;
                // 根据 pose_type 和 pose_variant 正确填充
                if (entry.pose_type == "target") {
                    ik_sorted.q_grasp_target = entry.data.positions;
                    ik_sorted.ik_grasp_target_comp = entry.cost;
                    ik_sorted.grasp_target_variant = entry.pose_variant;
                    grasp_target_cost = entry.cost.cost_total;
                } else if (entry.pose_type == "offset") {
                    ik_sorted.q_grasp_offset = entry.data.positions;
                    ik_sorted.ik_grasp_offset_comp = entry.cost;
                    ik_sorted.grasp_offset_variant = entry.pose_variant;
                    grasp_offset_cost = entry.cost.cost_total;
                }
            } else if (type == "place") {
                has_place = true;
                if (entry.pose_type == "target") {
                    ik_sorted.q_place_target = entry.data.positions;
                    ik_sorted.ik_place_target_comp = entry.cost;
                    ik_sorted.place_target_variant = entry.pose_variant;  // V3.5
                    place_target_cost = entry.cost.cost_total;
                } else if (entry.pose_type == "offset") {
                    ik_sorted.q_place_offset = entry.data.positions;
                    ik_sorted.ik_place_offset_comp = entry.cost;
                    ik_sorted.place_offset_variant = entry.pose_variant;  // V3.5
                    place_offset_cost = entry.cost.cost_total;
                }
            }
        }
        
        ik_sorted.grasp_total_cost = grasp_target_cost + grasp_offset_cost;
        ik_sorted.place_total_cost = place_target_cost + place_offset_cost;
        ik_sorted.sort_cost = ik_sorted.grasp_total_cost + ik_sorted.place_total_cost;
        
        // 兼容旧接口
        if (has_grasp) {
            ik_sorted.q_offset = ik_sorted.q_grasp_offset;
            ik_sorted.q_target = ik_sorted.q_grasp_target;
            ik_sorted.ik_offset_comp = ik_sorted.ik_grasp_offset_comp;
            ik_sorted.ik_target_comp = ik_sorted.ik_grasp_target_comp;
        } else if (has_place) {
            ik_sorted.q_offset = ik_sorted.q_place_offset;
            ik_sorted.q_target = ik_sorted.q_place_target;
            ik_sorted.ik_offset_comp = ik_sorted.ik_place_offset_comp;
            ik_sorted.ik_target_comp = ik_sorted.ik_place_target_comp;
        }
        
        result.push_back(ik_sorted);
    }
    
    // 按 sort_cost 排序
    std::sort(result.begin(), result.end(),
        [](const g1_interfaces::msg::ObjectIKSorted& a,
           const g1_interfaces::msg::ObjectIKSorted& b) {
            return a.sort_cost < b.sort_cost;
        });
    
    return result;
}

std::vector<g1_interfaces::msg::ObjectIKSorted> IKJointsHolder::getObjectIKSortedByStageAndArm(
    int32_t stage_id,
    const std::string& arm
) const {
    std::vector<g1_interfaces::msg::ObjectIKSorted> result;
    
    // 按 object_id 分组（只过滤匹配的 stage_id + arm）
    std::map<int32_t, std::vector<IKJointsHolderEntry>> grouped;
    for (const auto& pair : entries_) {
        const auto& entry = pair.second;
        if (entry.action_info.stage_id == stage_id && 
            entry.action_comp.arm == arm) {
            grouped[entry.object_info.object_id].push_back(entry);
        }
    }
    
    // 为每个物体聚合 IK 结果（复用现有逻辑）
    for (const auto& [obj_id, entries] : grouped) {
        g1_interfaces::msg::ObjectIKSorted ik_sorted;
        ik_sorted.ik_success = true;
        
        double grasp_target_cost = 0.0;
        double grasp_offset_cost = 0.0;
        double place_target_cost = 0.0;
        double place_offset_cost = 0.0;
        bool has_grasp = false;
        bool has_place = false;
        
        for (const auto& entry : entries) {
            // 复制基础信息 (从第一条)
            if (ik_sorted.object_info.object_id == 0) {
                ik_sorted.object_info = entry.object_info;
                ik_sorted.action_info = entry.action_info;
                ik_sorted.action_comp = entry.action_comp;
            }
            
            std::string type = entry.action_comp.type;
            std::transform(type.begin(), type.end(), type.begin(), ::tolower);
            
            if (type == "grasp") {
                has_grasp = true;
                if (entry.pose_type == "target") {
                    ik_sorted.q_grasp_target = entry.data.positions;
                    ik_sorted.ik_grasp_target_comp = entry.cost;
                    ik_sorted.grasp_target_variant = entry.pose_variant;
                    grasp_target_cost = entry.cost.cost_total;
                } else if (entry.pose_type == "offset") {
                    ik_sorted.q_grasp_offset = entry.data.positions;
                    ik_sorted.ik_grasp_offset_comp = entry.cost;
                    ik_sorted.grasp_offset_variant = entry.pose_variant;
                    grasp_offset_cost = entry.cost.cost_total;
                }
            } else if (type == "place") {
                has_place = true;
                if (entry.pose_type == "target") {
                    ik_sorted.q_place_target = entry.data.positions;
                    ik_sorted.ik_place_target_comp = entry.cost;
                    ik_sorted.place_target_variant = entry.pose_variant;  // V3.5
                    place_target_cost = entry.cost.cost_total;
                } else if (entry.pose_type == "offset") {
                    ik_sorted.q_place_offset = entry.data.positions;
                    ik_sorted.ik_place_offset_comp = entry.cost;
                    ik_sorted.place_offset_variant = entry.pose_variant;  // V3.5
                    place_offset_cost = entry.cost.cost_total;
                }
            }
        }
        
        ik_sorted.grasp_total_cost = grasp_target_cost + grasp_offset_cost;
        ik_sorted.place_total_cost = place_target_cost + place_offset_cost;
        ik_sorted.sort_cost = ik_sorted.grasp_total_cost + ik_sorted.place_total_cost;
        
        // 兼容旧接口
        if (has_grasp) {
            ik_sorted.q_offset = ik_sorted.q_grasp_offset;
            ik_sorted.q_target = ik_sorted.q_grasp_target;
            ik_sorted.ik_offset_comp = ik_sorted.ik_grasp_offset_comp;
            ik_sorted.ik_target_comp = ik_sorted.ik_grasp_target_comp;
        } else if (has_place) {
            ik_sorted.q_offset = ik_sorted.q_place_offset;
            ik_sorted.q_target = ik_sorted.q_place_target;
            ik_sorted.ik_offset_comp = ik_sorted.ik_place_offset_comp;
            ik_sorted.ik_target_comp = ik_sorted.ik_place_target_comp;
        }
        
        result.push_back(ik_sorted);
    }
    
    // 按 sort_cost 排序
    std::sort(result.begin(), result.end(),
        [](const g1_interfaces::msg::ObjectIKSorted& a,
           const g1_interfaces::msg::ObjectIKSorted& b) {
            return a.sort_cost < b.sort_cost;
        });
    
    return result;
}

std::vector<IKJointsHolderEntry> IKJointsHolder::getSortedByCost(int32_t stage_id) const {
    auto entries = getByStage(stage_id);
    
    // 按 cost_total 升序排序
    std::sort(entries.begin(), entries.end(),
        [](const IKJointsHolderEntry& a, const IKJointsHolderEntry& b) {
            return a.cost.cost_total < b.cost.cost_total;
        });
    
    return entries;
}

bool IKJointsHolder::exportToCSV(int32_t stage_id, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    // CSV 头
    file << "q_sol_id,stage_id,op_id,object_id,object_class_name,object_class_type,"
         << "action_type,action_stage,arm,pose_type,pose_variant,"
         << "cost_total,cost_displ,cost_limit,cost_manip,cost_flip,"
         << "joint_names,positions\n";
    
    for (const auto& pair : entries_) {
        const auto& e = pair.second;
        if (e.action_info.stage_id == stage_id) {
            
            // 基础信息
            file << e.q_sol_id << ","
                 << e.getStageId() << ","
                 << e.getOpId() << ","
                 << e.getObjectId() << ","
                 << e.object_info.object_class.name << ","
                 << e.object_info.object_class.type << ","
                 << e.action_comp.type << ","
                 << e.action_comp.stage << ","
                 << e.action_comp.arm << ","
                 << e.pose_type << ","
                 << e.pose_variant << ",";
            
            // 代价
            file << e.cost.cost_total << ","
                 << e.cost.cost_displ << ","
                 << e.cost.cost_limit << ","
                 << e.cost.cost_manip << ","
                 << e.cost.cost_flip << ",";
            
            // 关节名 (用 ; 分隔)
            file << "\"";
            for (size_t i = 0; i < e.data.joint_names.size(); ++i) {
                if (i > 0) file << ";";
                file << e.data.joint_names[i];
            }
            file << "\",";
            
            // 关节角 (用 ; 分隔)
            file << "\"";
            for (size_t i = 0; i < e.data.positions.size(); ++i) {
                if (i > 0) file << ";";
                file << e.data.positions[i];
            }
            file << "\"\n";
        }
    }
    
    file.close();
    return true;
}

void IKJointsHolder::clearStage(int32_t stage_id) {
    for (auto it = entries_.begin(); it != entries_.end();) {
        if (it->second.action_info.stage_id == stage_id) {
            it = entries_.erase(it);
        } else {
            ++it;
        }
    }
}

void IKJointsHolder::clearAll() {
    entries_.clear();
    next_q_sol_id_ = 1;
}

size_t IKJointsHolder::getStageCount(int32_t stage_id) const {
    size_t count = 0;
    for (const auto& pair : entries_) {
        if (pair.second.action_info.stage_id == stage_id) {
            ++count;
        }
    }
    return count;
}

}  // namespace executor
}  // namespace g1_motion
