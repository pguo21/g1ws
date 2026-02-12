/**
 * @file trajectory_holders.cpp
 * @brief 轨迹数据持有者实现
 * 
 * 对应文档 0.7-0.12 轨迹 Holder 模块
 * 
 * 注: IKJointsHolder 实现已独立到 ik_joints_holder.cpp
 * 
 * @version 2.4
 * @date 2026-02-02
 * @note v2.4 - 增加 TrajStatistics, init_temp_holder, 增强 CSV 导出
 */

#include "g1_motion/executor/trajectory_holders.hpp"
#include <fstream>
#include <sstream>
#include <cmath>
#include <algorithm>
#include <iomanip>

namespace g1_motion {
namespace executor {

// ============================================================
// TrajStatistics 实现
// ============================================================

TrajStatistics TrajStatistics::compute(const g1_interfaces::msg::TrajData& traj_data) {
    TrajStatistics stats;
    stats.num_points = static_cast<int32_t>(traj_data.points.size());
    
    if (traj_data.points.empty()) {
        return stats;
    }
    
    // 计算时长
    const auto& last_pt = traj_data.points.back();
    stats.duration = last_pt.time_from_start.sec + last_pt.time_from_start.nanosec * 1e-9;
    
    // 统计速度和加速度
    double sum_vel = 0.0;
    double sum_acc = 0.0;
    int vel_count = 0;
    int acc_count = 0;
    
    for (const auto& pt : traj_data.points) {
        // 速度统计
        for (double v : pt.velocities) {
            double abs_v = std::abs(v);
            stats.max_velocity = std::max(stats.max_velocity, abs_v);
            sum_vel += abs_v;
            vel_count++;
        }
        
        // 加速度统计
        for (double a : pt.accelerations) {
            double abs_a = std::abs(a);
            stats.max_acceleration = std::max(stats.max_acceleration, abs_a);
            sum_acc += abs_a;
            acc_count++;
        }
    }
    
    if (vel_count > 0) {
        stats.avg_velocity = sum_vel / vel_count;
    }
    if (acc_count > 0) {
        stats.avg_acceleration = sum_acc / acc_count;
    }
    
    return stats;
}

TrajStatistics TrajStatistics::compute(const trajectory_msgs::msg::JointTrajectory& trajectory) {
    TrajStatistics stats;
    stats.num_points = static_cast<int32_t>(trajectory.points.size());
    
    if (trajectory.points.empty()) {
        return stats;
    }
    
    // 计算时长
    const auto& last_pt = trajectory.points.back();
    stats.duration = last_pt.time_from_start.sec + last_pt.time_from_start.nanosec * 1e-9;
    
    // 统计速度和加速度
    double sum_vel = 0.0;
    double sum_acc = 0.0;
    int vel_count = 0;
    int acc_count = 0;
    
    for (const auto& pt : trajectory.points) {
        for (double v : pt.velocities) {
            double abs_v = std::abs(v);
            stats.max_velocity = std::max(stats.max_velocity, abs_v);
            sum_vel += abs_v;
            vel_count++;
        }
        
        for (double a : pt.accelerations) {
            double abs_a = std::abs(a);
            stats.max_acceleration = std::max(stats.max_acceleration, abs_a);
            sum_acc += abs_a;
            acc_count++;
        }
    }
    
    if (vel_count > 0) {
        stats.avg_velocity = sum_vel / vel_count;
    }
    if (acc_count > 0) {
        stats.avg_acceleration = sum_acc / acc_count;
    }
    
    return stats;
}

// ============================================================
// TrajHolderEntry 实现
// ============================================================

g1_interfaces::msg::PlanMsg TrajHolderEntry::toPlanMsg(
    bool success, 
    int32_t err_code,
    const std::string& error_msg
) const {
    g1_interfaces::msg::PlanMsg msg;
    
    msg.success = success;
    msg.err_code = err_code;
    msg.error_msg = error_msg;
    
    msg.object_info = info.object_info;
    msg.action_info = info.action_info;
    msg.action_comp = info.action_comp;
    
    msg.traj_id = info.traj_id;
    msg.traj_comp = comp;
    
    return msg;
}

// ============================================================
// TrajHolder 实现
// ============================================================

int32_t TrajHolder::add(const TrajHolderEntry& entry) {
    TrajHolderEntry new_entry = entry;
    int32_t traj_id = next_traj_id_++;
    new_entry.info.traj_id = traj_id;
    
    entries_[traj_id] = new_entry;
    return traj_id;
}

int32_t TrajHolder::addWithStats(TrajHolderEntry& entry,
                                  const std::string& planning_stage,
                                  const std::string& segment_name,
                                  bool is_stored) {
    // 计算统计信息
    TrajStatistics stats = TrajStatistics::compute(entry.data);
    
    // 填充 TrajComp 的扩展字段
    entry.comp.traj_duration = stats.duration;
    entry.comp.max_velocity = stats.max_velocity;
    entry.comp.avg_velocity = stats.avg_velocity;
    entry.comp.max_acceleration = stats.max_acceleration;
    entry.comp.avg_acceleration = stats.avg_acceleration;
    entry.comp.num_points = stats.num_points;
    entry.comp.planning_stage = planning_stage;
    entry.comp.segment_name = segment_name;
    entry.comp.is_stored = is_stored;
    
    return add(entry);
}

std::optional<TrajHolderEntry> TrajHolder::findByTrajId(int32_t traj_id) const {
    auto it = entries_.find(traj_id);
    if (it != entries_.end()) {
        return it->second;
    }
    return std::nullopt;
}

bool TrajHolder::eraseByTrajId(int32_t traj_id) {
    return entries_.erase(traj_id) > 0;
}

std::optional<TrajHolderEntry> TrajHolder::find(
    int32_t stage_id,
    int32_t object_id,
    const std::string& action_type
) const {
    for (const auto& pair : entries_) {
        if (pair.second.getStageId() == stage_id &&
            pair.second.getObjectId() == object_id &&
            pair.second.getActionType() == action_type) {
            return pair.second;
        }
    }
    return std::nullopt;
}

std::optional<TrajHolderEntry> TrajHolder::findByPlanTarget(
    int32_t stage_id,
    int32_t object_id,
    const std::string& action_type,
    const std::string& arm,
    const std::string& pose_type,
    const std::string& pose_variant
) const {
    for (const auto& pair : entries_) {
        const auto& entry = pair.second;
        if (entry.getStageId() == stage_id &&
            entry.getObjectId() == object_id &&
            entry.getActionType() == action_type &&
            entry.info.action_comp.arm == arm &&
            entry.pose_type == pose_type &&
            entry.pose_variant == pose_variant) {
            return entry;
        }
    }
    return std::nullopt;
}

std::vector<TrajHolderEntry> TrajHolder::getByStage(int32_t stage_id) const {
    std::vector<TrajHolderEntry> result;
    for (const auto& pair : entries_) {
        if (pair.second.getStageId() == stage_id) {
            result.push_back(pair.second);
        }
    }
    return result;
}

std::string TrajHolder::getTypeName() const {
    switch (type_) {
        case Type::LINEAR: return "LINEAR";
        case Type::FREE_SPACE: return "FREE_SPACE";
        case Type::INIT_TEMP: return "INIT_TEMP";
        case Type::EXECUTION: return "EXECUTION";
        case Type::ONE_ARM_EXEC: return "ONE_ARM_EXEC";
        case Type::MULTI_ARM_EXEC: return "MULTI_ARM_EXEC";
        default: return "UNKNOWN";
    }
}

bool TrajHolder::exportToCSV(int32_t stage_id, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    // CSV 头 (增强版，包含所有统计信息)
    file << "holder_type,traj_id,stage_id,op_id,object_id,object_name,"
         << "action_type,arm,planning_stage,segment_name,is_stored,"
         << "planner,plan_time,traj_distance,traj_duration,"
         << "max_velocity,avg_velocity,max_acceleration,avg_acceleration,"
         << "num_points,segment_type,boundary_index\n";
    
    file << std::fixed << std::setprecision(6);
    
    for (const auto& pair : entries_) {
        if (pair.second.getStageId() == stage_id) {
            const auto& e = pair.second;
            file << getTypeName() << ","
                 << e.info.traj_id << ","
                 << e.getStageId() << ","
                 << e.getOpId() << ","
                 << e.getObjectId() << ","
                 << e.info.object_info.object_class.name << ","
                 << e.getActionType() << ","
                 << e.info.action_comp.arm << ","
                 << e.comp.planning_stage << ","
                 << e.comp.segment_name << ","
                 << (e.comp.is_stored ? "true" : "false") << ","
                 << e.comp.traj_planner << ","
                 << e.comp.plan_time << ","
                 << e.comp.traj_distance << ","
                 << e.comp.traj_duration << ","
                 << e.comp.max_velocity << ","
                 << e.comp.avg_velocity << ","
                 << e.comp.max_acceleration << ","
                 << e.comp.avg_acceleration << ","
                 << e.comp.num_points << ","
                 << e.comp.traj_segment.segment_type << ","
                 << e.comp.traj_segment.boundary_index << "\n";
        }
    }
    
    file.close();
    return true;
}

bool TrajHolder::exportAllToCSV(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    // CSV 头
    file << "holder_type,traj_id,stage_id,op_id,object_id,object_name,"
         << "action_type,arm,planning_stage,segment_name,is_stored,"
         << "planner,plan_time,traj_distance,traj_duration,"
         << "max_velocity,avg_velocity,max_acceleration,avg_acceleration,"
         << "num_points,segment_type,boundary_index\n";
    
    file << std::fixed << std::setprecision(6);
    
    for (const auto& pair : entries_) {
        const auto& e = pair.second;
        file << getTypeName() << ","
             << e.info.traj_id << ","
             << e.getStageId() << ","
             << e.getOpId() << ","
             << e.getObjectId() << ","
             << e.info.object_info.object_class.name << ","
             << e.getActionType() << ","
             << e.info.action_comp.arm << ","
             << e.comp.planning_stage << ","
             << e.comp.segment_name << ","
             << (e.comp.is_stored ? "true" : "false") << ","
             << e.comp.traj_planner << ","
             << e.comp.plan_time << ","
             << e.comp.traj_distance << ","
             << e.comp.traj_duration << ","
             << e.comp.max_velocity << ","
             << e.comp.avg_velocity << ","
             << e.comp.max_acceleration << ","
             << e.comp.avg_acceleration << ","
             << e.comp.num_points << ","
             << e.comp.traj_segment.segment_type << ","
             << e.comp.traj_segment.boundary_index << "\n";
    }
    
    file.close();
    return true;
}

void TrajHolder::clearStage(int32_t stage_id) {
    for (auto it = entries_.begin(); it != entries_.end();) {
        if (it->second.getStageId() == stage_id) {
            it = entries_.erase(it);
        } else {
            ++it;
        }
    }
}

void TrajHolder::clearAll() {
    entries_.clear();
    next_traj_id_ = 1;
}

TrajHolderEntry TrajHolder::mergeTrajectoriesForExecution(
    const TrajHolderEntry& grasp_traj,
    const TrajHolderEntry& place_traj
) {
    TrajHolderEntry merged;
    
    // 合并 info
    merged.info.object_info = grasp_traj.info.object_info;
    merged.info.action_info = grasp_traj.info.action_info;
    merged.info.action_comp = grasp_traj.info.action_comp;
    merged.info.action_comp.type = "BOTH";
    merged.info.action_comp.stage = "EXECUTE";
    
    // 合并 comp (累加基础指标)
    merged.comp.plan_time = grasp_traj.comp.plan_time + place_traj.comp.plan_time;
    merged.comp.traj_distance = grasp_traj.comp.traj_distance + place_traj.comp.traj_distance;
    merged.comp.traj_duration = grasp_traj.comp.traj_duration + place_traj.comp.traj_duration;
    merged.comp.max_velocity = std::max(grasp_traj.comp.max_velocity, place_traj.comp.max_velocity);
    merged.comp.max_acceleration = std::max(grasp_traj.comp.max_acceleration, place_traj.comp.max_acceleration);
    merged.comp.traj_planner = "MERGED";
    merged.comp.planning_stage = "execute";
    merged.comp.segment_name = "merged";
    merged.comp.is_stored = true;
    
    // 合并 data
    merged.data.joint_names = grasp_traj.data.joint_names;
    merged.data.q_traj_start = grasp_traj.data.q_traj_start;
    merged.data.q_traj_end = place_traj.data.q_traj_end;
    merged.data.points.clear();
    double time_offset = 0.0;

    auto appendWithOffset = [&merged, &time_offset](const auto& segment_points) {
        for (const auto& pt : segment_points) {
            auto new_pt = pt;
            double t = pt.time_from_start.sec + pt.time_from_start.nanosec * 1e-9;
            double new_t = time_offset + t;
            new_pt.time_from_start.sec = static_cast<int32_t>(new_t);
            new_pt.time_from_start.nanosec = static_cast<uint32_t>((new_t - new_pt.time_from_start.sec) * 1e9);
            merged.data.points.push_back(new_pt);
        }
        if (!segment_points.empty()) {
            const auto& last = segment_points.back();
            time_offset += last.time_from_start.sec + last.time_from_start.nanosec * 1e-9;
        }
    };

    appendWithOffset(grasp_traj.data.points);
    appendWithOffset(place_traj.data.points);
    
    merged.comp.num_points = static_cast<int32_t>(merged.data.points.size());
    
    return merged;
}

// ============================================================
// TrajectoryHolderManager 实现
// ============================================================

TrajectoryHolderManager::TrajectoryHolderManager()
    : linear_traj_holder_(TrajHolder::Type::LINEAR),
      free_traj_holder_(TrajHolder::Type::FREE_SPACE),
      init_temp_traj_holder_(TrajHolder::Type::INIT_TEMP),
      exec_traj_holder_(TrajHolder::Type::EXECUTION),
      one_arm_exec_traj_holder_(TrajHolder::Type::ONE_ARM_EXEC),
      multi_arm_exec_traj_holder_(TrajHolder::Type::MULTI_ARM_EXEC)
{
}

void TrajectoryHolderManager::onStageChange(
    int32_t old_stage_id,
    const std::string& export_dir
) {
    // 导出 CSV
    std::string ik_csv = export_dir + "/ik_joints_stage_" + std::to_string(old_stage_id) + ".csv";
    std::string linear_csv = export_dir + "/linear_traj_stage_" + std::to_string(old_stage_id) + ".csv";
    std::string free_csv = export_dir + "/free_traj_stage_" + std::to_string(old_stage_id) + ".csv";
    
    ik_joints_holder_.exportToCSV(old_stage_id, ik_csv);
    linear_traj_holder_.exportToCSV(old_stage_id, linear_csv);
    free_traj_holder_.exportToCSV(old_stage_id, free_csv);
    
    // 清空数据
    ik_joints_holder_.clearStage(old_stage_id);
    linear_traj_holder_.clearStage(old_stage_id);
    free_traj_holder_.clearStage(old_stage_id);
}

void TrajectoryHolderManager::exportAllForPaper(
    const std::string& export_dir,
    const std::string& prefix
) {
    // 导出所有 Holder 数据 (用于论文)
    ik_joints_holder_.exportToCSV(0, export_dir + "/" + prefix + "_ik_joints_all.csv");
    linear_traj_holder_.exportAllToCSV(export_dir + "/" + prefix + "_linear_traj_all.csv");
    free_traj_holder_.exportAllToCSV(export_dir + "/" + prefix + "_free_traj_all.csv");
    init_temp_traj_holder_.exportAllToCSV(export_dir + "/" + prefix + "_init_temp_traj_all.csv");
    exec_traj_holder_.exportAllToCSV(export_dir + "/" + prefix + "_exec_traj_all.csv");
}

void TrajectoryHolderManager::onInitComplete(
    int32_t stage_id,
    const std::string& export_dir
) {
    // 导出 init_temp 轨迹 (quick planning 结果，用于论文分析)
    std::string init_temp_csv = export_dir + "/init_temp_traj_stage_" + std::to_string(stage_id) + ".csv";
    init_temp_traj_holder_.exportToCSV(stage_id, init_temp_csv);
    
    // 清空 init_temp 数据 (quick planning 结果不需要保留)
    init_temp_traj_holder_.clearStage(stage_id);
}

void TrajectoryHolderManager::clearAll() {
    ik_joints_holder_.clearAll();
    linear_traj_holder_.clearAll();
    free_traj_holder_.clearAll();
    init_temp_traj_holder_.clearAll();
    exec_traj_holder_.clearAll();
}

}  // namespace executor
}  // namespace g1_motion

