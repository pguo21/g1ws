/**
 * @file ik_joints_holder.hpp
 * @brief IK 关节缓存管理
 * 
 * 对应文档 0.5 ikJoints_Holder:
 * - ikJoints_INFO<object_INFO, action_INFO, action_COMP, q_sol_id>
 * - ikJoints_COMP<Cost_Displ, Cost_Limit, Cost_Manip, Cost_Flip, Cost_Total>
 * - q_sol_data<joint_names, positions>
 * 
 * @version 1.1
 * @date 2026-02-02
 * @note v1.1 - 更新 toObjectIKSorted() 注释，说明其作为部分填充方法使用
 */

#pragma once

#include <map>
#include <vector>
#include <string>
#include <optional>
#include <g1_interfaces/msg/action_info.hpp>
#include <g1_interfaces/msg/action_comp.hpp>
#include <g1_interfaces/msg/object_info.hpp>
#include <g1_interfaces/msg/ik_joints_comp.hpp>
#include <g1_interfaces/msg/ik_joints_data.hpp>
#include <g1_interfaces/msg/object_ik_sorted.hpp>

namespace g1_motion {
namespace executor {

/**
 * @brief IK Holder 索引键
 * 
 * 对应文档 0.5 ikJoints_INFO<object_INFO, action_INFO, action_COMP, q_sol_id>
 * 索引键包含: action_INFO(stage_id, op_id) + object_id + action_COMP(type, stage, arm) + pose 扩展
 */
struct IKHolderKey {
    // ===== action_INFO =====
    int32_t stage_id = 0;
    int32_t op_id = 0;
    
    // ===== object_INFO =====
    int32_t object_id = 0;
    
    // ===== action_COMP (完整) =====
    std::string action_type;   // "GRASP" / "PLACE" / "BOTH"
    std::string action_stage;  // "init" / "evaluate" / "execute"
    std::string arm;           // "left" / "right" / "dual"
    
    // ===== 扩展字段 (用于 IK 细分) =====
    std::string pose_type;     // "target" / "offset"
    std::string pose_variant;  // "original" / "symmetric"
    
    bool operator<(const IKHolderKey& other) const {
        if (stage_id != other.stage_id) return stage_id < other.stage_id;
        if (op_id != other.op_id) return op_id < other.op_id;
        if (object_id != other.object_id) return object_id < other.object_id;
        if (action_type != other.action_type) return action_type < other.action_type;
        if (action_stage != other.action_stage) return action_stage < other.action_stage;
        if (arm != other.arm) return arm < other.arm;
        if (pose_type != other.pose_type) return pose_type < other.pose_type;
        return pose_variant < other.pose_variant;
    }
};

/**
 * @brief IK 关节 Holder 条目
 * 
 * 对应文档 0.5 ikJoints_Holder(ikJoints_INFO, ikJoints_COMP, q_sol_data)
 */
struct IKJointsHolderEntry {
    // ===== ikJoints_INFO =====
    g1_interfaces::msg::ObjectInfo object_info;   // object_INFO
    g1_interfaces::msg::ActionInfo action_info;   // action_INFO
    g1_interfaces::msg::ActionComp action_comp;   // action_COMP
    int32_t q_sol_id = 0;                         // IK 解 ID
    
    // ===== 扩展字段 (用于聚合) =====
    std::string pose_type;     // "target" / "offset"
    std::string pose_variant;  // "original" / "symmetric"
    
    // ===== ikJoints_COMP =====
    g1_interfaces::msg::IKJointsComp cost;        // IK 代价详情
    
    // ===== q_sol_data =====
    g1_interfaces::msg::IKJointsData data;        // 关节角数据
    
    /**
     * @brief 获取 stage_id (从 action_info)
     */
    int32_t getStageId() const { return action_info.stage_id; }
    
    /**
     * @brief 获取 op_id (从 action_info)
     */
    int32_t getOpId() const { return action_info.op_id; }
    
    /**
     * @brief 获取 object_id (从 object_info)
     */
    int32_t getObjectId() const { return object_info.object_id; }
    
    /**
     * @brief 获取 action_type (从 action_comp)
     */
    std::string getActionType() const { return action_comp.type; }
    
    /**
     * @brief 转换为 ObjectIKSorted 消息 (部分填充)
     * 
     * @note IKJointsHolderEntry 存储单个 IK 解，而 ObjectIKSorted v2.0 
     *       包含完整的 grasp+place 多解结构。此方法只填充基础字段，
     *       完整的 ObjectIKSorted 应由 SemanticIKOptimal::solve() 直接构建。
     */
    g1_interfaces::msg::ObjectIKSorted toObjectIKSorted() const;
};

/**
 * @class IKJointsHolder
 * @brief IK 关节缓存管理器
 * 
 * 对应文档 0.5 ikJoints_Holder
 * 
 * 生命周期: 
 * - 与 stage_id 绑定
 * - Stage 切换时导出 IK_Joints.csv 并清空
 */
class IKJointsHolder {
public:
    IKJointsHolder() = default;
    
    /**
     * @brief 添加 IK 解
     * @param entry IK 条目 (不含 q_sol_id)
     * @return 分配的 q_sol_id
     */
    int32_t add(const IKJointsHolderEntry& entry);
    
    /**
     * @brief 根据 q_sol_id 查找
     */
    std::optional<IKJointsHolderEntry> findById(int32_t q_sol_id) const;
    
    /**
     * @brief 根据 stage_id, object_id, action_type 查找 (旧接口，保留兼容)
     */
    std::optional<IKJointsHolderEntry> find(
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
     * @param pose_type    "target" / "offset"
     * @param pose_variant "original" / "symmetric"
     * @return 匹配的 IK 条目
     */
    std::optional<IKJointsHolderEntry> findByPlanTarget(
        int32_t stage_id,
        int32_t object_id,
        const std::string& action_type,
        const std::string& arm,
        const std::string& pose_type,
        const std::string& pose_variant
    ) const;
    
    /**
     * @brief 根据物体 ID 和完整条件获取 IK 结果
     * 
     * @param stage_id     Stage ID
     * @param object_id    物体 ID
     * @param action_type  "GRASP" / "PLACE"
     * @param arm          "LEFT" / "RIGHT"
     * @return 匹配的所有 IK 条目 (可能包含 target/offset 的 original/symmetric)
     */
    std::vector<IKJointsHolderEntry> findAllByObjectAndAction(
        int32_t stage_id,
        int32_t object_id,
        const std::string& action_type,
        const std::string& arm
    ) const;
    
    /**
     * @brief 获取指定 stage 的所有条目
     */
    std::vector<IKJointsHolderEntry> getByStage(int32_t stage_id) const;
    
    /**
     * @brief 获取指定 stage 的所有 ObjectIKSorted 消息
     */
    std::vector<g1_interfaces::msg::ObjectIKSorted> getObjectIKSortedByStage(
        int32_t stage_id
    ) const;
    
    /**
     * @brief 获取指定 stage + arm 的所有 ObjectIKSorted 消息
     * 
     * @param stage_id Stage ID
     * @param arm 手臂 ("left" / "right" / "dual")
     * @return 该 stage + arm 的所有 IK 结果（按 object_id 分组）
     * 
     * @note evaluate() 阶段应该使用这个方法，确保只获取当前 arm 的 IK 结果
     */
    std::vector<g1_interfaces::msg::ObjectIKSorted> getObjectIKSortedByStageAndArm(
        int32_t stage_id,
        const std::string& arm
    ) const;
    
    /**
     * @brief 按 cost_total 排序后返回
     */
    std::vector<IKJointsHolderEntry> getSortedByCost(int32_t stage_id) const;
    
    /**
     * @brief 导出指定 stage 到 CSV
     * @param stage_id Stage ID
     * @param filename 输出文件路径
     * @return 是否成功
     */
    bool exportToCSV(int32_t stage_id, const std::string& filename);
    
    /**
     * @brief 从 ObjectIKSorted 添加条目
     * 
     * 将 ObjectIKSorted 中的选中 IK 解转换为 IKJointsHolderEntry 并存储
     * 支持 GRASP 和 PLACE 两种类型
     * 
     * @param ik_sorted ObjectIKSorted 消息
     * @param action_type "GRASP" 或 "PLACE"
     * @return 分配的 q_sol_id，失败返回 -1
     */
    int32_t addFromObjectIKSorted(
        const g1_interfaces::msg::ObjectIKSorted& ik_sorted,
        const std::string& action_type
    );
    
    /**
     * @brief 清空指定 stage 的数据
     */
    void clearStage(int32_t stage_id);
    
    /**
     * @brief 清空所有数据
     */
    void clearAll();
    
    /**
     * @brief 获取指定 stage 的条目数量
     */
    size_t getStageCount(int32_t stage_id) const;
    
    /**
     * @brief 获取总条目数量
     */
    size_t size() const { return entries_.size(); }

private:
    std::map<int32_t, IKJointsHolderEntry> entries_;  // key: q_sol_id (唯一)
    int32_t next_q_sol_id_ = 1;  // stage_id 作用域内唯一，按写入顺序单调递增
    
    static constexpr size_t MAX_ENTRIES_PER_STAGE = 50;
    
    /**
     * @brief 生成索引键 (用于查找/过滤，不用于存储)
     */
    IKHolderKey makeKey(const IKJointsHolderEntry& entry) const;
};

}  // namespace executor
}  // namespace g1_motion
