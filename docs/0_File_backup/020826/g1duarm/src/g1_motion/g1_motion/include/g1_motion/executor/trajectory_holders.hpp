/**
 * @file trajectory_holders.hpp
 * @brief 轨迹缓存管理
 * 
 * 对应文档 0.7-0.12, 0.17:
 * - linear_traj_Holder: init 阶段 LINEAR 轨迹 (对应 0.7/0.8)
 * - free_traj_Holder: evaluate 阶段 FREE_SPACE 轨迹 (对应 0.9/0.10)
 * - init_temp_traj_Holder: init 阶段临时轨迹 (quick planning, 计算后清除)
 * - traj_Holder: 面向 ExecutionMotion 的融合轨迹 (对应 0.11/0.12)
 * - traj_execute_Holder: ExecutionMotion 分段执行轨迹储存 (对应 0.17, V2.3)
 * 
 * 注: IKJointsHolder 已独立到 ik_joints_holder.hpp
 * 
 * @version 2.4
 * @date 2026-02-02
 * @note v2.4 - 增加 init_temp_traj_Holder, 增强 TrajComp 统计, 改进 CSV 导出
 */

#pragma once

#include <map>
#include <vector>
#include <string>
#include <optional>
#include <trajectory_msgs/msg/joint_trajectory.hpp>
#include <g1_interfaces/msg/action_info.hpp>
#include <g1_interfaces/msg/action_comp.hpp>
#include <g1_interfaces/msg/object_info.hpp>
#include <g1_interfaces/msg/traj_data.hpp>
#include <g1_interfaces/msg/traj_info.hpp>
#include <g1_interfaces/msg/traj_comp.hpp>
#include <g1_interfaces/msg/traj_segment.hpp>
#include <g1_interfaces/msg/plan_msg.hpp>

#include "ik_joints_holder.hpp"

namespace g1_motion {
namespace executor {

/**
 * @brief 轨迹统计信息 (用于计算 TrajComp 扩展字段)
 */
struct TrajStatistics {
    double duration = 0.0;         // 轨迹时长
    double max_velocity = 0.0;     // 最大速度
    double avg_velocity = 0.0;     // 平均速度
    double max_acceleration = 0.0; // 最大加速度
    double avg_acceleration = 0.0; // 平均加速度
    int32_t num_points = 0;        // 轨迹点数
    
    /**
     * @brief 从轨迹数据计算统计信息
     */
    static TrajStatistics compute(const g1_interfaces::msg::TrajData& traj_data);
    
    /**
     * @brief 从 JointTrajectory 计算统计信息
     */
    static TrajStatistics compute(const trajectory_msgs::msg::JointTrajectory& trajectory);
};

/**
 * @brief Traj Holder 索引键
 * 
 * 对应文档 0.7/0.9/0.11 traj_INFO<object_INFO, action_INFO, action_COMP, traj_id>
 * 索引键包含: action_INFO(stage_id, op_id) + object_id + action_COMP(type, stage, arm) + pose 扩展 + traj_id
 * 
 * 统一检索标准 (基于 PlanTarget):
 * - object_id + action_info + action_comp + pose_type + pose_variant
 */
struct TrajHolderKey {
    // ===== action_INFO =====
    int32_t stage_id = 0;
    int32_t op_id = 0;
    
    // ===== object_INFO =====
    int32_t object_id = 0;
    
    // ===== action_COMP (完整) =====
    std::string action_type;   // "GRASP" / "PLACE" / "BOTH" / "GRASP_PRE" / "PLACE_PRE"
    std::string action_stage;  // "init" / "evaluate" / "execute"
    std::string arm;           // "left" / "right" / "dual"
    
    // ===== pose 扩展字段 (统一检索标准) =====
    std::string pose_type;     // "target" / "offset" / "free" - 目标点/预备点/自由空间
    std::string pose_variant;  // "original" / "symmetric" / "" - 原始/对称/无
    
    // ===== traj_id (文档要求每条轨迹唯一) =====
    int32_t traj_id = 0;
    
    bool operator<(const TrajHolderKey& other) const {
        if (stage_id != other.stage_id) return stage_id < other.stage_id;
        if (op_id != other.op_id) return op_id < other.op_id;
        if (object_id != other.object_id) return object_id < other.object_id;
        if (action_type != other.action_type) return action_type < other.action_type;
        if (action_stage != other.action_stage) return action_stage < other.action_stage;
        if (arm != other.arm) return arm < other.arm;
        if (pose_type != other.pose_type) return pose_type < other.pose_type;
        if (pose_variant != other.pose_variant) return pose_variant < other.pose_variant;
        return traj_id < other.traj_id;
    }
};

/**
 * @brief 轨迹 Holder 条目
 * 
 * 对应文档 0.7/0.9/0.11 traj_Holder(traj_INFO, traj_COMP, traj_segment, traj_data)
 */
struct TrajHolderEntry {
    // ===== traj_INFO =====
    g1_interfaces::msg::TrajInfo info;
    
    // ===== traj_COMP =====
    g1_interfaces::msg::TrajComp comp;
    
    // ===== traj_segment (V2.3) =====
    g1_interfaces::msg::TrajSegment segment;
    
    // ===== traj_data =====
    g1_interfaces::msg::TrajData data;
    
    // ===== pose 扩展字段 (统一检索标准) =====
    std::string pose_type;     // "target" / "offset" / "free"
    std::string pose_variant;  // "original" / "symmetric" / ""
    
    /**
     * @brief 辅助: 获取 stage_id
     */
    int32_t getStageId() const { return info.action_info.stage_id; }
    
    /**
     * @brief 辅助: 获取 op_id
     */
    int32_t getOpId() const { return info.action_info.op_id; }
    
    /**
     * @brief 辅助: 获取 object_id
     */
    int32_t getObjectId() const { return info.object_info.object_id; }
    
    /**
     * @brief 辅助: 获取 action_type
     */
    std::string getActionType() const { return info.action_comp.type; }
    
    /**
     * @brief 转换为 PlanMsg 消息
     */
    g1_interfaces::msg::PlanMsg toPlanMsg(bool success = true, 
                                           int32_t err_code = 0,
                                           const std::string& error_msg = "") const;
};

/**
 * @class TrajHolder
 * @brief 轨迹缓存管理器
 * 
 * 适用于 linear_traj_Holder, free_traj_Holder, init_temp_traj_Holder, traj_Holder
 */
class TrajHolder {
public:
    enum class Type {
        LINEAR,           // init 阶段 LINEAR 轨迹 (永久存储)
        FREE_SPACE,       // evaluate 阶段 FREE_SPACE 轨迹 (永久存储)
        INIT_TEMP,        // init 阶段 FREE SPACE 轨迹 (计算后导出并清除，quick planning临时存储)
        EXECUTION,        // 面向 ExecutionMotion 的融合轨迹 (通用)
        ONE_ARM_EXEC,     // 单臂执行轨迹 (6段, 7DOF/8DOF, 给executionMotion用)
        MULTI_ARM_EXEC    // 双臂执行轨迹 (6段, 14DOF 融合后, 给executionMotion用)
    };
    
    explicit TrajHolder(Type type) : type_(type) {}
    
    /**
     * @brief 添加轨迹
     * @return 分配的 traj_id
     */
    int32_t add(const TrajHolderEntry& entry);
    
    /**
     * @brief 添加轨迹并计算统计信息
     * @param entry 轨迹条目
     * @param planning_stage "init" / "evaluate" / "execute"
     * @param segment_name "pre" / "ongoing" / "post" / "transition"
     * @param is_stored 是否永久存储
     * @return 分配的 traj_id
     */
    int32_t addWithStats(TrajHolderEntry& entry, 
                         const std::string& planning_stage,
                         const std::string& segment_name,
                         bool is_stored = true);
    
    /**
     * @brief 根据 traj_id 查找
     */
    std::optional<TrajHolderEntry> findByTrajId(int32_t traj_id) const;

    /**
     * @brief 按 traj_id 删除
     */
    bool eraseByTrajId(int32_t traj_id);
    
    /**
     * @brief 根据 object_id 和 action_type 查找 (旧接口，保留兼容)
     */
    std::optional<TrajHolderEntry> find(
        int32_t stage_id,
        int32_t object_id,
        const std::string& action_type
    ) const;
    
    /**
     * @brief 统一检索接口 (基于 PlanTarget 信息)
     * 
     * 完整的检索参数: object_id + action_info + action_comp + pose_type + pose_variant
     * 
     * @param stage_id     Stage ID (from ActionInfo)
     * @param object_id    物体 ID
     * @param action_type  "GRASP" / "PLACE" (from ActionComp.type)
     * @param arm          "LEFT" / "RIGHT" / "DUAL" (from ActionComp.arm)
     * @param pose_type    "target" / "offset" / "free"
     * @param pose_variant "original" / "symmetric" / ""
     * @return 匹配的轨迹条目
     */
    std::optional<TrajHolderEntry> findByPlanTarget(
        int32_t stage_id,
        int32_t object_id,
        const std::string& action_type,
        const std::string& arm,
        const std::string& pose_type,
        const std::string& pose_variant
    ) const;
    
    /**
     * @brief 获取指定 stage 的所有轨迹
     */
    std::vector<TrajHolderEntry> getByStage(int32_t stage_id) const;
    
    /**
     * @brief 导出指定 stage 到 CSV (增强版，包含所有统计信息)
     */
    bool exportToCSV(int32_t stage_id, const std::string& filename);
    
    /**
     * @brief 导出所有数据到 CSV (用于论文数据分析)
     */
    bool exportAllToCSV(const std::string& filename);
    
    /**
     * @brief 获取 Holder 类型
     */
    Type getType() const { return type_; }
    
    /**
     * @brief 获取类型名称字符串
     */
    std::string getTypeName() const;
    
    /**
     * @brief 清空指定 stage 的数据
     */
    void clearStage(int32_t stage_id);
    
    /**
     * @brief 清空所有数据
     */
    void clearAll();
    
    /**
     * @brief 获取条目数量
     */
    size_t size() const { return entries_.size(); }
    
    /**
     * @brief 获取所有条目 (用于遍历和打印)
     */
    const std::map<int32_t, TrajHolderEntry>& getAllEntries() const { return entries_; }
    
    /**
     * @brief 融合 grasp + place 轨迹
     * 
     * 从 linear_traj_Holder 提取并融合
     */
    static TrajHolderEntry mergeTrajectoriesForExecution(
        const TrajHolderEntry& grasp_traj,
        const TrajHolderEntry& place_traj
    );

private:
    Type type_;
    std::map<int32_t, TrajHolderEntry> entries_;  // key: traj_id
    int32_t next_traj_id_ = 1;
};

/**
 * @class TrajectoryHolderManager
 * @brief 轨迹 Holder 管理器
 * 
 * 统一管理所有 Holder
 */
class TrajectoryHolderManager {
public:
    TrajectoryHolderManager();
    
    // IK Joints
    IKJointsHolder& ikJointsHolder() { return ik_joints_holder_; }
    const IKJointsHolder& ikJointsHolder() const { return ik_joints_holder_; }
    
    // Linear Traj (init 阶段, 永久存储)
    TrajHolder& linearTrajHolder() { return linear_traj_holder_; }
    const TrajHolder& linearTrajHolder() const { return linear_traj_holder_; }
    
    // Free Space Traj (evaluate 阶段)
    TrajHolder& freeTrajHolder() { return free_traj_holder_; }
    const TrajHolder& freeTrajHolder() const { return free_traj_holder_; }
    
    // Init Temp Traj (init 阶段临时, quick planning 后清除)
    TrajHolder& initTempTrajHolder() { return init_temp_traj_holder_; }
    const TrajHolder& initTempTrajHolder() const { return init_temp_traj_holder_; }
    
    // Execution Traj (融合后)
    TrajHolder& execTrajHolder() { return exec_traj_holder_; }
    const TrajHolder& execTrajHolder() const { return exec_traj_holder_; }
    
    // One Arm Execution Traj (单臂6段, 7DOF)
    TrajHolder& oneArmExecTrajHolder() { return one_arm_exec_traj_holder_; }
    const TrajHolder& oneArmExecTrajHolder() const { return one_arm_exec_traj_holder_; }
    
    // Multi Arm Execution Traj (双臂6段, 14DOF 融合)
    TrajHolder& multiArmExecTrajHolder() { return multi_arm_exec_traj_holder_; }
    const TrajHolder& multiArmExecTrajHolder() const { return multi_arm_exec_traj_holder_; }
    
    /**
     * @brief Stage 切换时的清理
     * 
     * 1. 导出 CSV
     * 2. 清空对应 stage 数据
     */
    void onStageChange(int32_t old_stage_id, const std::string& export_dir);
    
    /**
     * @brief 导出所有 Holder 数据到 CSV (用于论文)
     */
    void exportAllForPaper(const std::string& export_dir, const std::string& prefix);
    
    /**
     * @brief Init 阶段完成后清理临时数据
     * 
     * 1. 导出 init_temp 到 CSV
     * 2. 清空 init_temp_traj_holder
     */
    void onInitComplete(int32_t stage_id, const std::string& export_dir);
    
    /**
     * @brief 清空所有数据
     */
    void clearAll();

private:
    IKJointsHolder ik_joints_holder_;
    TrajHolder linear_traj_holder_;
    TrajHolder free_traj_holder_;
    TrajHolder init_temp_traj_holder_;
    TrajHolder exec_traj_holder_;
    TrajHolder one_arm_exec_traj_holder_;
    TrajHolder multi_arm_exec_traj_holder_;
};

}  // namespace executor
}  // namespace g1_motion
