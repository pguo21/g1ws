/**
 * @file semantic_modules.cpp
 * @brief 语义模块实现
 * 
 * 对应文档 B.1-B.3:
 * - SemanticIKOptimal: IK 最优解模块
 * - SemanticPlanner: 规划器选择模块
 * - SemanticPathPlanning: 轨迹规划模块
 * 
 * @version 2.0
 * @date 2026-02-02
 */

#include "g1_motion/executor/semantic_modules.hpp"
#include <algorithm>
#include <cmath>
#include <map>
#include <limits>
#include <functional>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <tf2_eigen/tf2_eigen.hpp>

namespace g1_motion {
namespace executor {

// ============================================================
// 匿名命名空间：内部辅助结构和函数
// ============================================================
namespace {

/**
 * @brief 单个 IK 求解结果
 */
struct SingleIKResult {
    bool success = false;
    std::vector<double> q_sol;
    g1_interfaces::msg::IKJointsComp cost;
    bool collision_free = true;  // V3.0: 碰撞检测结果
    std::string collision_pair;   // V3.0: 碰撞链接对
};

/**
 * @brief 碰撞检测回调函数类型
 * @param joint_positions 关节角度 (7-DOF)
 * @param collision_pair [out] 碰撞链接对
 * @return true=无碰撞, false=有碰撞
 */
using CollisionCheckFunc = std::function<bool(const std::vector<double>&, std::string*)>;

/**
 * @brief 物体的所有 IK 结果
 */
struct ObjectIKData {
    int32_t object_id = 0;
    g1_interfaces::msg::ObjectInfo object_info;
    
    // Grasp 部分 (4 种)
    SingleIKResult grasp_target_orig;
    SingleIKResult grasp_target_sym;
    SingleIKResult grasp_offset_orig;
    SingleIKResult grasp_offset_sym;
    
    // Place 部分 (V3.5: 4 种，支持对称)
    SingleIKResult place_target_orig;
    SingleIKResult place_target_sym;
    SingleIKResult place_offset_orig;
    SingleIKResult place_offset_sym;
    
    // V3.6: 存储原始 PoseStamped (用于两阶段 IK: 先 offset 后 target)
    geometry_msgs::msg::PoseStamped grasp_target_orig_pose;
    geometry_msgs::msg::PoseStamped grasp_target_sym_pose;
    geometry_msgs::msg::PoseStamped grasp_offset_orig_pose;
    geometry_msgs::msg::PoseStamped grasp_offset_sym_pose;
    geometry_msgs::msg::PoseStamped place_target_orig_pose;
    geometry_msgs::msg::PoseStamped place_target_sym_pose;
    geometry_msgs::msg::PoseStamped place_offset_orig_pose;
    geometry_msgs::msg::PoseStamped place_offset_sym_pose;
    bool has_grasp_target_orig_pose = false;
    bool has_grasp_target_sym_pose = false;
    bool has_grasp_offset_orig_pose = false;
    bool has_grasp_offset_sym_pose = false;
    bool has_place_target_orig_pose = false;
    bool has_place_target_sym_pose = false;
    bool has_place_offset_orig_pose = false;
    bool has_place_offset_sym_pose = false;
};

/**
 * @brief 对单个位姿进行 IK 求解
 * @param ik_solver IK求解器
 * @param pose 目标位姿
 * @param q_reference 参考关节角度
 * @param weights 代价权重
 * @param disable_flip_check 是否禁用翻转检测
 * @param collision_check_func 碰撞检测回调函数 (可选)
 * @note V3.0: 碰撞检测在IK求解后、选择最优解前进行
 */
SingleIKResult solveOneIK(
    IKKinematicFunctions* ik_solver,
    const geometry_msgs::msg::PoseStamped& pose,
    const std::vector<double>& q_reference,
    const IKCostWeights& weights,
    bool disable_flip_check = true,
    CollisionCheckFunc collision_check_func = nullptr
) {
    SingleIKResult result;
    
    IKSeedConfig config;
    config.num_seeds = 40;  // 减少种子数量以加速IK求解
    
    auto seeds = ik_solver->ik_nullSpaceSeeding(q_reference, pose, config);
    auto solutions = ik_solver->ik_solveJoints(seeds, pose);
    
    // DEBUG: 统计 IK 成功率
    int success_count = 0;
    for (const auto& sol : solutions) {
        if (sol.success) success_count++;
    }
    RCLCPP_INFO(rclcpp::get_logger("solveOneIK"), 
        "IK seeds=%zu, success=%d/%zu (%.1f%%), pos=(%.3f,%.3f,%.3f), quat=(%.3f,%.3f,%.3f,%.3f), frame=%s",
        seeds.size(), success_count, solutions.size(),
        100.0 * success_count / solutions.size(),
        pose.pose.position.x, pose.pose.position.y, pose.pose.position.z,
        pose.pose.orientation.x, pose.pose.orientation.y, 
        pose.pose.orientation.z, pose.pose.orientation.w,
        pose.header.frame_id.c_str());
    
    // INIT 阶段禁用 flip 检测
    IKCostWeights modified_weights = weights;
    if (disable_flip_check) {
        modified_weights.flip_threshold = 100.0;  // 设置为极大值，禁用 flip 检测
    }
    
    auto costs = ik_solver->ik_jointCostFunction(seeds, solutions, q_reference, modified_weights);
    
    // DEBUG: 统计有效解的数量 (关节限制检查在 ik_jointCostFunction 中进行)
    int valid_count = 0;
    for (const auto& c : costs) {
        if (c.is_valid) valid_count++;
    }
    RCLCPP_INFO(rclcpp::get_logger("solveOneIK"), 
        "  Valid solutions (after limit+flip check): %d/%zu, flip_check=%s",
        valid_count, costs.size(),
        disable_flip_check ? "DISABLED" : "enabled");
    
    // V3.0: 先对所有有效解进行碰撞检测，然后选出无碰撞且cost最小的解
    int best_idx = -1;
    double best_cost = std::numeric_limits<double>::max();
    int collision_free_count = 0;
    int collision_count = 0;
    
    for (size_t i = 0; i < solutions.size() && i < costs.size(); ++i) {
        if (solutions[i].success && costs[i].is_valid) {
            // 检查碰撞
            bool is_collision_free = true;
            if (collision_check_func) {
                std::string collision_pair;
                is_collision_free = collision_check_func(solutions[i].positions, &collision_pair);
                if (!is_collision_free) {
                    collision_count++;
                    continue;  // 跳过有碰撞的解
                }
                collision_free_count++;
            }
            
            // 选择cost最小的无碰撞解
            if (costs[i].cost_total < best_cost) {
                best_cost = costs[i].cost_total;
                best_idx = static_cast<int>(i);
            }
        }
    }
    
    if (collision_check_func) {
        RCLCPP_INFO(rclcpp::get_logger("solveOneIK"), 
            "  Collision check: %d collision-free, %d with collision",
            collision_free_count, collision_count);
    }
    
    if (best_idx >= 0) {
        result.success = true;
        result.collision_free = true;
        result.q_sol = solutions[best_idx].positions;
        result.cost.cost_displ = costs[best_idx].cost_displ;
        result.cost.cost_limit = costs[best_idx].cost_limit;
        result.cost.cost_manip = costs[best_idx].cost_manip;
        result.cost.cost_flip = costs[best_idx].cost_flip;
        result.cost.cost_total = costs[best_idx].cost_total;
    } else if (valid_count > 0 && collision_check_func) {
        // 所有解都有碰撞，返回cost最小的解但标记为有碰撞
        int fallback_idx = ik_solver->selectOptimalSolution(solutions, costs);
        if (fallback_idx >= 0) {
            result.success = true;
            result.collision_free = false;
            result.q_sol = solutions[fallback_idx].positions;
            result.cost.cost_displ = costs[fallback_idx].cost_displ;
            result.cost.cost_limit = costs[fallback_idx].cost_limit;
            result.cost.cost_manip = costs[fallback_idx].cost_manip;
            result.cost.cost_flip = costs[fallback_idx].cost_flip;
            result.cost.cost_total = costs[fallback_idx].cost_total;
            
            // 获取碰撞信息
            std::string collision_pair;
            collision_check_func(solutions[fallback_idx].positions, &collision_pair);
            result.collision_pair = collision_pair;
            
            RCLCPP_WARN(rclcpp::get_logger("solveOneIK"), 
                "  All IK solutions have collision, using best-cost with collision: %s",
                collision_pair.c_str());
        }
    }
    
    return result;
}

/**
 * @brief V3.6: 轻量级 IK 求解 (用于 target 点)
 * 
 * 原理: target 和 offset 只差一个 Z 方向平移 (~20mm)，orientation 完全一致。
 * 已知 q_offset 后，用它作为唯一 seed 做一次 setFromIK 就能求出 q_target，
 * 不需要 20 seeds + cost function + collision check 这套重量级流程。
 * 
 * - 1 个 seed (q_offset)
 * - 1 次 setFromIK 调用
 * - 不做 cost function 计算 (cost 默认为 0)
 * - 不做碰撞检测 (linear 规划器会自己做碰撞检测)
 * 
 * @param ik_solver IK 求解器
 * @param target_pose 目标位姿 (target 点的 Pose)
 * @param q_offset_seed 已求解的 offset 关节角 (作为唯一 seed)
 * @return SingleIKResult (cost 全为 0)
 */
SingleIKResult solveSimpleIK(
    IKKinematicFunctions* ik_solver,
    const geometry_msgs::msg::PoseStamped& target_pose,
    const std::vector<double>& q_offset_seed
) {
    SingleIKResult result;
    
    // 使用 q_offset 作为唯一 seed
    std::vector<std::vector<double>> seeds = {q_offset_seed};
    auto solutions = ik_solver->ik_solveJoints(seeds, target_pose);
    
    if (!solutions.empty() && solutions[0].success) {
        result.success = true;
        result.collision_free = true;  // 不检查碰撞，交给 Pilz LIN
        result.q_sol = solutions[0].positions;
        // cost 全部为 0 — target 的 IK 代价不计入排序
        result.cost.cost_displ = 0.0;
        result.cost.cost_limit = 0.0;
        result.cost.cost_manip = 0.0;
        result.cost.cost_flip = 0.0;
        result.cost.cost_total = 0.0;
        
        RCLCPP_INFO(rclcpp::get_logger("solveSimpleIK"), 
            "SUCCESS: pos=(%.3f,%.3f,%.3f), q_target=[%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f]",
            target_pose.pose.position.x, target_pose.pose.position.y, target_pose.pose.position.z,
            result.q_sol[0], result.q_sol[1], result.q_sol[2], result.q_sol[3],
            result.q_sol[4], result.q_sol[5], result.q_sol[6]);
    } else {
        result.success = false;
        RCLCPP_WARN(rclcpp::get_logger("solveSimpleIK"), 
            "FAILED: pos=(%.3f,%.3f,%.3f), quat=(%.3f,%.3f,%.3f,%.3f)",
            target_pose.pose.position.x, target_pose.pose.position.y, target_pose.pose.position.z,
            target_pose.pose.orientation.x, target_pose.pose.orientation.y,
            target_pose.pose.orientation.z, target_pose.pose.orientation.w);
    }
    
    return result;
}

} // anonymous namespace

// ============================================================
// SemanticIKOptimal 实现
// ============================================================

SemanticIKOptimal::SemanticIKOptimal(
    rclcpp::Node::SharedPtr node,
    TrajectoryHolderManager& holder_manager
) : node_(node), holder_manager_(holder_manager)
{
    // 初始化 RobotModelLoader
    robot_model_loader_ = std::make_shared<robot_model_loader::RobotModelLoader>(node_, "robot_description");
    robot_model_ = robot_model_loader_->getModel();

    // 初始化左右臂 IK 求解器 (传入 robot_model 和 node 以读取 joint_limits.yaml)
    ik_left_ = std::make_unique<IKKinematicFunctions>("left", robot_model_, node_);
    ik_right_ = std::make_unique<IKKinematicFunctions>("right", robot_model_, node_);
    
    // V3.0: 初始化 PlanningScene 用于碰撞检测
    planning_scene_ = std::make_shared<planning_scene::PlanningScene>(robot_model_);
    robot_state_ = std::make_shared<moveit::core::RobotState>(robot_model_);
    robot_state_->setToDefaultValues();
    
    RCLCPP_INFO(node_->get_logger(), 
        "[SemanticIKOptimal] Initialized with collision checking capability");
}

// V3.0: 碰撞检测实现
bool SemanticIKOptimal::checkCollisionFree(
    const std::string& arm,
    const std::vector<double>& joint_positions,
    std::string* collision_pair
) {
    if (joint_positions.size() != 7) {
        RCLCPP_ERROR(node_->get_logger(), 
            "[checkCollisionFree] Invalid joint positions size: %zu (expected 7)",
            joint_positions.size());
        return false;
    }
    
    // 确定 planning group
    std::string arm_lower = arm;
    std::transform(arm_lower.begin(), arm_lower.end(), arm_lower.begin(), ::tolower);
    std::string planning_group = (arm_lower == "left") ? "left_arm" : "right_arm";
    
    // 设置关节位置
    const moveit::core::JointModelGroup* jmg = robot_model_->getJointModelGroup(planning_group);
    if (!jmg) {
        RCLCPP_ERROR(node_->get_logger(), 
            "[checkCollisionFree] Joint model group '%s' not found", planning_group.c_str());
        return false;
    }
    
    robot_state_->setJointGroupPositions(jmg, joint_positions);
    robot_state_->update();
    
    // 检查关节限位
    if (!robot_state_->satisfiesBounds(jmg)) {
        if (collision_pair) {
            *collision_pair = "JOINT_LIMITS_EXCEEDED";
        }
        return false;
    }
    
    // 进行碰撞检测 - 只检查手臂相关碰撞，忽略腿部等其他部位
    collision_detection::CollisionRequest collision_request;
    collision_request.contacts = true;  // 获取碰撞接触点信息
    collision_request.max_contacts = 10;  // 获取多个碰撞对以便过滤
    
    collision_detection::CollisionResult collision_result;
    planning_scene_->setCurrentState(*robot_state_);
    planning_scene_->checkSelfCollision(collision_request, collision_result);
    
    if (collision_result.collision) {
        // V3.0: 只关注手臂相关的碰撞，忽略腿部自碰撞
        // 手臂相关链接关键词
        std::vector<std::string> arm_keywords = {
            "shoulder", "elbow", "wrist", "hand", "gripper",
            "left_arm", "right_arm", "torso"
        };
        
        bool arm_collision_found = false;
        std::string arm_collision_msg;
        
        for (const auto& contact_pair : collision_result.contacts) {
            const std::string& link1 = contact_pair.first.first;
            const std::string& link2 = contact_pair.first.second;
            
            // 检查是否是手臂相关的碰撞
            bool link1_is_arm = false;
            bool link2_is_arm = false;
            
            for (const auto& keyword : arm_keywords) {
                if (link1.find(keyword) != std::string::npos) {
                    link1_is_arm = true;
                }
                if (link2.find(keyword) != std::string::npos) {
                    link2_is_arm = true;
                }
            }
            
            // 只有当至少一个链接是手臂相关时，才认为是手臂碰撞
            if (link1_is_arm || link2_is_arm) {
                arm_collision_found = true;
                arm_collision_msg = link1 + " <-> " + link2;
                break;
            }
        }
        
        if (arm_collision_found) {
            if (collision_pair) {
                *collision_pair = arm_collision_msg;
            }
            return false;
        }
        // 如果只有腿部碰撞，忽略它
    }
    
    return true;
}

std::vector<g1_interfaces::msg::ObjectIKSorted> SemanticIKOptimal::solve(
    const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
    const g1_interfaces::msg::ActionInfo& action_info,
    const std::string& action_type,
    const std::string& stage,
    const std::string& arm,
    const std::vector<double>& q_current,
    const std::map<int32_t, std::vector<double>>& grasp_offset_map
) {
    std::vector<g1_interfaces::msg::ObjectIKSorted> sorted_results;
    
    // Choose solver based on arm (case-insensitive)
    std::string arm_lower = arm;
    std::transform(arm_lower.begin(), arm_lower.end(), arm_lower.begin(), ::tolower);
    IKKinematicFunctions* ik_solver = (arm_lower == "left") ? ik_left_.get() : ik_right_.get();
    
    IKCostWeights weights;
    
    // V3.0: 创建碰撞检测回调
    CollisionCheckFunc collision_checker = [this, &arm](const std::vector<double>& joint_positions, std::string* collision_pair) {
        return this->checkCollisionFree(arm, joint_positions, collision_pair);
    };
    
    // ========================================================
    // Step 1: V3.6 两阶段 IK 求解
    // Pass 1: 收集 pose，求解 OFFSET (完整 solveOneIK)
    // Pass 2: 用 offset q 作为 seed，求解 TARGET (轻量 solveSimpleIK)
    // ========================================================
    std::map<int32_t, ObjectIKData> object_data_map;
    
    RCLCPP_INFO(node_->get_logger(), 
        "[SemanticIKOptimal::solve] V3.6: Processing %zu targets, arm=%s, action_type=%s",
        plan_targets.size(), arm.c_str(), action_type.c_str());
    
    // === Pass 1a: 收集所有 pose 并按 object_id 分组 ===
    for (size_t i = 0; i < plan_targets.size(); ++i) {
        const auto& target = plan_targets[i];
        int32_t obj_id = target.object_info.object_id;
        
        RCLCPP_INFO(node_->get_logger(), 
            "[SemanticIKOptimal::solve] target[%zu]: obj_id=%d, pose_type=%s, action_type=%s, pose_variant=%s, "
            "pos=(%.3f, %.3f, %.3f)",
            i, obj_id, 
            target.pose_type.c_str(), 
            target.action_type.c_str(), 
            target.pose_variant.c_str(),
            target.object_pose.pose.position.x,
            target.object_pose.pose.position.y,
            target.object_pose.pose.position.z);
        
        if (object_data_map.find(obj_id) == object_data_map.end()) {
            object_data_map[obj_id].object_id = obj_id;
            object_data_map[obj_id].object_info = target.object_info;
        }
        
        auto& obj_data = object_data_map[obj_id];
        bool is_grasp = (target.action_type == "grasp");
        bool is_target = (target.pose_type == "target");
        bool is_original = (target.pose_variant == "original");
        
        // 存储 pose
        if (is_grasp) {
            if (is_target) {
                if (is_original) { obj_data.grasp_target_orig_pose = target.object_pose; obj_data.has_grasp_target_orig_pose = true; }
                else { obj_data.grasp_target_sym_pose = target.object_pose; obj_data.has_grasp_target_sym_pose = true; }
            } else {
                if (is_original) { obj_data.grasp_offset_orig_pose = target.object_pose; obj_data.has_grasp_offset_orig_pose = true; }
                else { obj_data.grasp_offset_sym_pose = target.object_pose; obj_data.has_grasp_offset_sym_pose = true; }
            }
        } else {  // place
            if (is_target) {
                if (is_original) { obj_data.place_target_orig_pose = target.object_pose; obj_data.has_place_target_orig_pose = true; }
                else { obj_data.place_target_sym_pose = target.object_pose; obj_data.has_place_target_sym_pose = true; }
            } else {
                if (is_original) { obj_data.place_offset_orig_pose = target.object_pose; obj_data.has_place_offset_orig_pose = true; }
                else { obj_data.place_offset_sym_pose = target.object_pose; obj_data.has_place_offset_sym_pose = true; }
            }
        }
    }
    
    // === Pass 1b: 求解 OFFSET (完整 solveOneIK: 20 seeds + cost + collision) ===
    // V3.6: 根据 action_type 只求解需要的 offset（PLACE 模式不求 grasp，GRASP 模式不求 place）
    std::string action_upper = action_type;
    std::transform(action_upper.begin(), action_upper.end(), action_upper.begin(), ::toupper);
    bool need_grasp = (action_upper == "GRASP" || action_upper == "BOTH");
    bool need_place = (action_upper == "PLACE" || action_upper == "BOTH");
    
    RCLCPP_INFO(node_->get_logger(), "[solve] V3.6 Pass 1: Solving OFFSET poses (full IK), need_grasp=%d, need_place=%d...", need_grasp, need_place);
    for (auto& [obj_id, obj_data] : object_data_map) {
        if (need_grasp && obj_data.has_grasp_offset_orig_pose) {
            obj_data.grasp_offset_orig = solveOneIK(ik_solver, obj_data.grasp_offset_orig_pose, q_current, weights, true, collision_checker);
            RCLCPP_INFO(node_->get_logger(), "[solve] obj=%d grasp/offset/original: %s", obj_id, obj_data.grasp_offset_orig.success ? "SUCCESS" : "FAILED");
        }
        if (need_grasp && obj_data.has_grasp_offset_sym_pose) {
            obj_data.grasp_offset_sym = solveOneIK(ik_solver, obj_data.grasp_offset_sym_pose, q_current, weights, true, collision_checker);
            RCLCPP_INFO(node_->get_logger(), "[solve] obj=%d grasp/offset/symmetric: %s", obj_id, obj_data.grasp_offset_sym.success ? "SUCCESS" : "FAILED");
        }
        // V3.7: PLACE offset IK 使用 grasp_offset_map 中的 q_grasp_offset 作为 seed
        // 这样 place 的 IK 解从抓取完成姿态出发，而不是从 idle 姿态出发
        if (need_place && (obj_data.has_place_offset_orig_pose || obj_data.has_place_offset_sym_pose)) {
            // V3.7: 确定 place IK seed
            // - grasp_offset_map 非空 (BOTH 模式): 必须从 map 中找到该 object 的 q_grasp_offset
            //   找不到说明该 object 的 grasp 失败了，不应继续求解 place
            // - grasp_offset_map 为空 (单独 PLACE 模式): 使用 q_current 作为合法起点
            std::vector<double> place_ik_seed;
            bool should_solve_place = true;
            
            if (!grasp_offset_map.empty()) {
                // BOTH 模式: 必须有对应的 grasp_offset
                auto map_it = grasp_offset_map.find(obj_id);
                if (map_it != grasp_offset_map.end() && !map_it->second.empty()) {
                    place_ik_seed = map_it->second;
                    RCLCPP_INFO(node_->get_logger(), 
                        "[solve] V3.7: obj=%d using grasp_offset q as PLACE IK seed (from grasp_offset_map)", obj_id);
                } else {
                    should_solve_place = false;
                    RCLCPP_ERROR(node_->get_logger(), 
                        "[solve] V3.7: obj=%d grasp failed (not in grasp_offset_map), SKIPPING place IK", obj_id);
                }
            } else {
                // 单独 PLACE 模式: 使用 q_current
                place_ik_seed = q_current;
                RCLCPP_INFO(node_->get_logger(), 
                    "[solve] V3.7: obj=%d standalone PLACE mode, using q_current as IK seed", obj_id);
            }
            
            if (should_solve_place) {
                if (obj_data.has_place_offset_orig_pose) {
                    obj_data.place_offset_orig = solveOneIK(ik_solver, obj_data.place_offset_orig_pose, place_ik_seed, weights, true, collision_checker);
                    RCLCPP_INFO(node_->get_logger(), "[solve] obj=%d place/offset/original: %s", obj_id, obj_data.place_offset_orig.success ? "SUCCESS" : "FAILED");
                }
                if (obj_data.has_place_offset_sym_pose) {
                    obj_data.place_offset_sym = solveOneIK(ik_solver, obj_data.place_offset_sym_pose, place_ik_seed, weights, true, collision_checker);
                    RCLCPP_INFO(node_->get_logger(), "[solve] obj=%d place/offset/symmetric: %s", obj_id, obj_data.place_offset_sym.success ? "SUCCESS" : "FAILED");
                }
            }
        }
    }
    
    // === Pass 2: 求解所有 TARGET (轻量 solveSimpleIK: 用同 variant 的 offset q 作为 seed) ===
    RCLCPP_INFO(node_->get_logger(), "[solve] V3.6 Pass 2: Solving TARGET poses (simple IK from offset seed)...");
    for (auto& [obj_id, obj_data] : object_data_map) {
        if (need_grasp && obj_data.has_grasp_target_orig_pose && obj_data.grasp_offset_orig.success) {
            obj_data.grasp_target_orig = solveSimpleIK(ik_solver, obj_data.grasp_target_orig_pose, obj_data.grasp_offset_orig.q_sol);
            RCLCPP_INFO(node_->get_logger(), "[solve] obj=%d grasp/target/original (simpleIK): %s", obj_id, obj_data.grasp_target_orig.success ? "SUCCESS" : "FAILED");
        }
        if (need_grasp && obj_data.has_grasp_target_sym_pose && obj_data.grasp_offset_sym.success) {
            obj_data.grasp_target_sym = solveSimpleIK(ik_solver, obj_data.grasp_target_sym_pose, obj_data.grasp_offset_sym.q_sol);
            RCLCPP_INFO(node_->get_logger(), "[solve] obj=%d grasp/target/symmetric (simpleIK): %s", obj_id, obj_data.grasp_target_sym.success ? "SUCCESS" : "FAILED");
        }
        if (need_place && obj_data.has_place_target_orig_pose && obj_data.place_offset_orig.success) {
            obj_data.place_target_orig = solveSimpleIK(ik_solver, obj_data.place_target_orig_pose, obj_data.place_offset_orig.q_sol);
            RCLCPP_INFO(node_->get_logger(), "[solve] obj=%d place/target/original (simpleIK): %s", obj_id, obj_data.place_target_orig.success ? "SUCCESS" : "FAILED");
        }
        if (need_place && obj_data.has_place_target_sym_pose && obj_data.place_offset_sym.success) {
            obj_data.place_target_sym = solveSimpleIK(ik_solver, obj_data.place_target_sym_pose, obj_data.place_offset_sym.q_sol);
            RCLCPP_INFO(node_->get_logger(), "[solve] obj=%d place/target/symmetric (simpleIK): %s", obj_id, obj_data.place_target_sym.success ? "SUCCESS" : "FAILED");
        }
    }
    
    // ========================================================
    // Step 2: 对每个物体选择最优 Grasp 组合
    // ========================================================
    for (auto& [obj_id, obj_data] : object_data_map) {
        g1_interfaces::msg::ObjectIKSorted result;
        result.object_info = obj_data.object_info;
        result.action_info = action_info;
        result.action_comp.type = action_type;
        result.action_comp.stage = stage;
        result.action_comp.arm = arm;
        
        // ============================================================
        // IK 成功条件 (根据 action_type 判断):
        // GRASP 模式: grasp target + grasp offset 至少各一个成功
        // PLACE 模式: V3.5: place target + place offset 至少各一个成功 (orig 或 sym)
        // BOTH 模式: 所有条件都满足
        // ============================================================
        bool grasp_target_ok = obj_data.grasp_target_orig.success || obj_data.grasp_target_sym.success;
        bool grasp_offset_ok = obj_data.grasp_offset_orig.success || obj_data.grasp_offset_sym.success;
        // V3.5: place 也支持对称
        bool place_target_ok = obj_data.place_target_orig.success || obj_data.place_target_sym.success;
        bool place_offset_ok = obj_data.place_offset_orig.success || obj_data.place_offset_sym.success;
        
        bool all_ok = false;
        // action_upper already computed above in Pass 1b
        
        if (action_upper == "GRASP") {
            // GRASP 模式: 只检查 grasp 相关条件
            all_ok = grasp_target_ok && grasp_offset_ok;
        } else if (action_upper == "PLACE") {
            // PLACE 模式: 只检查 place 相关条件
            all_ok = place_target_ok && place_offset_ok;
        } else {
            // BOTH 模式: 检查所有条件
            all_ok = grasp_target_ok && grasp_offset_ok && place_target_ok && place_offset_ok;
        }
        
        if (!all_ok) {
            RCLCPP_WARN(node_->get_logger(),
                "[SemanticIKOptimal] Skipping object %d (mode=%s): grasp_target=%d, grasp_offset=%d, place_target=%d, place_offset=%d",
                obj_id, action_upper.c_str(), grasp_target_ok, grasp_offset_ok, place_target_ok, place_offset_ok);
            result.ik_success = false;
            result.sort_cost = std::numeric_limits<double>::max();
            sorted_results.push_back(result);
            continue;
        }
        
        // 根据 action_type 分别处理
        if (action_upper == "PLACE") {
            // ========== PLACE 模式: V3.5 - 选择最优 Place 组合 ==========
            
            // 计算 Place 组合的代价 (与 Grasp 组合逻辑一致)
            struct PlaceCombo {
                std::string target_variant;
                std::string offset_variant;
                double total_cost;
                const SingleIKResult* target_ik;
                const SingleIKResult* offset_ik;
            };
            
            std::vector<PlaceCombo> place_combos;
            
            auto addPlaceCombo = [&](const std::string& tv, const std::string& ov,
                                     const SingleIKResult& t_ik, const SingleIKResult& o_ik) {
                if (t_ik.success && o_ik.success && t_ik.collision_free && o_ik.collision_free) {
                    PlaceCombo c;
                    c.target_variant = tv;
                    c.offset_variant = ov;
                    c.total_cost = t_ik.cost.cost_total + o_ik.cost.cost_total;
                    c.target_ik = &t_ik;
                    c.offset_ik = &o_ik;
                    place_combos.push_back(c);
                }
            };
            
            // V3.5: 2 种组合: target 和 offset 必须使用相同的 variant
            // (LIN 轨迹从 offset → target 是直线运动，不能同时改变末端姿态)
            addPlaceCombo("original", "original", obj_data.place_target_orig, obj_data.place_offset_orig);
            addPlaceCombo("symmetric", "symmetric", obj_data.place_target_sym, obj_data.place_offset_sym);
            
            if (place_combos.empty()) {
                RCLCPP_WARN(node_->get_logger(),
                    "[SemanticIKOptimal] Object %d PLACE: No valid place combo found (IK failed or collision)",
                    obj_id);
                result.ik_success = false;
                result.sort_cost = std::numeric_limits<double>::max();
                sorted_results.push_back(result);
                continue;
            }
            
            // 选择 cost 最小的组合
            auto best_place = std::min_element(place_combos.begin(), place_combos.end(),
                [](const PlaceCombo& a, const PlaceCombo& b) {
                    return a.total_cost < b.total_cost;
                });
            
            RCLCPP_INFO(node_->get_logger(),
                "[SemanticIKOptimal] Object %d PLACE: Best combo (%s,%s), cost=%.4f, %zu combos total",
                obj_id, best_place->target_variant.c_str(), best_place->offset_variant.c_str(),
                best_place->total_cost, place_combos.size());
            
            result.ik_success = true;
            
            // Place 部分
            result.q_place_target = best_place->target_ik->q_sol;
            result.q_place_offset = best_place->offset_ik->q_sol;
            result.ik_place_target_comp = best_place->target_ik->cost;
            result.ik_place_offset_comp = best_place->offset_ik->cost;
            result.place_total_cost = best_place->total_cost;
            
            // V3.5: 记录 place variant 信息
            result.place_target_variant = best_place->target_variant;
            result.place_offset_variant = best_place->offset_variant;
            
            // Grasp 部分留空 (PLACE 模式不需要)
            result.grasp_target_variant = "";
            result.grasp_offset_variant = "";
            result.grasp_total_cost = 0.0;
            
            // 兼容旧接口: 使用 place 数据填充
            result.q_target = result.q_place_target;
            result.q_offset = result.q_place_offset;
            result.ik_target_comp = result.ik_place_target_comp;
            result.ik_offset_comp = result.ik_place_offset_comp;
            
            // 总排序代价
            result.sort_cost = result.place_total_cost;
            
            // 存储到 Holder (target + offset 两条)
            {
                IKJointsHolderEntry entry_target;
                entry_target.object_info = obj_data.object_info;
                entry_target.action_info = action_info;
                entry_target.action_comp.type = "PLACE";
                entry_target.action_comp.stage = stage;
                entry_target.action_comp.arm = arm;
                entry_target.pose_type = "target";
                entry_target.pose_variant = best_place->target_variant;  // V3.5
                entry_target.cost = result.ik_place_target_comp;
                entry_target.data.joint_names = {"j1", "j2", "j3", "j4", "j5", "j6", "j7"};
                entry_target.data.positions = result.q_place_target;
                holder_manager_.ikJointsHolder().add(entry_target);
                
                IKJointsHolderEntry entry_offset;
                entry_offset.object_info = obj_data.object_info;
                entry_offset.action_info = action_info;
                entry_offset.action_comp.type = "PLACE";
                entry_offset.action_comp.stage = stage;
                entry_offset.action_comp.arm = arm;
                entry_offset.pose_type = "offset";
                entry_offset.pose_variant = best_place->offset_variant;  // V3.5
                entry_offset.cost = result.ik_place_offset_comp;
                entry_offset.data.joint_names = {"j1", "j2", "j3", "j4", "j5", "j6", "j7"};
                entry_offset.data.positions = result.q_place_offset;
                result.q_sol_id = holder_manager_.ikJointsHolder().add(entry_offset);
            }
            
            sorted_results.push_back(result);
            
        } else {
            // ========== GRASP 或 BOTH 模式: 需要计算 Grasp 组合 ==========
            
            // 计算 4 种 Grasp 组合的代价
            struct GraspCombo {
                std::string target_variant;
                std::string offset_variant;
                double total_cost;
                const SingleIKResult* target_ik;
                const SingleIKResult* offset_ik;
            };
            
            std::vector<GraspCombo> combos;
            
            auto addCombo = [&](const std::string& tv, const std::string& ov,
                               const SingleIKResult& t_ik, const SingleIKResult& o_ik) {
                if (t_ik.success && o_ik.success && t_ik.collision_free && o_ik.collision_free) {
                    GraspCombo c;
                    c.target_variant = tv;
                    c.offset_variant = ov;
                    c.total_cost = t_ik.cost.cost_total + o_ik.cost.cost_total;
                    c.target_ik = &t_ik;
                    c.offset_ik = &o_ik;
                    combos.push_back(c);
                }
            };
            
            // 4 种组合: (target_orig/sym) x (offset_orig/sym)
            addCombo("original", "original", obj_data.grasp_target_orig, obj_data.grasp_offset_orig);
            addCombo("original", "symmetric", obj_data.grasp_target_orig, obj_data.grasp_offset_sym);
            addCombo("symmetric", "original", obj_data.grasp_target_sym, obj_data.grasp_offset_orig);
            addCombo("symmetric", "symmetric", obj_data.grasp_target_sym, obj_data.grasp_offset_sym);
            
            if (combos.empty()) {
                RCLCPP_WARN(node_->get_logger(),
                    "[SemanticIKOptimal] Object %d: No valid grasp combo found", obj_id);
                result.ik_success = false;
                result.sort_cost = std::numeric_limits<double>::max();
                sorted_results.push_back(result);
                continue;
            }
            
            // 选择 cost 最小的组合
            auto best_combo = std::min_element(combos.begin(), combos.end(),
                [](const GraspCombo& a, const GraspCombo& b) {
                    return a.total_cost < b.total_cost;
                });
            
            // 填充结果
            result.ik_success = true;
            
            // Grasp 部分
            result.grasp_target_variant = best_combo->target_variant;
            result.grasp_offset_variant = best_combo->offset_variant;
            result.q_grasp_target = best_combo->target_ik->q_sol;
            result.q_grasp_offset = best_combo->offset_ik->q_sol;
            result.ik_grasp_target_comp = best_combo->target_ik->cost;
            result.ik_grasp_offset_comp = best_combo->offset_ik->cost;
            result.grasp_total_cost = best_combo->total_cost;
            
            // Place 部分 (只在 BOTH 模式下有数据)
            if (action_upper == "BOTH") {
                // V3.5: Place 组合选择 (串联: grasp 选完后独立选 place)
                struct PlaceCombo {
                    std::string target_variant;
                    std::string offset_variant;
                    double total_cost;
                    const SingleIKResult* target_ik;
                    const SingleIKResult* offset_ik;
                };
                
                std::vector<PlaceCombo> place_combos;
                
                auto addPlaceCombo = [&](const std::string& tv, const std::string& ov,
                                         const SingleIKResult& t_ik, const SingleIKResult& o_ik) {
                    if (t_ik.success && o_ik.success && t_ik.collision_free && o_ik.collision_free) {
                        PlaceCombo c;
                        c.target_variant = tv;
                        c.offset_variant = ov;
                        c.total_cost = t_ik.cost.cost_total + o_ik.cost.cost_total;
                        c.target_ik = &t_ik;
                        c.offset_ik = &o_ik;
                        place_combos.push_back(c);
                    }
                };
                
                // V3.5: 2 种组合 (同 variant)
                addPlaceCombo("original", "original", obj_data.place_target_orig, obj_data.place_offset_orig);
                addPlaceCombo("symmetric", "symmetric", obj_data.place_target_sym, obj_data.place_offset_sym);
                
                if (!place_combos.empty()) {
                    auto best_place = std::min_element(place_combos.begin(), place_combos.end(),
                        [](const PlaceCombo& a, const PlaceCombo& b) {
                            return a.total_cost < b.total_cost;
                        });
                    
                    result.q_place_target = best_place->target_ik->q_sol;
                    result.q_place_offset = best_place->offset_ik->q_sol;
                    result.ik_place_target_comp = best_place->target_ik->cost;
                    result.ik_place_offset_comp = best_place->offset_ik->cost;
                    result.place_total_cost = best_place->total_cost;
                    result.place_target_variant = best_place->target_variant;
                    result.place_offset_variant = best_place->offset_variant;
                    
                    RCLCPP_INFO(node_->get_logger(),
                        "[SemanticIKOptimal] Object %d BOTH: Place best combo (%s,%s), cost=%.4f, %zu combos",
                        obj_id, best_place->target_variant.c_str(), best_place->offset_variant.c_str(),
                        best_place->total_cost, place_combos.size());
                } else {
                    RCLCPP_WARN(node_->get_logger(),
                        "[SemanticIKOptimal] Object %d BOTH: No valid place combo, marking failed", obj_id);
                    result.ik_success = false;
                    result.sort_cost = std::numeric_limits<double>::max();
                    sorted_results.push_back(result);
                    continue;
                }
            } else {
                // GRASP 模式: place 部分留空
                result.place_total_cost = 0.0;
            }
            
            // 兼容旧接口 (deprecated)
            result.q_target = result.q_grasp_target;
            result.q_offset = result.q_grasp_offset;
            result.ik_target_comp = result.ik_grasp_target_comp;
            result.ik_offset_comp = result.ik_grasp_offset_comp;
            
            // 总排序代价
            result.sort_cost = result.grasp_total_cost + result.place_total_cost;
            
            // 存储到 Holder
            IKJointsHolderEntry entry;
            entry.object_info = obj_data.object_info;
            entry.action_info = action_info;
            entry.action_comp.type = action_type;
            entry.action_comp.stage = stage;
            entry.action_comp.arm = arm;
            entry.cost = result.ik_grasp_target_comp;  // 使用 grasp target 的代价
            entry.data.positions = result.q_grasp_target;
            result.q_sol_id = holder_manager_.ikJointsHolder().add(entry);
            
            sorted_results.push_back(result);
        }
    }
    
    // ========================================================
    // Step 3: 按总代价排序 (升序)
    // ========================================================
    std::sort(sorted_results.begin(), sorted_results.end(),
        [](const auto& a, const auto& b) {
            return a.sort_cost < b.sort_cost;
        }
    );
    
    return sorted_results;
}

// ============================================================
// SemanticIKOptimal::solveAllGraspCombos 实现
// 返回所有有效的 Grasp Combo，不做选择，供 GraspModule 在 Planning 后选择
// ============================================================
std::vector<ObjectGraspCombosResult> SemanticIKOptimal::solveAllGraspCombos(
    const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
    const g1_interfaces::msg::ActionInfo& action_info,
    const std::string& stage,
    const std::string& arm,
    const std::vector<double>& q_current
) {
    std::vector<ObjectGraspCombosResult> results;
    
    // Choose solver based on arm
    std::string arm_lower = arm;
    std::transform(arm_lower.begin(), arm_lower.end(), arm_lower.begin(), ::tolower);
    IKKinematicFunctions* ik_solver = (arm_lower == "left") ? ik_left_.get() : ik_right_.get();
    
    IKCostWeights weights;
    
    // V3.0: 创建碰撞检测回调
    CollisionCheckFunc collision_checker = [this, &arm](const std::vector<double>& joint_positions, std::string* collision_pair) {
        return this->checkCollisionFree(arm, joint_positions, collision_pair);
    };
    
    // ========================================================
    // Step 1: V3.6 两阶段 IK 求解
    // Pass 1: 收集所有 pose，求解 OFFSET (完整 solveOneIK)
    // Pass 2: 用 offset q 作为 seed，求解 TARGET (轻量 solveSimpleIK)
    // ========================================================
    std::map<int32_t, ObjectIKData> object_data_map;
    
    RCLCPP_INFO(node_->get_logger(), 
        "[SemanticIKOptimal::solveAllGraspCombos] V3.6: Processing %zu targets, arm=%s",
        plan_targets.size(), arm.c_str());
    
    // === Pass 1a: 收集所有 pose 并按 object_id 分组 ===
    for (const auto& target : plan_targets) {
        int32_t obj_id = target.object_info.object_id;
        
        if (object_data_map.find(obj_id) == object_data_map.end()) {
            object_data_map[obj_id].object_id = obj_id;
            object_data_map[obj_id].object_info = target.object_info;
        }
        
        auto& obj_data = object_data_map[obj_id];
        bool is_grasp = (target.action_type == "grasp");
        bool is_target = (target.pose_type == "target");
        bool is_original = (target.pose_variant == "original");
        
        // V3.6: solveAllGraspCombos 只处理 grasp 点，place 点由 PlaceModule 独立处理
        if (!is_grasp) {
            continue;  // 跳过 place 类型的 target
        }
        
        // 存储 grasp pose 以备后续 IK 求解
        if (is_target) {
            if (is_original) { obj_data.grasp_target_orig_pose = target.object_pose; obj_data.has_grasp_target_orig_pose = true; }
            else { obj_data.grasp_target_sym_pose = target.object_pose; obj_data.has_grasp_target_sym_pose = true; }
        } else {
            if (is_original) { obj_data.grasp_offset_orig_pose = target.object_pose; obj_data.has_grasp_offset_orig_pose = true; }
            else { obj_data.grasp_offset_sym_pose = target.object_pose; obj_data.has_grasp_offset_sym_pose = true; }
        }
    }
    
    // === Pass 1b: 求解 Grasp OFFSET (完整 solveOneIK: 20 seeds + cost + collision) ===
    RCLCPP_INFO(node_->get_logger(), "[solveAllGraspCombos] V3.6 Pass 1: Solving grasp OFFSET poses (full IK)...");
    for (auto& [obj_id, obj_data] : object_data_map) {
        if (obj_data.has_grasp_offset_orig_pose) {
            obj_data.grasp_offset_orig = solveOneIK(ik_solver, obj_data.grasp_offset_orig_pose, q_current, weights, true, collision_checker);
            RCLCPP_INFO(node_->get_logger(), "[solveAllGraspCombos] obj=%d grasp/offset/original: %s",
                obj_id, obj_data.grasp_offset_orig.success ? "SUCCESS" : "FAILED");
        }
        if (obj_data.has_grasp_offset_sym_pose) {
            obj_data.grasp_offset_sym = solveOneIK(ik_solver, obj_data.grasp_offset_sym_pose, q_current, weights, true, collision_checker);
            RCLCPP_INFO(node_->get_logger(), "[solveAllGraspCombos] obj=%d grasp/offset/symmetric: %s",
                obj_id, obj_data.grasp_offset_sym.success ? "SUCCESS" : "FAILED");
        }
    }
    
    // === Pass 2: 求解 Grasp TARGET (轻量 solveSimpleIK: 用同 variant 的 offset q 作为 seed) ===
    RCLCPP_INFO(node_->get_logger(), "[solveAllGraspCombos] V3.6 Pass 2: Solving grasp TARGET poses (simple IK from offset seed)...");
    for (auto& [obj_id, obj_data] : object_data_map) {
        if (obj_data.has_grasp_target_orig_pose && obj_data.grasp_offset_orig.success) {
            obj_data.grasp_target_orig = solveSimpleIK(ik_solver, obj_data.grasp_target_orig_pose, obj_data.grasp_offset_orig.q_sol);
            RCLCPP_INFO(node_->get_logger(), "[solveAllGraspCombos] obj=%d grasp/target/original (simpleIK from offset): %s",
                obj_id, obj_data.grasp_target_orig.success ? "SUCCESS" : "FAILED");
        }
        if (obj_data.has_grasp_target_sym_pose && obj_data.grasp_offset_sym.success) {
            obj_data.grasp_target_sym = solveSimpleIK(ik_solver, obj_data.grasp_target_sym_pose, obj_data.grasp_offset_sym.q_sol);
            RCLCPP_INFO(node_->get_logger(), "[solveAllGraspCombos] obj=%d grasp/target/symmetric (simpleIK from offset): %s",
                obj_id, obj_data.grasp_target_sym.success ? "SUCCESS" : "FAILED");
        }
    }
    
    // === 存储所有成功的 IK 到 ikJointsHolder ===
    for (auto& [obj_id, obj_data] : object_data_map) {
        // Helper lambda for storing IK to holder
        auto storeToHolder = [&](const std::string& action_type, const std::string& pose_type,
                                  const std::string& pose_variant, const SingleIKResult& ik_result) {
            if (!ik_result.success) return;
            IKJointsHolderEntry entry;
            entry.object_info = obj_data.object_info;
            entry.action_info = action_info;
            entry.action_comp.type = action_type;
            entry.action_comp.stage = stage;
            entry.action_comp.arm = arm;
            entry.pose_type = pose_type;
            entry.pose_variant = pose_variant;
            entry.cost = ik_result.cost;
            entry.data.joint_names = {"j1", "j2", "j3", "j4", "j5", "j6", "j7"};
            entry.data.positions = ik_result.q_sol;
            holder_manager_.ikJointsHolder().add(entry);
        };
        
        // V3.6: 只存储 Grasp IK (Place 由 PlaceModule 独立处理)
        storeToHolder("GRASP", "target", "original", obj_data.grasp_target_orig);
        storeToHolder("GRASP", "target", "symmetric", obj_data.grasp_target_sym);
        storeToHolder("GRASP", "offset", "original", obj_data.grasp_offset_orig);
        storeToHolder("GRASP", "offset", "symmetric", obj_data.grasp_offset_sym);
    }
    
    // ========================================================
    // Step 2: 构建所有有效的 Grasp Combo
    // ========================================================
    for (auto& [obj_id, obj_data] : object_data_map) {
        ObjectGraspCombosResult obj_result;
        obj_result.object_info = obj_data.object_info;
        obj_result.action_info = action_info;
        obj_result.arm = arm;
        obj_result.stage = stage;
        
        // V3.0: 构建 combo 并进行碰撞检测
        auto tryAddCombo = [&](const std::string& tv, const std::string& ov,
                               const SingleIKResult& t_ik, const SingleIKResult& o_ik) {
            if (t_ik.success && o_ik.success) {
                GraspComboIKResult combo;
                combo.ik_success = true;
                combo.target_variant = tv;
                combo.offset_variant = ov;
                combo.q_target = t_ik.q_sol;
                combo.q_offset = o_ik.q_sol;
                combo.ik_target_comp = t_ik.cost;
                combo.ik_offset_comp = o_ik.cost;
                combo.total_ik_cost = t_ik.cost.cost_total + o_ik.cost.cost_total;
                
                // V3.0: 碰撞检测结果直接从IK阶段获取（已在solveOneIK中完成）
                combo.collision_checked = true;
                combo.target_collision_free = t_ik.collision_free;
                combo.offset_collision_free = o_ik.collision_free;
                combo.combo_collision_free = combo.target_collision_free && combo.offset_collision_free;
                
                // 构建碰撞错误信息
                if (!combo.combo_collision_free) {
                    if (!combo.target_collision_free) {
                        combo.collision_error_msg = "target: " + t_ik.collision_pair;
                    }
                    if (!combo.offset_collision_free) {
                        if (!combo.collision_error_msg.empty()) {
                            combo.collision_error_msg += "; ";
                        }
                        combo.collision_error_msg += "offset: " + o_ik.collision_pair;
                    }
                }
                
                obj_result.combos.push_back(combo);
                
                // 日志: 包含碰撞检测结果
                RCLCPP_INFO(node_->get_logger(),
                    "[solveAllGraspCombos] Object %d: Combo (%s, %s), cost=%.4f, collision_free=%s%s",
                    obj_id, tv.c_str(), ov.c_str(), combo.total_ik_cost,
                    combo.combo_collision_free ? "YES" : "NO",
                    combo.combo_collision_free ? "" : 
                        (std::string(" [") + combo.collision_error_msg + "]").c_str());
            }
        };
        
        // 2 种组合: target 和 offset 必须使用相同的 variant (original 或 symmetric)
        // 因为 LIN 轨迹从 offset → target 是直线运动，不能同时改变末端姿态
        // 错误组合 (original, symmetric) 会导致直线运动中手腕需要旋转180°，物理上不可行
        tryAddCombo("original", "original", obj_data.grasp_target_orig, obj_data.grasp_offset_orig);
        tryAddCombo("symmetric", "symmetric", obj_data.grasp_target_sym, obj_data.grasp_offset_sym);
        
        // V3.0: 统计碰撞检测结果
        size_t collision_free_count = 0;
        for (const auto& combo : obj_result.combos) {
            if (combo.combo_collision_free) {
                collision_free_count++;
            }
        }
        
        if (obj_result.combos.empty()) {
            RCLCPP_WARN(node_->get_logger(),
                "[solveAllGraspCombos] Object %d: No valid grasp combo found (IK failed)", obj_id);
        } else if (collision_free_count == 0) {
            RCLCPP_WARN(node_->get_logger(),
                "[solveAllGraspCombos] Object %d: %zu combos found but ALL have collisions!",
                obj_id, obj_result.combos.size());
        } else {
            RCLCPP_INFO(node_->get_logger(),
                "[solveAllGraspCombos] Object %d: %zu/%zu grasp combos are collision-free", 
                obj_id, collision_free_count, obj_result.combos.size());
        }
        
        // V3.6: Place IK 不再在 solveAllGraspCombos 中处理
        // PlaceModule::init() 独立使用 solve(PLACE) 求解 place 点
        obj_result.place_ik_success = false;  // 标记未处理
        
        results.push_back(obj_result);
    }
    
    return results;
}

// ============================================================
// SemanticPlanner 实现
// ============================================================

SemanticPlanner::SemanticPlanner(rclcpp::Node::SharedPtr node)
    : node_(node)
{
    // 初始化 MoveGroupInterfaces
    // 注意: MoveGroupInterface 需要 Node 选项中开启 spin，或者外部有执行器在跑
    std::string left_group = "left_arm";
    std::string right_group = "right_arm";
    std::string dual_group = "dual_arm";

    // Try to get group names from node parameters
    if (node_->has_parameter("left_arm_group")) {
        node_->get_parameter("left_arm_group", left_group);
    }
    if (node_->has_parameter("right_arm_group")) {
        node_->get_parameter("right_arm_group", right_group);
    }
    if (node_->has_parameter("dual_arm_group")) {
        node_->get_parameter("dual_arm_group", dual_group);
    }

    left_arm_group_ = std::make_shared<moveit::planning_interface::MoveGroupInterface>(node_, left_group);
    right_arm_group_ = std::make_shared<moveit::planning_interface::MoveGroupInterface>(node_, right_group);
    dual_arm_group_ = std::make_shared<moveit::planning_interface::MoveGroupInterface>(node_, dual_group);
    
    RCLCPP_INFO(node_->get_logger(), "[SemanticPlanner] Initialized groups: %s, %s, %s",
        left_group.c_str(), right_group.c_str(), dual_group.c_str());
}

std::string SemanticPlanner::getPlannerPipelineName(PlannerAlgorithm algorithm) {
    switch (algorithm) {
        case PlannerAlgorithm::PILZ_LIN:
            return "pilz_industrial_motion_planner";
        default:
            return "ompl";
    }
}

std::string SemanticPlanner::getPlannerPluginName(PlannerAlgorithm algorithm) {
    switch (algorithm) {
        case PlannerAlgorithm::RRT_CONNECT:
            return "RRTConnect";  // 使用配置文件中的实际名称
        case PlannerAlgorithm::RRT_STAR:
            return "RRTstar";  // 使用配置文件中的实际名称
        case PlannerAlgorithm::PILZ_LIN:
            return "LIN";
        default:
            return "RRTConnect";
    }
}

PlanResult SemanticPlanner::plan(
    PlannerType planner_type,
    PlannerAlgorithm algorithm,
    const std::string& arm,
    const std::vector<double>& q_init,
    const std::vector<double>& q_final
) {
    PlanResult result;
    
    // 1. 获取 MoveGroup (case insensitive)
    std::string arm_lower = arm;
    std::transform(arm_lower.begin(), arm_lower.end(), arm_lower.begin(), ::tolower);
    auto move_group = (arm_lower == "left") ? left_arm_group_ : right_arm_group_;

    if (!move_group) {
        result.success = false;
        result.error_msg = "MoveGroup not initialized";
        return result;
    }
    
    // 2. 设置规划器
    std::string pipeline_id = getPlannerPipelineName(algorithm);
    if (!pipeline_id.empty()) {
        move_group->setPlanningPipelineId(pipeline_id);
    }

    std::string planner_id = getPlannerPluginName(algorithm);
    if (!planner_id.empty()) {
        move_group->setPlannerId(planner_id);
    }
    
    // 根据 planner_type 设置不同的速度/加速度缩放因子
    // V3.3: 降低 FREE_SPACE 速度，适配 HC 模式的跟踪能力
    if (planner_type == PlannerType::LINEAR) {
        // LINEAR 规划 (PILZ): 线性轨迹速度
        move_group->setMaxVelocityScalingFactor(0.08);
        move_group->setMaxAccelerationScalingFactor(0.08);
    } else {
        // FREE_SPACE 规划 (OMPL): 适配 HC 模式 (Kp=100, Kd=2.5)
        // 0.25: 最大关节速度约 ~0.75 rad/s
        move_group->setMaxVelocityScalingFactor(0.25);
        move_group->setMaxAccelerationScalingFactor(0.25);
    }
    
    // 设置目标容差（提高PILZ LIN的精度）
    if (planner_type == PlannerType::LINEAR) {
        move_group->setGoalJointTolerance(0.001);  // 1e-3 rad ≈ 0.057 deg
        move_group->setGoalPositionTolerance(0.0001);  // 0.1 mm
        move_group->setGoalOrientationTolerance(0.001);  // ~0.057 deg
    }

    // 3. 设置起点
    auto current_state = move_group->getCurrentState(5.0);  // 5秒超时
    if (!current_state) {
        result.success = false;
        result.error_msg = "Failed to get current robot state - joint_states not published?";
        RCLCPP_ERROR(node_->get_logger(), "[SemanticPlanner::plan] %s", result.error_msg.c_str());
        return result;
    }
    moveit::core::RobotState start_state(*current_state);
    start_state.setJointGroupPositions(move_group->getName(), q_init);
    move_group->setStartState(start_state);
    
    // Set Planning Time (Dynamic lookup)
    double planning_time = 5.0;
    if (node_->has_parameter("planning_time")) {
        node_->get_parameter("planning_time", planning_time);
    }
    move_group->setPlanningTime(planning_time);

    // 4. 设置终点
    move_group->setJointValueTarget(q_final);
    
    // 6. 执行规划
    RCLCPP_INFO(node_->get_logger(), "[SemanticPlanner::plan] Starting plan for arm=%s, pipeline=%s, planner=%s",
               arm.c_str(), pipeline_id.c_str(), planner_id.c_str());
    RCLCPP_INFO(node_->get_logger(), "[SemanticPlanner::plan] q_init: [%.3f, %.3f, %.3f, %.3f, %.3f, %.3f, %.3f]",
               q_init[0], q_init[1], q_init[2], q_init[3], q_init[4], q_init[5], q_init[6]);
    RCLCPP_INFO(node_->get_logger(), "[SemanticPlanner::plan] q_final: [%.3f, %.3f, %.3f, %.3f, %.3f, %.3f, %.3f]",
               q_final[0], q_final[1], q_final[2], q_final[3], q_final[4], q_final[5], q_final[6]);
    
    moveit::planning_interface::MoveGroupInterface::Plan my_plan;
    moveit::core::MoveItErrorCode code = move_group->plan(my_plan);
    
    RCLCPP_INFO(node_->get_logger(), "[SemanticPlanner::plan] Plan result code: %d (SUCCESS=1, PLANNING_FAILED=-1, ABORT=-31)",
               code.val);
    
    if (code == moveit::core::MoveItErrorCode::SUCCESS) {
        result.success = true;
        result.planner_name = planner_id;
        result.plan_time = my_plan.planning_time_;  // 获取规划时间
        result.trajectory = my_plan.trajectory_.joint_trajectory;
        
        // 验证轨迹首尾点与输入是否一致
        if (!result.trajectory.points.empty()) {
            const auto& first_pt = result.trajectory.points.front();
            const auto& last_pt = result.trajectory.points.back();
            
            // 打印输入的 q_init/q_final 与实际轨迹首尾点的对比
            RCLCPP_INFO(node_->get_logger(), "[SemanticPlanner::plan] Trajectory boundary verification:");
            RCLCPP_INFO(node_->get_logger(), "  INPUT  q_init:  [%.4f, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f]",
                q_init[0], q_init[1], q_init[2], q_init[3], q_init[4], q_init[5], q_init[6]);
            RCLCPP_INFO(node_->get_logger(), "  ACTUAL q_start: [%.4f, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f]",
                first_pt.positions[0], first_pt.positions[1], first_pt.positions[2], first_pt.positions[3],
                first_pt.positions[4], first_pt.positions[5], first_pt.positions[6]);
            
            // 打印终点信息（包括倒数第二个点）
            if (result.trajectory.points.size() >= 2) {
                const auto& second_last_pt = result.trajectory.points[result.trajectory.points.size() - 2];
                RCLCPP_INFO(node_->get_logger(), "  INPUT  q_final:    [%.4f, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f]",
                    q_final[0], q_final[1], q_final[2], q_final[3], q_final[4], q_final[5], q_final[6]);
                RCLCPP_INFO(node_->get_logger(), "  ACTUAL q_end[-2]:  [%.4f, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f]",
                    second_last_pt.positions[0], second_last_pt.positions[1], second_last_pt.positions[2], 
                    second_last_pt.positions[3], second_last_pt.positions[4], second_last_pt.positions[5], 
                    second_last_pt.positions[6]);
                RCLCPP_INFO(node_->get_logger(), "  ACTUAL q_end[-1]:  [%.4f, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f]",
                    last_pt.positions[0], last_pt.positions[1], last_pt.positions[2], last_pt.positions[3],
                    last_pt.positions[4], last_pt.positions[5], last_pt.positions[6]);
            } else {
                RCLCPP_INFO(node_->get_logger(), "  INPUT  q_final: [%.4f, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f]",
                    q_final[0], q_final[1], q_final[2], q_final[3], q_final[4], q_final[5], q_final[6]);
                RCLCPP_INFO(node_->get_logger(), "  ACTUAL q_end:   [%.4f, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f]",
                    last_pt.positions[0], last_pt.positions[1], last_pt.positions[2], last_pt.positions[3],
                    last_pt.positions[4], last_pt.positions[5], last_pt.positions[6]);
            }
            
            // 计算最大偏差
            double max_start_diff = 0.0, max_end_diff = 0.0;
            int max_start_idx = -1, max_end_idx = -1;
            for (size_t i = 0; i < q_init.size() && i < first_pt.positions.size(); ++i) {
                double start_diff = std::abs(first_pt.positions[i] - q_init[i]);
                double end_diff = std::abs(last_pt.positions[i] - q_final[i]);
                if (start_diff > max_start_diff) {
                    max_start_diff = start_diff;
                    max_start_idx = i;
                }
                if (end_diff > max_end_diff) {
                    max_end_diff = end_diff;
                    max_end_idx = i;
                }
            }
            
            RCLCPP_INFO(node_->get_logger(), "  Max start diff: %.4f rad (%.2f deg) at joint[%d]",
                max_start_diff, max_start_diff * 180.0 / M_PI, max_start_idx);
            RCLCPP_INFO(node_->get_logger(), "  Max end diff:   %.4f rad (%.2f deg) at joint[%d]",
                max_end_diff, max_end_diff * 180.0 / M_PI, max_end_idx);
        }
        
        result.traj_distance = computeTrajectoryDistance(result.trajectory);
        RCLCPP_INFO(node_->get_logger(), "[SemanticPlanner::plan] SUCCESS! plan_time=%.3fs, traj_points=%zu",
                   result.plan_time, result.trajectory.points.size());
    } else {
        result.success = false;
        std::string error_name = "UNKNOWN";
        if (code.val == -1) error_name = "PLANNING_FAILED";
        else if (code.val == -6) error_name = "TIMED_OUT";
        else if (code.val == -10) error_name = "START_STATE_IN_COLLISION";
        else if (code.val == -12) error_name = "GOAL_IN_COLLISION";
        else if (code.val == -13) error_name = "GOAL_VIOLATES_PATH_CONSTRAINTS";
        else if (code.val == -16) error_name = "INVALID_GOAL_CONSTRAINTS";
        else if (code.val == -17) error_name = "INVALID_ROBOT_STATE";
        else if (code.val == -25) error_name = "COMMUNICATION_FAILURE";
        else if (code.val == -26) error_name = "START_STATE_INVALID";
        else if (code.val == -27) error_name = "GOAL_STATE_INVALID";
        else if (code.val == -30) error_name = "ABORT";
        else if (code.val == -31) error_name = "NO_IK_SOLUTION";
        result.error_msg = "Planning failed with code: " + std::to_string(code.val) + " (" + error_name + ")";
        RCLCPP_ERROR(node_->get_logger(), "[SemanticPlanner::plan] FAILED: %s", result.error_msg.c_str());
    }
    
    return result;
}

PlanResult SemanticPlanner::planDualArm(
    PlannerType planner_type,
    PlannerAlgorithm algorithm,
    const std::vector<double>& q_init_left,
    const std::vector<double>& q_final_left,
    const std::vector<double>& q_init_right,
    const std::vector<double>& q_final_right
) {
    (void)planner_type;  // Unused parameter
    PlanResult result;
    
    // 验证输入
    if (q_init_left.size() != 7 || q_final_left.size() != 7 ||
        q_init_right.size() != 7 || q_final_right.size() != 7) {
        result.success = false;
        result.error_msg = "Invalid joint vector size (expected 7 DOF each)";
        return result;
    }
    
    if (!dual_arm_group_) {
        result.success = false;
        result.error_msg = "Dual arm MoveGroup not initialized";
        return result;
    }
    
    // 获取 dual_arm group 的关节名称
    std::vector<std::string> joint_names = dual_arm_group_->getJointNames();
    RCLCPP_INFO(node_->get_logger(), "[SemanticPlanner::planDualArm] dual_arm joints: %zu", joint_names.size());
    
    // 构建 14DOF 起点和终点
    // dual_arm group 的关节顺序取决于 SRDF 定义 (通常是 left_arm 先, right_arm 后)
    std::vector<double> q_init_dual(14);
    std::vector<double> q_final_dual(14);
    
    // 假设顺序: left[0-6], right[7-13]
    for (size_t i = 0; i < 7; ++i) {
        q_init_dual[i] = q_init_left[i];
        q_init_dual[7 + i] = q_init_right[i];
        q_final_dual[i] = q_final_left[i];
        q_final_dual[7 + i] = q_final_right[i];
    }
    
    // 设置规划器
    std::string pipeline_id = getPlannerPipelineName(algorithm);
    std::string planner_id = getPlannerPluginName(algorithm);
    
    if (!pipeline_id.empty()) {
        dual_arm_group_->setPlanningPipelineId(pipeline_id);
    }
    dual_arm_group_->setPlannerId(planner_id);
    
    // 设置起点
    moveit::core::RobotStatePtr start_state = dual_arm_group_->getCurrentState();
    if (!start_state) {
        result.success = false;
        result.error_msg = "Failed to get current robot state for dual arm";
        return result;
    }
    start_state->setJointGroupPositions(dual_arm_group_->getName(), q_init_dual);
    dual_arm_group_->setStartState(*start_state);
    
    // 设置规划时间
    double planning_time = 5.0;
    if (node_->has_parameter("planning_time")) {
        node_->get_parameter("planning_time", planning_time);
    }
    dual_arm_group_->setPlanningTime(planning_time);
    
    // 设置终点
    dual_arm_group_->setJointValueTarget(q_final_dual);
    
    // 执行规划
    RCLCPP_INFO(node_->get_logger(), "[SemanticPlanner::planDualArm] Starting 14DOF plan, pipeline=%s, planner=%s",
               pipeline_id.c_str(), planner_id.c_str());
    
    moveit::planning_interface::MoveGroupInterface::Plan my_plan;
    moveit::core::MoveItErrorCode code = dual_arm_group_->plan(my_plan);
    
    RCLCPP_INFO(node_->get_logger(), "[SemanticPlanner::planDualArm] Plan result code: %d", code.val);
    
    if (code == moveit::core::MoveItErrorCode::SUCCESS) {
        result.success = true;
        result.planner_name = planner_id;
        result.plan_time = my_plan.planning_time_;
        result.trajectory = my_plan.trajectory_.joint_trajectory;
        result.traj_distance = computeTrajectoryDistance(result.trajectory);
        
        RCLCPP_INFO(node_->get_logger(), 
            "[SemanticPlanner::planDualArm] SUCCESS! plan_time=%.3fs, traj_points=%zu, joints=%zu",
            result.plan_time, result.trajectory.points.size(), result.trajectory.joint_names.size());
    } else {
        result.success = false;
        result.error_msg = "Dual arm planning failed with code: " + std::to_string(code.val);
        RCLCPP_ERROR(node_->get_logger(), "[SemanticPlanner::planDualArm] FAILED: %s", result.error_msg.c_str());
    }
    
    return result;
}

double SemanticPlanner::computeTrajectoryDistance(
    const trajectory_msgs::msg::JointTrajectory& trajectory
) {
    if (trajectory.points.size() < 2) {
        return 0.0;
    }
    
    double total_distance = 0.0;
    
    for (size_t i = 1; i < trajectory.points.size(); ++i) {
        const auto& prev = trajectory.points[i - 1].positions;
        const auto& curr = trajectory.points[i].positions;
        
        double segment_dist = 0.0;
        for (size_t j = 0; j < curr.size() && j < prev.size(); ++j) {
            double diff = curr[j] - prev[j];
            segment_dist += diff * diff;
        }
        total_distance += std::sqrt(segment_dist);
    }
    
    return total_distance;
}

// ============================================================
// SemanticPathPlanning 实现
// ============================================================

SemanticPathPlanning::SemanticPathPlanning(
    rclcpp::Node::SharedPtr node,
    TrajectoryHolderManager& holder_manager
) : node_(node),
    holder_manager_(holder_manager),
    planner_(std::make_unique<SemanticPlanner>(node))
{
}

g1_interfaces::msg::TrajData SemanticPathPlanning::convertToTrajData(
    const trajectory_msgs::msg::JointTrajectory& trajectory
) {
    g1_interfaces::msg::TrajData data;
    data.joint_names = trajectory.joint_names;
    
    if (!trajectory.points.empty()) {
        data.q_traj_start = trajectory.points.front().positions;
        data.q_traj_end = trajectory.points.back().positions;
    }
    
    for (const auto& pt : trajectory.points) {
        g1_interfaces::msg::TrajPoint traj_pt;
        traj_pt.positions = pt.positions;
        traj_pt.velocities = pt.velocities;
        traj_pt.accelerations = pt.accelerations;
        traj_pt.time_from_start = pt.time_from_start;
        data.points.push_back(traj_pt);
    }
    
    return data;
}

g1_interfaces::msg::PlanMsg SemanticPathPlanning::createPlanMsg(
    bool success,
    const g1_interfaces::msg::ObjectInfo& object_info,
    const g1_interfaces::msg::ActionInfo& action_info,
    const std::string& action_type,
    const std::string& stage,
    const std::string& arm,
    const PlanResult& result,
    int32_t traj_id
) {
    g1_interfaces::msg::PlanMsg msg;
    
    msg.success = success;
    msg.object_info = object_info;
    msg.action_info = action_info;
    
    msg.action_comp.type = action_type;
    msg.action_comp.stage = stage;
    msg.action_comp.arm = arm;
    
    msg.traj_id = traj_id;
    
    msg.traj_comp.traj_planner = result.planner_name;
    msg.traj_comp.plan_time = result.plan_time;
    msg.traj_comp.traj_distance = result.traj_distance;
    
    if (!success && !result.error_msg.empty()) {
        msg.error_msg = result.error_msg;
    }
    
    return msg;
}

g1_interfaces::msg::PlanMsg SemanticPathPlanning::quickPlanningValidate(
    const std::string& action_type,
    const std::string& arm,
    const std::string& stage,
    const std::vector<double>& q_start,
    const std::vector<double>& q_end,
    const g1_interfaces::msg::ObjectInfo& object_info,
    const g1_interfaces::msg::ActionInfo& action_info,
    const std::string& segment_name,
    PlannerAlgorithm algorithm
) {
    // Quick Planning: Free Space 验证，存入 initTempTrajHolder
    auto result = planner_->plan(
        PlannerType::FREE_SPACE,
        algorithm,
        arm,
        q_start,
        q_end
    );
    
    int32_t traj_id = 0;
    if (result.success) {
        TrajHolderEntry entry;
        entry.info.object_info = object_info;
        entry.info.action_info = action_info;
        entry.info.action_comp.type = action_type;
        entry.info.action_comp.stage = stage;
        entry.info.action_comp.arm = arm;
        
        entry.comp.traj_planner = result.planner_name;
        entry.comp.plan_time = result.plan_time;
        entry.comp.traj_distance = result.traj_distance;
        entry.comp.traj_segment.segment_type = g1_interfaces::msg::TrajSegment::FREE_SPACE;
        entry.comp.traj_segment.boundary_index = -1;
        
        entry.data = convertToTrajData(result.trajectory);
        
        // 存入临时 Holder，带统计信息 (is_stored = false 表示将被清除)
        traj_id = holder_manager_.initTempTrajHolder().addWithStats(
            entry, "init", segment_name, false);
    }
    
    return createPlanMsg(
        result.success,
        object_info,
        action_info,
        action_type + "_QUICK",
        stage,
        arm,
        result,
        traj_id
    );
}

LinearPlanPair SemanticPathPlanning::linearPlanningOngoing(
    const std::string& action_type,
    const std::string& arm,
    const std::string& stage,
    const std::vector<double>& q_offset,
    const std::vector<double>& q_target,
    const g1_interfaces::msg::ObjectInfo& object_info,
    const g1_interfaces::msg::ActionInfo& action_info,
    const std::string& segment_name
) {
    LinearPlanPair result_pair;
    
    // 打印输入参数以验证
    RCLCPP_INFO(node_->get_logger(), "[linearPlanningOngoing] %s %s, segment=%s",
               action_type.c_str(), arm.c_str(), segment_name.c_str());
    RCLCPP_INFO(node_->get_logger(), "  q_offset: [%.4f, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f]",
               q_offset[0], q_offset[1], q_offset[2], q_offset[3], q_offset[4], q_offset[5], q_offset[6]);
    RCLCPP_INFO(node_->get_logger(), "  q_target: [%.4f, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f]",
               q_target[0], q_target[1], q_target[2], q_target[3], q_target[4], q_target[5], q_target[6]);
    
    // ====== 解析 segment_name 获取 variant 信息 ======
    // segment_name 格式: "grasp_ongoing_<target_variant>_<offset_variant>" 或 "place_ongoing"
    // 例如: "grasp_ongoing_original_symmetric" -> target=original, offset=symmetric
    std::string target_variant = "";
    std::string offset_variant = "";
    
    // 查找 "ongoing_" 之后的内容
    size_t ongoing_pos = segment_name.find("ongoing_");
    if (ongoing_pos != std::string::npos) {
        std::string variant_part = segment_name.substr(ongoing_pos + 8);  // 跳过 "ongoing_"
        // 查找第一个 "_" 分隔 target 和 offset
        size_t sep_pos = variant_part.find('_');
        if (sep_pos != std::string::npos) {
            target_variant = variant_part.substr(0, sep_pos);
            offset_variant = variant_part.substr(sep_pos + 1);
        } else {
            // 只有一个 variant（如 place 可能只有一种）
            target_variant = variant_part;
            offset_variant = variant_part;
        }
    }
    
    RCLCPP_INFO(node_->get_logger(), "[linearPlanningOngoing] Parsed variants: target=%s, offset=%s",
               target_variant.c_str(), offset_variant.c_str());
    
    // Linear Planning: 分两段独立存储
    // SEG1: offset → target (接近目标)
    // SEG2: target → offset (离开目标)
    
    // === SEG1: offset → target ===
    RCLCPP_INFO(node_->get_logger(), "[linearPlanningOngoing] Planning SEG1: offset → target");
    auto result_seg1 = planner_->plan(
        PlannerType::LINEAR,
        PlannerAlgorithm::PILZ_LIN,
        arm,
        q_offset,
        q_target
    );
    
    if (!result_seg1.success) {
        result_pair.seg1_result = createPlanMsg(false, object_info, action_info,
            action_type + "_LINEAR_SEG1", stage, arm, result_seg1, 0);
        result_pair.seg2_result = createPlanMsg(false, object_info, action_info,
            action_type + "_LINEAR_SEG2", stage, arm, result_seg1, 0);
        return result_pair;
    }
    
    // === 强制修正 SEG1 终点 (PILZ LIN 可能有偏差) ===
    // 放宽阈值至 30°，因为 LIN 规划在高度约束姿态下可能产生较大偏差
    const double CORRECTION_THRESHOLD_RAD = 30.0 * M_PI / 180.0;  // 30° 阈值
    bool seg1_correction_valid = true;
    
    if (!result_seg1.trajectory.points.empty()) {
        auto& last_pt = result_seg1.trajectory.points.back();
        double max_correction = 0.0;
        int max_correction_idx = -1;
        
        for (size_t i = 0; i < q_target.size() && i < last_pt.positions.size(); ++i) {
            double correction = std::abs(q_target[i] - last_pt.positions[i]);
            if (correction > max_correction) {
                max_correction = correction;
                max_correction_idx = static_cast<int>(i);
            }
        }
        
        if (max_correction > CORRECTION_THRESHOLD_RAD) {
            seg1_correction_valid = false;
            RCLCPP_ERROR(node_->get_logger(), 
                "[linearPlanningOngoing] SEG1 correction exceeds 30° threshold! max=%.2f° at joint[%d]",
                max_correction * 180.0 / M_PI, max_correction_idx);
        } else if (max_correction > 0.001) {  // 只在有明显偏差时打印
            RCLCPP_WARN(node_->get_logger(), 
                "[linearPlanningOngoing] SEG1 endpoint correction: max=%.4f rad (%.2f°) at joint[%d]",
                max_correction, max_correction * 180.0 / M_PI, max_correction_idx);
            // 强制修正终点
            for (size_t i = 0; i < q_target.size() && i < last_pt.positions.size(); ++i) {
                last_pt.positions[i] = q_target[i];
            }
            RCLCPP_INFO(node_->get_logger(), "[linearPlanningOngoing] SEG1 endpoint corrected to q_target");
        }
    }
    
    if (!seg1_correction_valid) {
        PlanResult failed_result;
        failed_result.success = false;
        failed_result.error_msg = "SEG1 endpoint correction exceeded 30° threshold";
        result_pair.seg1_result = createPlanMsg(false, object_info, action_info,
            action_type + "_LINEAR_SEG1", stage, arm, failed_result, 0);
        result_pair.seg2_result = createPlanMsg(false, object_info, action_info,
            action_type + "_LINEAR_SEG2", stage, arm, failed_result, 0);
        return result_pair;
    }
    
    // 存储 SEG1 轨迹
    TrajHolderEntry entry_seg1;
    entry_seg1.info.object_info = object_info;
    entry_seg1.info.action_info = action_info;
    entry_seg1.info.action_comp.type = action_type;
    entry_seg1.info.action_comp.stage = stage;
    entry_seg1.info.action_comp.arm = arm;
    entry_seg1.comp.traj_planner = "LIN";
    entry_seg1.comp.plan_time = result_seg1.plan_time;
    entry_seg1.comp.traj_distance = result_seg1.traj_distance;
    entry_seg1.comp.traj_segment.segment_type = g1_interfaces::msg::TrajSegment::LINEAR_SEG1;
    entry_seg1.comp.traj_segment.boundary_index = -1;  // 独立轨迹，不需要边界索引
    entry_seg1.data = convertToTrajData(result_seg1.trajectory);
    
    // 填充 pose 扩展字段 (用于 variant 匹配检索)
    // SEG1: offset → target, pose_variant 存储组合标识 "target_offset"
    entry_seg1.pose_type = "target";
    entry_seg1.pose_variant = target_variant + "_" + offset_variant;
    
    int32_t traj_id_seg1 = holder_manager_.linearTrajHolder().addWithStats(
        entry_seg1, "init", segment_name + "_seg1", true);
    
    result_pair.seg1_result = createPlanMsg(
        true, object_info, action_info,
        action_type + "_LINEAR_SEG1", stage, arm, result_seg1, traj_id_seg1);
    
    // === SEG2: target → offset ===
    RCLCPP_INFO(node_->get_logger(), "[linearPlanningOngoing] Planning SEG2: target → offset");
    auto result_seg2 = planner_->plan(
        PlannerType::LINEAR,
        PlannerAlgorithm::PILZ_LIN,
        arm,
        q_target,
        q_offset
    );
    
    if (!result_seg2.success) {
        result_pair.seg2_result = createPlanMsg(false, object_info, action_info,
            action_type + "_LINEAR_SEG2", stage, arm, result_seg2, 0);
        return result_pair;
    }
    
    // === 强制修正 SEG2 起点和终点 (PILZ LIN 可能有偏差) ===
    // SEG2 起点应该 = q_target (与 SEG1 终点一致)
    // SEG2 终点应该 = q_offset
    bool seg2_correction_valid = true;
    
    if (!result_seg2.trajectory.points.empty()) {
        // 检查并修正起点 (应该 = q_target)
        auto& first_pt = result_seg2.trajectory.points.front();
        double max_start_correction = 0.0;
        int max_start_idx = -1;
        
        for (size_t i = 0; i < q_target.size() && i < first_pt.positions.size(); ++i) {
            double correction = std::abs(q_target[i] - first_pt.positions[i]);
            if (correction > max_start_correction) {
                max_start_correction = correction;
                max_start_idx = static_cast<int>(i);
            }
        }
        
        if (max_start_correction > CORRECTION_THRESHOLD_RAD) {
            seg2_correction_valid = false;
            RCLCPP_ERROR(node_->get_logger(), 
                "[linearPlanningOngoing] SEG2 start correction exceeds 30° threshold! max=%.2f° at joint[%d]",
                max_start_correction * 180.0 / M_PI, max_start_idx);
        } else if (max_start_correction > 0.001) {
            RCLCPP_WARN(node_->get_logger(), 
                "[linearPlanningOngoing] SEG2 start correction: max=%.4f rad (%.2f°) at joint[%d]",
                max_start_correction, max_start_correction * 180.0 / M_PI, max_start_idx);
            // 强制修正起点
            for (size_t i = 0; i < q_target.size() && i < first_pt.positions.size(); ++i) {
                first_pt.positions[i] = q_target[i];
            }
            RCLCPP_INFO(node_->get_logger(), "[linearPlanningOngoing] SEG2 start corrected to q_target");
        }
        
        // 检查并修正终点 (应该 = q_offset)
        auto& last_pt = result_seg2.trajectory.points.back();
        double max_end_correction = 0.0;
        int max_end_idx = -1;
        
        for (size_t i = 0; i < q_offset.size() && i < last_pt.positions.size(); ++i) {
            double correction = std::abs(q_offset[i] - last_pt.positions[i]);
            if (correction > max_end_correction) {
                max_end_correction = correction;
                max_end_idx = static_cast<int>(i);
            }
        }
        
        if (max_end_correction > CORRECTION_THRESHOLD_RAD) {
            seg2_correction_valid = false;
            RCLCPP_ERROR(node_->get_logger(), 
                "[linearPlanningOngoing] SEG2 end correction exceeds 30° threshold! max=%.2f° at joint[%d]",
                max_end_correction * 180.0 / M_PI, max_end_idx);
        } else if (max_end_correction > 0.001) {
            RCLCPP_WARN(node_->get_logger(), 
                "[linearPlanningOngoing] SEG2 end correction: max=%.4f rad (%.2f°) at joint[%d]",
                max_end_correction, max_end_correction * 180.0 / M_PI, max_end_idx);
            // 强制修正终点
            for (size_t i = 0; i < q_offset.size() && i < last_pt.positions.size(); ++i) {
                last_pt.positions[i] = q_offset[i];
            }
            RCLCPP_INFO(node_->get_logger(), "[linearPlanningOngoing] SEG2 end corrected to q_offset");
        }
    }
    
    if (!seg2_correction_valid) {
        PlanResult failed_result;
        failed_result.success = false;
        failed_result.error_msg = "SEG2 correction exceeded 30° threshold";
        result_pair.seg2_result = createPlanMsg(false, object_info, action_info,
            action_type + "_LINEAR_SEG2", stage, arm, failed_result, 0);
        return result_pair;
    }
    
    // 存储 SEG2 轨迹
    TrajHolderEntry entry_seg2;
    entry_seg2.info.object_info = object_info;
    entry_seg2.info.action_info = action_info;
    entry_seg2.info.action_comp.type = action_type;
    entry_seg2.info.action_comp.stage = stage;
    entry_seg2.info.action_comp.arm = arm;
    entry_seg2.comp.traj_planner = "LIN";
    entry_seg2.comp.plan_time = result_seg2.plan_time;
    entry_seg2.comp.traj_distance = result_seg2.traj_distance;
    entry_seg2.comp.traj_segment.segment_type = g1_interfaces::msg::TrajSegment::LINEAR_SEG2;
    entry_seg2.comp.traj_segment.boundary_index = -1;  // 独立轨迹，不需要边界索引
    entry_seg2.data = convertToTrajData(result_seg2.trajectory);
    
    // 填充 pose 扩展字段 (用于 variant 匹配检索)
    // SEG2: target → offset, pose_variant 存储组合标识 "target_offset"
    entry_seg2.pose_type = "offset";
    entry_seg2.pose_variant = target_variant + "_" + offset_variant;
    
    int32_t traj_id_seg2 = holder_manager_.linearTrajHolder().addWithStats(
        entry_seg2, "init", segment_name + "_seg2", true);
    
    result_pair.seg2_result = createPlanMsg(
        true, object_info, action_info,
        action_type + "_LINEAR_SEG2", stage, arm, result_seg2, traj_id_seg2);
    
    return result_pair;
}

g1_interfaces::msg::PlanMsg SemanticPathPlanning::stagePre(
    const std::string& action_type,
    const std::string& arm,
    const std::string& stage,
    const std::vector<double>& q_start,
    const std::vector<double>& q_offset,
    const g1_interfaces::msg::ObjectInfo& object_info,
    const g1_interfaces::msg::ActionInfo& action_info,
    const std::string& arm_num,
    PlannerAlgorithm algorithm
) {
    // Stage Pre: current -> offset (FREE_SPACE)
    // Evaluate 阶段用，根据 arm_num 存入不同 holder
    auto result = planner_->plan(
        PlannerType::FREE_SPACE,
        algorithm,
        arm,
        q_start,
        q_offset
    );
    
    int32_t traj_id = 0;
    if (result.success) {
        std::string action_upper = action_type;
        std::transform(action_upper.begin(), action_upper.end(), action_upper.begin(), ::toupper);
        std::string free_type = action_upper + "_FREE";

        TrajHolderEntry entry;
        entry.info.object_info = object_info;
        entry.info.action_info = action_info;
        entry.info.action_comp.type = free_type;
        entry.info.action_comp.stage = stage;
        entry.info.action_comp.arm = arm;
        entry.comp.traj_planner = result.planner_name;
        entry.comp.plan_time = result.plan_time;
        entry.comp.traj_distance = result.traj_distance;
        entry.comp.traj_segment.segment_type = g1_interfaces::msg::TrajSegment::FREE_SPACE;
        entry.comp.traj_segment.boundary_index = -1;
        
        // 填充 pose 扩展字段 (统一检索标准)
        entry.pose_type = "free";       // FREE_SPACE 轨迹
        entry.pose_variant = "";         // 无变体
        
        entry.data = convertToTrajData(result.trajectory);
        
        // 根据 arm_num 存入不同的 holder
        if (arm_num == "multi") {
            traj_id = holder_manager_.multiArmExecTrajHolder().addWithStats(
                entry, "evaluate", "pre", true);
        } else {
            traj_id = holder_manager_.oneArmExecTrajHolder().addWithStats(
                entry, "evaluate", "pre", true);
        }
    }
    
    return createPlanMsg(
        result.success,
        object_info,
        action_info,
        action_type + "_FREE",  // V2.9: 与存入 holder 的 type 保持一致 (GRASP_FREE / PLACE_FREE)
        stage,
        arm,
        result,
        traj_id
    );
}

std::vector<g1_interfaces::msg::PlanMsg> SemanticPathPlanning::planInit(
    const std::string& action_type,
    const std::string& arm,
    const std::string& stage,
    const std::vector<double>& q_start,
    const std::vector<double>& q_offset,
    const std::vector<double>& q_target,
    const g1_interfaces::msg::ObjectInfo& object_info,
    const g1_interfaces::msg::ActionInfo& action_info
) {
    std::vector<g1_interfaces::msg::PlanMsg> results;
    
    // ========================================================
    // Init 阶段新逻辑:
    // 1. Linear SEG1: offset → target (存入 linearTrajHolder)
    // 2. Linear SEG2: target → offset (存入 linearTrajHolder)
    // 3. Quick: current → offset (存入 initTempTrajHolder，验证用)
    // ========================================================
    
    // Step 1: Linear Planning (产生两段独立轨迹)
    std::string linear_segment = (action_type == "GRASP" || action_type == "grasp") 
                                 ? "grasp_ongoing" : "place_ongoing";
    auto linear_pair = linearPlanningOngoing(
        action_type, arm, stage, q_offset, q_target,
        object_info, action_info, linear_segment
    );
    
    // 将两段轨迹结果都加入返回列表
    results.push_back(linear_pair.seg1_result);  // SEG1: offset → target
    results.push_back(linear_pair.seg2_result);  // SEG2: target → offset
    
    if (!linear_pair.both_success()) {
        // Linear 规划失败，无需继续
        return results;
    }
    
    // Step 2: Quick Planning 验证 (current → offset)
    // 这是可行性验证，轨迹存入临时 Holder
    std::string quick_segment = (action_type == "GRASP" || action_type == "grasp")
                                ? "current_to_grasp_offset" : "grasp_to_place_offset";
    auto quick_result = quickPlanningValidate(
        action_type, arm, stage, q_start, q_offset,
        object_info, action_info, quick_segment,
        PlannerAlgorithm::RRT_CONNECT
    );
    results.push_back(quick_result);
    
    // Quick Planning 失败不阻止返回，但会记录在结果中
    // 上层可以根据 success 字段判断是否可行
    
    return results;
}

std::vector<g1_interfaces::msg::PlanMsg> SemanticPathPlanning::planEvaluate(
    const std::string& action_type,
    const std::string& arm,
    const std::string& stage,
    const std::vector<double>& q_start,
    const std::vector<double>& q_offset,
    [[maybe_unused]] const std::vector<double>& q_target,
    const g1_interfaces::msg::ObjectInfo& object_info,
    const g1_interfaces::msg::ActionInfo& action_info,
    const std::string& arm_num,
    const std::string& target_variant,
    const std::string& offset_variant
) {
    std::vector<g1_interfaces::msg::PlanMsg> results;
    
    // ========================================================
    // Evaluate 阶段 (V2.4 完整流程):
    // 1. RRT*: current → offset (FREE_SPACE)
    //    - arm_num="single": 存入 oneArmExecTrajHolder
    //    - arm_num="multi": 存入 multiArmExecTrajHolder
    // 2. 从 linearTrajHolder 复制 Linear 轨迹到执行 Holder
    //    - SEG1: offset → target
    //    - SEG2: target → offset
    // ========================================================
    
    RCLCPP_INFO(node_->get_logger(), 
        "[planEvaluate] %s arm=%s stage=%s arm_num=%s, object=%d",
        action_type.c_str(), arm.c_str(), stage.c_str(), arm_num.c_str(),
        object_info.object_id);
    
    // Step 1: Stage Pre: current -> offset (使用 RRT_STAR)
    auto pre_result = stagePre(
        action_type, arm, stage, q_start, q_offset,
        object_info, action_info,
        arm_num,
        PlannerAlgorithm::RRT_STAR
    );
    results.push_back(pre_result);
    
    // Step 2: 从 linearTrajHolder 检索并复制 Linear 轨迹到执行 Holder
    // 检索条件: stage_id + object_id + action_type + arm
    // 注意: Linear 轨迹在 INIT 阶段 (stage_id=1) 存储，EVALUATE 阶段需要用 stage_id=1 检索
    constexpr int32_t INIT_STAGE_ID = 1;  // INIT 阶段的 stage_id
    int32_t object_id = object_info.object_id;
    
    // 获取目标执行 Holder 的引用
    TrajHolder& exec_holder = (arm_num == "multi") 
        ? holder_manager_.multiArmExecTrajHolder()
        : holder_manager_.oneArmExecTrajHolder();
    
    // 从 linearTrajHolder 中查找所有匹配的 Linear 轨迹 (使用 INIT_STAGE_ID)
    auto all_linear = holder_manager_.linearTrajHolder().getByStage(INIT_STAGE_ID);
    int copied_count = 0;
    
    // V3.1 DEBUG: 输出所有 linear 轨迹信息
    RCLCPP_INFO(node_->get_logger(), 
        "[planEvaluate] linearTrajHolder has %zu entries for stage_id=%d, looking for obj=%d arm=%s action=%s",
        all_linear.size(), INIT_STAGE_ID, object_id, arm.c_str(), action_type.c_str());
    
    for (const auto& entry : all_linear) {
        RCLCPP_INFO(node_->get_logger(), 
            "[planEvaluate] Available: traj_id=%d, obj=%d, type=%s, arm=%s, seg_type=%d, pose_variant=%s",
            entry.info.traj_id, entry.getObjectId(), entry.getActionType().c_str(),
            entry.info.action_comp.arm.c_str(), entry.comp.traj_segment.segment_type,
            entry.pose_variant.c_str());
    }
    
    // V3.2: 使用 variant 字符串匹配 (而非 q_offset 值比较)
    // pose_variant 格式: "target_variant_offset_variant" (例如 "original_original")
    std::string expected_variant = target_variant + "_" + offset_variant;
    RCLCPP_INFO(node_->get_logger(), 
        "[planEvaluate] Looking for LINEAR trajectories with pose_variant='%s'",
        expected_variant.c_str());
    
    for (const auto& linear_entry : all_linear) {
        // 检查是否匹配当前物体和动作类型
        if (linear_entry.getObjectId() != object_id) continue;
        
        // 检查 action_type 匹配 (GRASP_LINEAR_SEG1/SEG2 或 PLACE_LINEAR_SEG1/SEG2)
        std::string entry_type = linear_entry.getActionType();
        std::string action_upper = action_type;
        std::transform(action_upper.begin(), action_upper.end(), action_upper.begin(), ::toupper);
        
        // action_type 在 linearPlanningOngoing 中存储为 "GRASP" 或 "PLACE"
        if (entry_type != action_upper && 
            entry_type != action_upper + "_LINEAR_SEG1" && 
            entry_type != action_upper + "_LINEAR_SEG2") {
            continue;
        }
        
        // 检查 arm 匹配
        std::string entry_arm = linear_entry.info.action_comp.arm;
        std::transform(entry_arm.begin(), entry_arm.end(), entry_arm.begin(), ::toupper);
        std::string arm_upper = arm;
        std::transform(arm_upper.begin(), arm_upper.end(), arm_upper.begin(), ::toupper);
        if (entry_arm != arm_upper) continue;
        
        // V3.2: 使用 pose_variant 字符串匹配 (而非 q_offset 值比较)
        // pose_variant 在 linearPlanningOngoing 中存储为 "target_variant_offset_variant"
        bool matches_variant = (linear_entry.pose_variant == expected_variant);
        
        if (!matches_variant) {
            RCLCPP_DEBUG(node_->get_logger(), 
                "[planEvaluate] Skipping linear traj (variant mismatch): obj=%d, type=%s, seg=%d, entry_variant='%s' vs expected='%s'",
                object_id, entry_type.c_str(), linear_entry.comp.traj_segment.segment_type,
                linear_entry.pose_variant.c_str(), expected_variant.c_str());
            continue;
        }
        
        RCLCPP_INFO(node_->get_logger(), 
            "[planEvaluate] Matched LINEAR trajectory: obj=%d, type=%s, seg=%d, variant='%s'",
            object_id, entry_type.c_str(), linear_entry.comp.traj_segment.segment_type,
            linear_entry.pose_variant.c_str());
        
        // 复制到执行 Holder
        TrajHolderEntry exec_entry = linear_entry;
        // 保持 INIT 阶段的 stage_id/op_id 以便执行端按 INIT 查找 Linear
        exec_entry.info.action_info.stage_id = INIT_STAGE_ID;
        exec_entry.info.action_comp.stage = "evaluate";  // 更新 stage 表示来自 evaluate 复制
        exec_entry.info.action_comp.type = action_upper + "_LINEAR";  // 匹配执行检索
        
        int32_t new_traj_id = exec_holder.addWithStats(
            exec_entry, "evaluate", 
            action_type + "_linear_" + std::to_string(linear_entry.comp.traj_segment.segment_type),
            true);
        
        RCLCPP_INFO(node_->get_logger(), 
            "[planEvaluate] Copied linear traj: orig_type=%s, stored_type=%s, seg_type=%d, new_traj_id=%d",
            entry_type.c_str(), exec_entry.info.action_comp.type.c_str(),
            linear_entry.comp.traj_segment.segment_type, new_traj_id);
        
        // 创建 PlanMsg 记录复制的轨迹
        g1_interfaces::msg::PlanMsg linear_msg;
        linear_msg.success = true;
        linear_msg.object_info = object_info;
        linear_msg.action_info = action_info;
        linear_msg.action_comp.type = exec_entry.info.action_comp.type;
        linear_msg.action_comp.stage = "evaluate";
        linear_msg.action_comp.arm = arm;
        linear_msg.traj_id = new_traj_id;
        linear_msg.traj_comp = linear_entry.comp;
        results.push_back(linear_msg);
        
        copied_count++;
    }
    
    RCLCPP_INFO(node_->get_logger(), 
        "[planEvaluate] Copied %d linear trajectories from linearTrajHolder to %s",
        copied_count, arm_num == "multi" ? "multiArmExecTrajHolder" : "oneArmExecTrajHolder");
    
    return results;
}

std::vector<g1_interfaces::msg::PlanMsg> SemanticPathPlanning::planEvaluateDualArm(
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
) {
    std::vector<g1_interfaces::msg::PlanMsg> results;
    
    // ========================================================
    // Evaluate 阶段 双臂 14DOF 规划 (V2.4 arm_num="multi"):
    // 1. RRT*: current → offset (FREE_SPACE) - 14DOF 融合规划
    //    - 输入: q_start = [q_start_left, q_start_right] (14DOF)
    //    - 输入: q_offset = [q_offset_left, q_offset_right] (14DOF)
    //    - 输出: 14DOF 轨迹，存入 multiArmExecTrajHolder
    // 2. 从 linearTrajHolder 复制两个物体的 Linear 轨迹
    //    - 需要融合为 14DOF 格式存入 multiArmExecTrajHolder
    // ========================================================
    
    RCLCPP_INFO(node_->get_logger(), 
        "[planEvaluateDualArm] %s stage=%s, left_object=%d, right_object=%d",
        action_type.c_str(), stage.c_str(),
        object_info_left.object_id, object_info_right.object_id);
    
    // 检查输入维度
    if (q_start_left.size() != 7 || q_offset_left.size() != 7 || q_target_left.size() != 7 ||
        q_start_right.size() != 7 || q_offset_right.size() != 7 || q_target_right.size() != 7) {
        RCLCPP_ERROR(node_->get_logger(),
            "[planEvaluateDualArm] Invalid joint dimensions: left_start=%zu, left_offset=%zu, left_target=%zu, "
            "right_start=%zu, right_offset=%zu, right_target=%zu",
            q_start_left.size(), q_offset_left.size(), q_target_left.size(),
            q_start_right.size(), q_offset_right.size(), q_target_right.size());
        
        // 返回失败的 PlanMsg
        g1_interfaces::msg::PlanMsg fail_msg;
        fail_msg.success = false;
        fail_msg.error_msg = "DIMENSION_ERROR";
        fail_msg.object_info = object_info_left;
        fail_msg.action_info = action_info;
        results.push_back(fail_msg);
        return results;
    }
    
    // Step 1: 构造 14DOF 起点和终点 (左臂 joints 在前，右臂 joints 在后)
    std::vector<double> q_start_14dof, q_offset_14dof;
    q_start_14dof.reserve(14);
    q_offset_14dof.reserve(14);
    
    // 左臂 (joints 0-6)
    for (size_t i = 0; i < 7; ++i) {
        q_start_14dof.push_back(q_start_left[i]);
        q_offset_14dof.push_back(q_offset_left[i]);
    }
    // 右臂 (joints 7-13)
    for (size_t i = 0; i < 7; ++i) {
        q_start_14dof.push_back(q_start_right[i]);
        q_offset_14dof.push_back(q_offset_right[i]);
    }
    
    // Step 2: 使用 dual_arm 组进行 14DOF FREE_SPACE 规划
    RCLCPP_INFO(node_->get_logger(),
        "[planEvaluateDualArm] Planning 14DOF FREE_SPACE: q_start->q_offset");
    
    std::vector<double> empty_start_state;
    std::vector<double> empty_goal_state;
    auto plan_result = planner_->planDualArm(
        PlannerType::FREE_SPACE,
        PlannerAlgorithm::RRT_STAR,
        q_start_14dof, q_offset_14dof,
        empty_start_state, empty_goal_state);
    
    g1_interfaces::msg::PlanMsg pre_msg;
    pre_msg.action_info = action_info;
    pre_msg.action_comp.type = action_type + "_FREE_SPACE";
    pre_msg.action_comp.stage = stage;
    pre_msg.action_comp.arm = "BOTH";  // 双臂标识
    
    // 使用左侧物体作为主物体 (type_a 对应的物体)
    // 右侧物体信息可通过 action_info.target_b_id 追溯
    pre_msg.object_info = object_info_left;
    
    if (plan_result.success) {
        // 存入 multiArmExecTrajHolder
        TrajHolderEntry entry;
        
        // Convert JointTrajectory to TrajData
        entry.data.joint_names = plan_result.trajectory.joint_names;
        if (!plan_result.trajectory.points.empty()) {
            entry.data.q_traj_start = plan_result.trajectory.points.front().positions;
            entry.data.q_traj_end = plan_result.trajectory.points.back().positions;
        }
        for (const auto& jt_pt : plan_result.trajectory.points) {
            g1_interfaces::msg::TrajPoint pt;
            pt.positions = jt_pt.positions;
            pt.velocities = jt_pt.velocities;
            pt.accelerations = jt_pt.accelerations;
            pt.time_from_start = jt_pt.time_from_start;
            entry.data.points.push_back(pt);
        }
        
        entry.info.object_info = object_info_left;
        entry.info.action_info = action_info;
        // V2.4: action_comp.type 包含 _14DOF 后缀，用于检索匹配
        entry.info.action_comp.type = action_type + "_FREE_SPACE_14DOF";
        entry.info.action_comp.stage = stage;
        entry.info.action_comp.arm = "BOTH";
        entry.comp.traj_segment.segment_type = g1_interfaces::msg::TrajSegment::FREE_SPACE;
        entry.comp.traj_segment.boundary_index = -1;
        
        int32_t traj_id = holder_manager_.multiArmExecTrajHolder().addWithStats(
            entry, stage, action_type + "_FREE_SPACE_14DOF", true);
        
        pre_msg.success = true;
        pre_msg.traj_id = traj_id;
        pre_msg.traj_comp = entry.comp;
        
        RCLCPP_INFO(node_->get_logger(),
            "[planEvaluateDualArm] FREE_SPACE 14DOF planning succeeded: traj_id=%d, points=%zu",
            traj_id, plan_result.trajectory.points.size());
    } else {
        pre_msg.success = false;
        pre_msg.error_msg = plan_result.error_msg;
        RCLCPP_ERROR(node_->get_logger(),
            "[planEvaluateDualArm] FREE_SPACE 14DOF planning failed: %s",
            plan_result.error_msg.c_str());
    }
    results.push_back(pre_msg);
    
    // Step 3: 从 linearTrajHolder 检索并融合 Linear 轨迹
    // 需要将两个物体的 7DOF Linear 轨迹融合为 14DOF
    // 注意: Linear 轨迹在 INIT 阶段 (stage_id=1) 存储，EVALUATE 阶段需要用 stage_id=1 检索
    constexpr int32_t INIT_STAGE_ID = 1;  // INIT 阶段的 stage_id
    TrajHolder& exec_holder = holder_manager_.multiArmExecTrajHolder();
    
    // 获取左臂和右臂的 Linear 轨迹 (使用 INIT_STAGE_ID)
    auto all_linear = holder_manager_.linearTrajHolder().getByStage(INIT_STAGE_ID);
    
    // 按 segment_type 分组: SEG1 和 SEG2
    std::map<int32_t, TrajHolderEntry> left_linear_by_seg;   // segment_type -> entry
    std::map<int32_t, TrajHolderEntry> right_linear_by_seg;  // segment_type -> entry
    
    std::string action_upper = action_type;
    std::transform(action_upper.begin(), action_upper.end(), action_upper.begin(), ::toupper);
    
    for (const auto& linear_entry : all_linear) {
        std::string entry_type = linear_entry.getActionType();
        
        // 检查是否是当前动作类型的 Linear 轨迹
        if (entry_type != action_upper &&
            entry_type != action_upper + "_LINEAR_SEG1" &&
            entry_type != action_upper + "_LINEAR_SEG2") {
            continue;
        }
        
        std::string entry_arm = linear_entry.info.action_comp.arm;
        std::transform(entry_arm.begin(), entry_arm.end(), entry_arm.begin(), ::toupper);
        
        int32_t seg_type = linear_entry.comp.traj_segment.segment_type;
        
        if (linear_entry.getObjectId() == object_info_left.object_id && entry_arm == "LEFT") {
            left_linear_by_seg[seg_type] = linear_entry;
        } else if (linear_entry.getObjectId() == object_info_right.object_id && entry_arm == "RIGHT") {
            right_linear_by_seg[seg_type] = linear_entry;
        }
    }
    
    // 融合 Linear 轨迹 (对每个 segment_type)
    for (const auto& [seg_type, left_entry] : left_linear_by_seg) {
        auto it = right_linear_by_seg.find(seg_type);
        if (it == right_linear_by_seg.end()) {
            RCLCPP_WARN(node_->get_logger(),
                "[planEvaluateDualArm] Missing right arm linear for seg_type=%d", seg_type);
            continue;
        }
        
        const TrajHolderEntry& right_entry = it->second;
        
        // 融合两个 7DOF 轨迹为 14DOF
        trajectory_msgs::msg::JointTrajectory fused_traj;
        
        // 设置 14DOF 关节名称 (left 7 + right 7)
        for (const auto& name : left_entry.data.joint_names) {
            fused_traj.joint_names.push_back(name);
        }
        for (const auto& name : right_entry.data.joint_names) {
            fused_traj.joint_names.push_back(name);
        }
        
        // 融合轨迹点
        // 假设两条轨迹的点数相同（Linear 轨迹应该是同步的）
        size_t left_points = left_entry.data.points.size();
        size_t right_points = right_entry.data.points.size();
        size_t num_points = std::min(left_points, right_points);
        
        if (left_points != right_points) {
            RCLCPP_WARN(node_->get_logger(),
                "[planEvaluateDualArm] Linear traj points mismatch: left=%zu, right=%zu, using min=%zu",
                left_points, right_points, num_points);
        }
        
        for (size_t i = 0; i < num_points; ++i) {
            trajectory_msgs::msg::JointTrajectoryPoint fused_point;
            const auto& lp = left_entry.data.points[i];
            const auto& rp = right_entry.data.points[i];
            
            // 融合 positions
            for (const auto& pos : lp.positions) {
                fused_point.positions.push_back(pos);
            }
            for (const auto& pos : rp.positions) {
                fused_point.positions.push_back(pos);
            }
            
            // 融合 velocities
            if (!lp.velocities.empty() && !rp.velocities.empty()) {
                for (const auto& vel : lp.velocities) {
                    fused_point.velocities.push_back(vel);
                }
                for (const auto& vel : rp.velocities) {
                    fused_point.velocities.push_back(vel);
                }
            }
            
            // 融合 accelerations
            if (!lp.accelerations.empty() && !rp.accelerations.empty()) {
                for (const auto& acc : lp.accelerations) {
                    fused_point.accelerations.push_back(acc);
                }
                for (const auto& acc : rp.accelerations) {
                    fused_point.accelerations.push_back(acc);
                }
            }
            
            // 使用较大的时间戳 (manual Duration comparison)
            auto cmp_time = [](const builtin_interfaces::msg::Duration& a, const builtin_interfaces::msg::Duration& b) {
                return (a.sec > b.sec) || (a.sec == b.sec && a.nanosec > b.nanosec);
            };
            fused_point.time_from_start = cmp_time(lp.time_from_start, rp.time_from_start)
                ? lp.time_from_start : rp.time_from_start;
            
            fused_traj.points.push_back(fused_point);
        }
        
        // 创建融合后的 entry 并存入 multiArmExecTrajHolder
        TrajHolderEntry fused_entry;
        
        // Convert JointTrajectory to TrajData
        fused_entry.data.joint_names = fused_traj.joint_names;
        if (!fused_traj.points.empty()) {
            fused_entry.data.q_traj_start = fused_traj.points.front().positions;
            fused_entry.data.q_traj_end = fused_traj.points.back().positions;
        }
        for (const auto& jt_pt : fused_traj.points) {
            g1_interfaces::msg::TrajPoint pt;
            pt.positions = jt_pt.positions;
            pt.velocities = jt_pt.velocities;
            pt.accelerations = jt_pt.accelerations;
            pt.time_from_start = jt_pt.time_from_start;
            fused_entry.data.points.push_back(pt);
        }
        
        fused_entry.info.object_info = object_info_left;
        fused_entry.info.action_info = action_info;
        // V2.4: action_comp.type 包含完整后缀，用于检索匹配
        // seg_type: 1=LINEAR_SEG1, 2=LINEAR_SEG2
        fused_entry.info.action_comp.type = action_type + "_LINEAR_14DOF_seg" + std::to_string(seg_type);
        fused_entry.info.action_comp.stage = stage;
        fused_entry.info.action_comp.arm = "BOTH";
        fused_entry.comp.traj_segment.segment_type = seg_type;
        fused_entry.comp.traj_segment.boundary_index = -1;
        
        int32_t new_traj_id = exec_holder.addWithStats(
            fused_entry, stage, 
            action_type + "_LINEAR_14DOF_seg" + std::to_string(seg_type),
            true);
        
        RCLCPP_INFO(node_->get_logger(),
            "[planEvaluateDualArm] Fused 14DOF linear traj: seg_type=%d, traj_id=%d, points=%zu",
            seg_type, new_traj_id, fused_traj.points.size());
        
        // 创建 PlanMsg 记录
        // 使用左侧物体作为主物体 (type_a 对应)
        // 右侧物体信息可通过 right object_id 追溯
        g1_interfaces::msg::PlanMsg linear_msg;
        linear_msg.success = true;
        linear_msg.object_info = object_info_left;
        linear_msg.action_info = action_info;
        linear_msg.action_comp.type = left_entry.info.action_comp.type + "_14DOF";
        linear_msg.action_comp.stage = stage;
        linear_msg.action_comp.arm = "BOTH";
        linear_msg.traj_id = new_traj_id;
        linear_msg.traj_comp = fused_entry.comp;
        results.push_back(linear_msg);
    }
    
    return results;
}

}  // namespace executor
}  // namespace g1_motion

