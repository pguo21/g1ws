/**
 * @file ik_kinematic_functions.cpp
 * @brief IK 运动学函数实现
 * 
 * 对应文档 B.4/B.5 IK 求解与代价函数
 * 
 * @version 1.0
 * @date 2026-01-31
 */

#include "g1_motion/executor/ik_kinematic_functions.hpp"
#include <cmath>
#include <algorithm>
#include <tf2_eigen/tf2_eigen.hpp>

namespace g1_motion {
namespace executor {

// ============================================================
// IKKinematicFunctions 实现
// ============================================================

IKKinematicFunctions::IKKinematicFunctions(
    const std::string& arm_side, 
    moveit::core::RobotModelConstPtr robot_model,
    rclcpp::Node::SharedPtr node
)
    : arm_side_(arm_side), robot_model_(robot_model)
{
    // Robust arm selection (case-insensitive)
    std::string arm_lower = arm_side;
    std::transform(arm_lower.begin(), arm_lower.end(), arm_lower.begin(), ::tolower);
    planning_group_ = (arm_lower == "left") ? "left_arm" : "right_arm";
    
    // 初始化 RobotState
    if (robot_model_) {
        robot_state_ = std::make_shared<moveit::core::RobotState>(robot_model_);
        joint_model_group_ = robot_model_->getJointModelGroup(planning_group_);
        if (!joint_model_group_) {
            // throw or log error
        }
    }
    
    // V3.2: 从 ROS2 参数动态读取 joint_limits.yaml
    bool limits_loaded = false;
    if (node) {
        limits_loaded = loadJointLimitsFromParams(node, arm_lower);
    }
    
    // 如果参数读取失败，使用硬编码默认值
    if (!limits_loaded) {
        RCLCPP_WARN(rclcpp::get_logger("IKKinematicFunctions"),
            "[IK] Failed to load joint_limits from params, using hardcoded defaults");
        // 收紧的默认限位（与 joint_limits.yaml 一致）
        if (arm_lower == "left") {
            joint_lower_limits_ = {-3.0892, -0.3,  -1.4,    -1.0472, -1.97222, -1.61443, -1.61443};
            joint_upper_limits_ = { 2.6704,  1.8,   1.4,     1.5708,  1.97222,  1.61443,  1.61443};
        } else {
            joint_lower_limits_ = {-3.0892, -1.8,  -1.4,    -1.0472, -1.97222, -1.61443, -1.61443};
            joint_upper_limits_ = { 2.6704,  0.3,   1.4,     1.5708,  1.97222,  1.61443,  1.61443};
        }
    }
    
    RCLCPP_INFO(rclcpp::get_logger("IKKinematicFunctions"),
        "[IK] %s arm limits: shoulder_roll=[%.4f, %.4f], shoulder_yaw=[%.4f, %.4f]",
        arm_lower.c_str(), 
        joint_lower_limits_[1], joint_upper_limits_[1],
        joint_lower_limits_[2], joint_upper_limits_[2]);
}

// =============================================================================
// V3.2: 从 ROS2 参数读取 joint_limits.yaml
// =============================================================================
bool IKKinematicFunctions::loadJointLimitsFromParams(
    rclcpp::Node::SharedPtr node, 
    const std::string& arm_lower
) {
    // 关节名称列表
    std::vector<std::string> joint_names;
    if (arm_lower == "left") {
        joint_names = {
            "left_shoulder_pitch_joint",
            "left_shoulder_roll_joint",
            "left_shoulder_yaw_joint",
            "left_elbow_joint",
            "left_wrist_roll_joint",
            "left_wrist_pitch_joint",
            "left_wrist_yaw_joint"
        };
    } else {
        joint_names = {
            "right_shoulder_pitch_joint",
            "right_shoulder_roll_joint",
            "right_shoulder_yaw_joint",
            "right_elbow_joint",
            "right_wrist_roll_joint",
            "right_wrist_pitch_joint",
            "right_wrist_yaw_joint"
        };
    }
    
    joint_lower_limits_.clear();
    joint_upper_limits_.clear();
    
    for (const auto& joint_name : joint_names) {
        std::string min_param = "robot_description_planning.joint_limits." + joint_name + ".min_position";
        std::string max_param = "robot_description_planning.joint_limits." + joint_name + ".max_position";
        
        double min_pos, max_pos;
        
        // 尝试从参数读取
        if (!node->has_parameter(min_param)) {
            node->declare_parameter(min_param, rclcpp::PARAMETER_DOUBLE);
        }
        if (!node->has_parameter(max_param)) {
            node->declare_parameter(max_param, rclcpp::PARAMETER_DOUBLE);
        }
        
        try {
            min_pos = node->get_parameter(min_param).as_double();
            max_pos = node->get_parameter(max_param).as_double();
        } catch (const rclcpp::exceptions::ParameterUninitializedException& e) {
            RCLCPP_WARN(rclcpp::get_logger("IKKinematicFunctions"),
                "[IK] Parameter not found: %s or %s", min_param.c_str(), max_param.c_str());
            return false;
        } catch (const std::exception& e) {
            RCLCPP_WARN(rclcpp::get_logger("IKKinematicFunctions"),
                "[IK] Error reading parameter: %s", e.what());
            return false;
        }
        
        joint_lower_limits_.push_back(min_pos);
        joint_upper_limits_.push_back(max_pos);
        
        RCLCPP_DEBUG(rclcpp::get_logger("IKKinematicFunctions"),
            "[IK] Loaded %s: [%.4f, %.4f]", joint_name.c_str(), min_pos, max_pos);
    }
    
    RCLCPP_INFO(rclcpp::get_logger("IKKinematicFunctions"),
        "[IK] Successfully loaded joint limits from params for %s arm", arm_lower.c_str());
    return true;
}

// =============================================================================
// V2.1: 获取关节角度中值 (用于 seed 参考)
// =============================================================================
std::vector<double> IKKinematicFunctions::getJointMidpoints() const {
    std::vector<double> midpoints;
    if (joint_lower_limits_.size() != joint_upper_limits_.size()) {
        RCLCPP_WARN(rclcpp::get_logger("IK_Seeding"), 
            "Joint limits size mismatch, returning empty midpoints");
        return midpoints;
    }
    
    midpoints.reserve(joint_lower_limits_.size());
    for (size_t i = 0; i < joint_lower_limits_.size(); ++i) {
        double mid = (joint_lower_limits_[i] + joint_upper_limits_[i]) / 2.0;
        midpoints.push_back(mid);
    }
    
    RCLCPP_DEBUG(rclcpp::get_logger("IK_Seeding"), 
        "Joint midpoints: [%.3f, %.3f, %.3f, %.3f, %.3f, %.3f, %.3f]",
        midpoints[0], midpoints[1], midpoints[2], midpoints[3],
        midpoints[4], midpoints[5], midpoints[6]);
    
    return midpoints;
}

std::vector<std::vector<double>> IKKinematicFunctions::ik_nullSpaceSeeding(
    const std::vector<double>& q_current,
    const geometry_msgs::msg::PoseStamped& target_pose,
    const IKSeedConfig& config
) {
    std::vector<std::vector<double>> seeds;
    
    // ========================================================
    // V2.1 更新: 支持使用关节中值作为 seed 参考
    // 按照文档 A.1.1 ik_nullSpaceSeeding() 实现:
    // 1. 根据 target_pose 解析目标腕部位置 p_wrist
    // 2. 计算肩部到腕部的向量，确定臂平面
    // 3. 在臂角 ψ ∈ [-π, π] 范围内均匀采样 N 个值
    // 4. 对每个 ψ，利用几何关系计算肘部位置 p_elbow
    // 5. 通过逆几何/解析公式，生成对应的种子关节角
    // ========================================================
    
    // V2.1: 选择 seed 参考点 (关节中值或当前值)
    std::vector<double> q_reference = q_current;
    if (config.use_joint_midpoint) {
        q_reference = getJointMidpoints();
        RCLCPP_DEBUG(rclcpp::get_logger("IK_Seeding"), 
            "Using joint midpoints as seed reference (num_seeds=%d)", config.num_seeds);
    }
    
    // 1. 提取目标腕部位置 (从 target_pose)
    Eigen::Vector3d p_wrist(
        target_pose.pose.position.x,
        target_pose.pose.position.y,
        target_pose.pose.position.z
    );
    
    // 2. 获取肩部位置 (相对于 torso_link 坐标系)
    Eigen::Vector3d p_shoulder(0.0, 0.0, 0.0);
    if (robot_state_ && joint_model_group_) {
        robot_state_->setJointGroupPositions(joint_model_group_, q_reference);
        robot_state_->update();
        
        // G1 机器人肩部 Link 名称
        std::string shoulder_link = (arm_side_ == "left") ? "left_shoulder_roll_link" : "right_shoulder_roll_link";
        const Eigen::Isometry3d& shoulder_tf_global = robot_state_->getGlobalLinkTransform(shoulder_link);
        
        // 获取 torso_link 的全局变换
        const Eigen::Isometry3d& torso_tf_global = robot_state_->getGlobalLinkTransform("torso_link");
        
        // 将肩部位置转换到 torso_link 坐标系下 (与 target_pose 保持一致)
        Eigen::Isometry3d shoulder_in_torso = torso_tf_global.inverse() * shoulder_tf_global;
        p_shoulder = shoulder_in_torso.translation();
    }
    
    // 3. 计算肩-腕距离，检查可达性
    Eigen::Vector3d sw = p_wrist - p_shoulder;
    double d = sw.norm();
    
    // 如果目标不可达，退回简单扰动方法
    if (d > l_upper_ + l_fore_ - 0.01 || d < std::abs(l_upper_ - l_fore_) + 0.01) {
        // 目标可能不可达，使用简单扰动作为 fallback
        for (int i = 0; i < config.num_seeds; ++i) {
            double psi = -config.psi_range + 
                (2.0 * config.psi_range * i) / (config.num_seeds - 1);
            
            std::vector<double> seed = q_current;
            if (seed.size() >= 7) {
                seed[0] += 0.1 * std::cos(psi);
                seed[1] += 0.1 * std::sin(psi);
                seed[2] += 0.05 * psi;
            }
            seeds.push_back(seed);
        }
        return seeds;
    }
    
    // 4. 在臂角范围内均匀采样
    for (int i = 0; i < config.num_seeds; ++i) {
        double psi = -config.psi_range + 
            (2.0 * config.psi_range * i) / (config.num_seeds - 1);
        
        // 5. 计算该臂角对应的肘部位置
        Eigen::Vector3d p_elbow = computeElbowPosition(p_shoulder, p_wrist, psi);
        
        // 6. 基于肘部位置生成种子关节角
        // 使用几何关系：
        //   - 前3个关节 (shoulder) 由肩-肘向量确定
        //   - 第4个关节 (elbow) 由肘角确定
        //   - 后3个关节 (wrist) 沿用当前值 + 小扰动
        
        std::vector<double> seed = q_current;
        
        if (seed.size() >= 7) {
            // 计算肩-肘向量
            Eigen::Vector3d se = p_elbow - p_shoulder;
            se.normalize();
            
            // 肩部关节: 基于肩-肘方向的粗略估计
            // Joint 0 (shoulder_pitch): 俯仰角
            seed[0] = std::atan2(-se.z(), std::sqrt(se.x()*se.x() + se.y()*se.y()));
            
            // Joint 1 (shoulder_roll): 侧向角
            double sign = (arm_side_ == "left") ? 1.0 : -1.0;
            seed[1] = sign * std::atan2(se.y(), se.x());
            
            // Joint 2 (shoulder_yaw): 旋转，基于臂角
            seed[2] = psi * 0.5;  // 臂角的一部分映射到肩部旋转
            
            // Joint 3 (elbow): 肘角
            // 使用余弦定理计算肘角
            double cos_elbow = (l_upper_*l_upper_ + l_fore_*l_fore_ - d*d) / (2 * l_upper_ * l_fore_);
            cos_elbow = std::clamp(cos_elbow, -1.0, 1.0);
            seed[3] = -(M_PI - std::acos(cos_elbow));  // G1 肘关节通常为负值
            
            // Joints 4-6 (wrist): 保持当前值 + 小扰动
            seed[4] = q_current[4] + 0.05 * std::sin(psi);
            seed[5] = q_current[5] + 0.05 * std::cos(psi);
            seed[6] = q_current[6] + 0.02 * psi;
            
            // 限制在关节限位内
            for (size_t j = 0; j < seed.size() && j < joint_lower_limits_.size(); ++j) {
                seed[j] = std::clamp(seed[j], joint_lower_limits_[j], joint_upper_limits_[j]);
            }
        }
        
        seeds.push_back(seed);
    }
    
    return seeds;
}

std::vector<IKSolution> IKKinematicFunctions::ik_solveJoints(
    const std::vector<std::vector<double>>& seed_joints,
    const geometry_msgs::msg::PoseStamped& target_pose
) {
    std::vector<IKSolution> solutions;
    
    if (!robot_state_ || !joint_model_group_) {
        // Fallback or early return logic
        for (size_t i = 0; i < seed_joints.size(); ++i) {
             IKSolution sol; sol.success = false; solutions.push_back(sol);
        }
        return solutions;
    }

    // Convert target pose to Eigen
    Eigen::Isometry3d target_eigen;
    tf2::fromMsg(target_pose.pose, target_eigen);
    
    // 获取目标坐标系（如 torso_link）
    // 如果 frame_id 为空，默认使用 torso_link
    std::string frame_id = target_pose.header.frame_id;
    if (frame_id.empty()) {
        frame_id = "torso_link";
    }
    
    // 获取 tip link
    std::string tip_link = joint_model_group_->getLinkModelNames().back();
    
    // 将目标位姿从 frame_id 坐标系转换到全局坐标系
    // 注意：这里使用第一个 seed 的状态来获取 frame_id 的变换
    Eigen::Isometry3d target_global = target_eigen;
    if (robot_model_->hasLinkModel(frame_id) && !seed_joints.empty()) {
        robot_state_->setJointGroupPositions(joint_model_group_, seed_joints[0]);
        robot_state_->update();
        const Eigen::Isometry3d& frame_tf = robot_state_->getGlobalLinkTransform(frame_id);
        target_global = frame_tf * target_eigen;
    }
    
    // V3.2: 创建自定义限位检查回调
    // 这样 MoveIt IK 会自动拒绝超出 yaml 限位的解
    auto limit_callback = [this](moveit::core::RobotState* /*state*/, 
                                  const moveit::core::JointModelGroup* group,
                                  const double* joint_values) -> bool {
        // 检查每个关节是否在 yaml 定义的限位内
        const auto& joint_names = group->getActiveJointModelNames();
        for (size_t i = 0; i < joint_names.size() && i < joint_lower_limits_.size(); ++i) {
            if (joint_values[i] < joint_lower_limits_[i] || 
                joint_values[i] > joint_upper_limits_[i]) {
                // 超出限位，拒绝这个解
                return false;
            }
        }
        return true;  // 在限位内，接受
    };

    for (const auto& seed : seed_joints) {
        IKSolution sol;
        
        // 1. 设置种子状态
        robot_state_->setJointGroupPositions(joint_model_group_, seed);
        robot_state_->update();
        
        // 2. 调用 MoveIt IK (带自定义限位回调)
        // setFromIK(group, pose, tip_link, timeout, callback)
        bool found_ik = robot_state_->setFromIK(
            joint_model_group_, 
            target_global, 
            tip_link, 
            0.1,            // timeout (增加到100ms，给TRAC-IK更多迭代时间)
            limit_callback  // 自定义限位检查回调
        );
        
        if (found_ik) {
            sol.success = true;
            robot_state_->copyJointGroupPositions(joint_model_group_, sol.positions);
        } else {
            sol.success = false;
        }
        
        solutions.push_back(sol);
    }
    
    return solutions;
}

std::vector<IKCostResult> IKKinematicFunctions::ik_jointCostFunction(
    const std::vector<std::vector<double>>& seed_joints,
    const std::vector<IKSolution>& solutions,
    const std::vector<double>& q_current,
    const IKCostWeights& weights
) {
    std::vector<IKCostResult> results;
    
    for (size_t i = 0; i < solutions.size(); ++i) {
        if (!solutions[i].success) {
            IKCostResult r;
            r.is_valid = false;
            results.push_back(r);
            continue;
        }
        
        const auto& sol = solutions[i].positions;
        const auto& seed = (i < seed_joints.size()) ? seed_joints[i] : q_current;
        
        IKCostResult r;
        
        // C1: 加权关节位移成本
        r.cost_displ = 0.0;
        for (size_t j = 0; j < sol.size() && j < q_current.size(); ++j) {
            double w = (j < weights.joint_weights.size()) ? weights.joint_weights[j] : 1.0;
            double diff = sol[j] - q_current[j];
            r.cost_displ += w * diff * diff;
        }
        r.cost_displ = std::sqrt(r.cost_displ);
        
        // C2: 关节限位成本 (U型函数，接近限位时趋向无穷大)
        // C_limit = Σ [1/(q_max - q_sol)² + 1/(q_sol - q_min)²]
        r.cost_limit = 0.0;
        constexpr double epsilon_limit = 0.01;  // 防止除零，约0.57度
        constexpr double HARD_LIMIT_MARGIN = 0.02;  // 硬边界余量，约1.15度
        bool joint_limit_violated = false;
        for (size_t j = 0; j < sol.size(); ++j) {
            if (j < joint_lower_limits_.size() && j < joint_upper_limits_.size()) {
                double dist_to_upper = joint_upper_limits_[j] - sol[j];
                double dist_to_lower = sol[j] - joint_lower_limits_[j];
                
                // 硬边界检查：如果太接近边界，直接标记为无效
                if (dist_to_upper < HARD_LIMIT_MARGIN || dist_to_lower < HARD_LIMIT_MARGIN) {
                    joint_limit_violated = true;
                }
                
                // 防止除零，限制最小距离
                dist_to_upper = std::max(dist_to_upper, epsilon_limit);
                dist_to_lower = std::max(dist_to_lower, epsilon_limit);
                
                r.cost_limit += 1.0 / (dist_to_upper * dist_to_upper) 
                              + 1.0 / (dist_to_lower * dist_to_lower);
            }
        }
        
        // 如果关节限位违规，标记为无效
        if (joint_limit_violated) {
            r.is_valid = false;
        }
        
        // C3: 可操作度成本
        r.cost_manip = computeManipulability(sol);
        
        // C4: Flip 检测
        // NOTE: Flip 检测比较的是 seed 和 solution，而不是 q_current 和 solution
        // 对于 INIT 阶段，这个检测可能太严格了
        bool has_flip = checkFlip(seed, sol, weights.flip_threshold);
        
        // DEBUG: 输出第一个解的 flip 详情
        if (i == 0) {
            double max_diff = 0.0;
            int max_diff_joint = -1;
            for (size_t j = 0; j < seed.size() && j < sol.size(); ++j) {
                double diff = std::abs(seed[j] - sol[j]);
                if (diff > max_diff) {
                    max_diff = diff;
                    max_diff_joint = static_cast<int>(j);
                }
            }
            RCLCPP_INFO(rclcpp::get_logger("IK_CostFunc"), 
                "Flip check: max_diff=%.3f rad (%.1f deg) at joint %d, threshold=%.3f, has_flip=%s",
                max_diff, max_diff * 180.0 / M_PI, max_diff_joint, 
                weights.flip_threshold, has_flip ? "YES" : "NO");
        }
        
        if (has_flip) {
            r.cost_flip = 10.0;  // 高惩罚
            r.is_valid = false;
        }
        
        // C5: 关节中值偏离成本 (引导IK解远离关节极限，倾向舒适姿态)
        r.cost_midpoint = computeMidpointCost(sol, weights.midpoint_weights);
        
        // 总代价
        r.cost_total = weights.lambda_displ * r.cost_displ
                     + weights.lambda_limit * r.cost_limit
                     + weights.lambda_manip * r.cost_manip
                     + weights.lambda_flip * r.cost_flip
                     + weights.lambda_midpoint * r.cost_midpoint;
        
        results.push_back(r);
    }
    
    return results;
}

int IKKinematicFunctions::selectOptimalSolution(
    const std::vector<IKSolution>& solutions,
    const std::vector<IKCostResult>& costs
) {
    int best_idx = -1;
    double best_cost = std::numeric_limits<double>::max();
    
    for (size_t i = 0; i < solutions.size() && i < costs.size(); ++i) {
        if (solutions[i].success && costs[i].is_valid) {
            if (costs[i].cost_total < best_cost) {
                best_cost = costs[i].cost_total;
                best_idx = static_cast<int>(i);
            }
        }
    }
    
    return best_idx;
}

Eigen::Vector3d IKKinematicFunctions::computeElbowPosition(
    const Eigen::Vector3d& shoulder_pos,
    const Eigen::Vector3d& wrist_pos,
    double psi
) {
    // 计算肩到腕的向量
    Eigen::Vector3d sw = wrist_pos - shoulder_pos;
    double d = sw.norm();
    
    if (d > l_upper_ + l_fore_ || d < std::abs(l_upper_ - l_fore_)) {
        // 无法达到
        return shoulder_pos;
    }
    
    // 计算肘部在肩-腕连线上的投影距离
    double cos_alpha = (l_upper_ * l_upper_ + d * d - l_fore_ * l_fore_) / (2 * l_upper_ * d);
    double h = l_upper_ * std::sqrt(1 - cos_alpha * cos_alpha);
    double t = l_upper_ * cos_alpha;
    
    // 在肩-腕连线上的点
    Eigen::Vector3d p = shoulder_pos + (t / d) * sw;
    
    // 垂直于肩-腕连线的方向 (使用臂角 psi 参数化)
    Eigen::Vector3d perp1 = sw.cross(Eigen::Vector3d::UnitZ()).normalized();
    Eigen::Vector3d perp2 = sw.cross(perp1).normalized();
    
    // 肘部位置
    Eigen::Vector3d elbow = p + h * (std::cos(psi) * perp1 + std::sin(psi) * perp2);
    
    return elbow;
}

double IKKinematicFunctions::computeManipulability(const std::vector<double>& joint_positions) {
    // Yoshikawa Manipulability Index: w = sqrt(det(J * J^T))
    // 使用 MoveIt 的 getJacobian() 计算雅可比矩阵
    // 返回成本 C_manip = 1 / (w + epsilon)，w 越大越灵活，成本越低
    
    constexpr double epsilon_manip = 1.0;  // 防止分母为0
    
    if (!robot_state_ || !joint_model_group_) {
        // 如果没有 robot_state，返回默认成本
        return 1.0;
    }
    
    // 设置关节位置
    robot_state_->setJointGroupPositions(joint_model_group_, joint_positions);
    robot_state_->update();  // 更新内部状态
    
    // 获取末端 Link 名称
    const std::string& tip_link = joint_model_group_->getLinkModelNames().back();
    const moveit::core::LinkModel* link_model = robot_state_->getLinkModel(tip_link);
    
    if (!link_model) {
        return 1.0;
    }
    
    // 计算雅可比矩阵 (6 x n_joints)
    Eigen::MatrixXd jacobian;
    Eigen::Vector3d reference_point(0.0, 0.0, 0.0);  // 末端参考点偏移
    
    bool success = robot_state_->getJacobian(
        joint_model_group_,
        link_model,
        reference_point,
        jacobian
    );
    
    if (!success || jacobian.cols() == 0) {
        return 1.0;
    }
    
    // 计算 Yoshikawa Index: w = sqrt(det(J * J^T))
    // 对于 6xn 的 Jacobian (n >= 6)，J*J^T 是 6x6 矩阵
    Eigen::MatrixXd JJT = jacobian * jacobian.transpose();
    double det_JJT = JJT.determinant();
    
    // 确保行列式非负（数值误差可能导致微小负值）
    double w = (det_JJT > 0) ? std::sqrt(det_JJT) : 0.0;
    
    // 返回成本：w 越大，成本越低
    // C_manip = 1 / (w + epsilon)
    return 1.0 / (w + epsilon_manip);
}

bool IKKinematicFunctions::checkFlip(
    const std::vector<double>& seed,
    const std::vector<double>& solution,
    double threshold
) {
    for (size_t i = 0; i < seed.size() && i < solution.size(); ++i) {
        if (std::abs(seed[i] - solution[i]) > threshold) {
            return true;
        }
    }
    return false;
}

double IKKinematicFunctions::computeMidpointCost(
    const std::vector<double>& solution,
    const std::vector<double>& midpoint_weights
) const {
    // 计算各关节偏离中值的加权距离
    // C_midpoint = Σ w_j * (q_j - q_mid_j)²
    // 引导 IK 解倾向关节活动范围中间区域，避免极端姿态
    
    if (joint_lower_limits_.size() != joint_upper_limits_.size()) {
        return 0.0;
    }
    
    double cost = 0.0;
    for (size_t j = 0; j < solution.size() && j < joint_lower_limits_.size(); ++j) {
        double mid = (joint_lower_limits_[j] + joint_upper_limits_[j]) / 2.0;
        double range = joint_upper_limits_[j] - joint_lower_limits_[j];
        if (range < 1e-6) continue;
        
        // 归一化偏离 (0 = 在中心, 1 = 在极限)
        double normalized_deviation = (solution[j] - mid) / (range / 2.0);
        double w = (j < midpoint_weights.size()) ? midpoint_weights[j] : 1.0;
        cost += w * normalized_deviation * normalized_deviation;
    }
    
    return cost;
}

}  // namespace executor
}  // namespace g1_motion

