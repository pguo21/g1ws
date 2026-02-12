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
#include <fstream>
#include <chrono>
#include <iomanip>
#include <sstream>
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
    // V4.0 重写: 正确的二连杆模型 + wrist 朝向反推
    //
    // 核心改进:
    // 1. 从 TCP 目标位姿反推 wrist_yaw_link 位置 (纯矩阵运算)
    // 2. 用 shoulder→wrist (0.185+0.184=0.369m) 做二连杆, 不再用到TCP的距离
    // 3. wrist 关节从目标朝向粗估初值
    // 4. q_current 和 joint_midpoint 始终作为额外 seed
    // ========================================================
    
    const int n_joints = 7;
    
    // --- Step 0: 肩部位置 (写死, 零FK开销) ---
    Eigen::Vector3d p_shoulder;
    if (arm_side_ == "left") {
        p_shoulder = Eigen::Vector3d(shoulder_pos_left_[0], shoulder_pos_left_[1], shoulder_pos_left_[2]);
    } else {
        p_shoulder = Eigen::Vector3d(shoulder_pos_right_[0], shoulder_pos_right_[1], shoulder_pos_right_[2]);
    }
    
    // --- Step 1: 从 TCP 目标位姿反推 wrist_yaw_link 位置 ---
    Eigen::Vector3d p_tcp(
        target_pose.pose.position.x,
        target_pose.pose.position.y,
        target_pose.pose.position.z
    );
    
    // TCP 目标朝向 (torso_link 坐标系下)
    Eigen::Quaterniond q_tcp(
        target_pose.pose.orientation.w,
        target_pose.pose.orientation.x,
        target_pose.pose.orientation.y,
        target_pose.pose.orientation.z
    );
    Eigen::Matrix3d R_tcp = q_tcp.toRotationMatrix();
    
    // Gripper 安装旋转: rpy(π/2, 0, π/2)
    // R_mount = Rz(π/2) * Ry(0) * Rx(π/2)
    Eigen::Matrix3d R_mount;
    R_mount = Eigen::AngleAxisd(M_PI_2, Eigen::Vector3d::UnitZ())
            * Eigen::AngleAxisd(0.0,    Eigen::Vector3d::UnitY())
            * Eigen::AngleAxisd(M_PI_2, Eigen::Vector3d::UnitX());
    
    // R_wrist_needed = R_tcp * R_mount^{-1}
    Eigen::Matrix3d R_wrist = R_tcp * R_mount.transpose();
    
    // wrist_yaw_link → TCP 偏移 (在 wrist 坐标系下)
    Eigen::Vector3d wrist_to_tcp_local(wrist_to_tcp_local_[0], wrist_to_tcp_local_[1], wrist_to_tcp_local_[2]);
    
    // p_wrist = p_tcp - R_wrist * wrist_to_tcp_local
    Eigen::Vector3d p_wrist = p_tcp - R_wrist * wrist_to_tcp_local;
    
    // --- Step 2: 二连杆可达性检查 (shoulder → TCP) ---
    // 注意: 用 shoulder→TCP 距离做可达性判断和肘角计算 (l_upper_+l_fore_=0.491m)
    //       因为 wrist 链有 3 个关节 (roll/pitch/yaw), elbow→wrist 距离不固定
    //       反推的 p_wrist 仅用于 Step 3 估算 wrist 关节角度
    Eigen::Vector3d st = p_tcp - p_shoulder;       // shoulder → TCP
    Eigen::Vector3d sw = p_wrist - p_shoulder;     // shoulder → wrist (仅用于方向参考)
    double d = st.norm();                          // shoulder→TCP 距离
    double max_reach = l_upper_ + l_fore_;         // 0.185 + 0.306 = 0.491m
    double min_reach = std::abs(l_upper_ - l_fore_);  // 0.121m
    
    RCLCPP_WARN(rclcpp::get_logger("IK_Seeding"),
        "[SEED_V4] %s arm: p_shoulder=(%.4f,%.4f,%.4f), p_tcp=(%.4f,%.4f,%.4f), p_wrist=(%.4f,%.4f,%.4f)",
        arm_side_.c_str(),
        p_shoulder.x(), p_shoulder.y(), p_shoulder.z(),
        p_tcp.x(), p_tcp.y(), p_tcp.z(),
        p_wrist.x(), p_wrist.y(), p_wrist.z());
    RCLCPP_WARN(rclcpp::get_logger("IK_Seeding"),
        "[SEED_V4] %s arm: d_shoulder_tcp=%.4f, reach=[%.4f, %.4f], margin=%.4f",
        arm_side_.c_str(), d, min_reach + 0.01, max_reach - 0.01, max_reach - d);
    
    // --- Step 3: 解析式 wrist 求解 (Position-Orientation Decoupling) ---
    // 核心思路: 前 4 个关节 (shoulder pitch/roll/yaw + elbow) 确定了前臂（elbow link）的朝向
    //   R_forearm = Ry(q0) * Rx(q1) * Rz(q2) * Ry(q3)
    // 然后 wrist 需要提供的旋转 = R_forearm^{-1} * R_wrist_target
    // 从 R_diff 中提取 XYZ (Roll-Pitch-Yaw) Euler 角 → seed[4], seed[5], seed[6]
    //
    // 这比旧的 "Z-Up Heuristic" 更准确，因为它使用每个 seed 的实际 q0-q3，
    // 而不是假设前臂方向来构造一个与关节无关的坐标系。
    
    // Helper: 将角度归一化到 [-PI, PI]
    auto normalizeAngle = [](double a) -> double {
        while (a > M_PI)  a -= 2.0 * M_PI;
        while (a < -M_PI) a += 2.0 * M_PI;
        return a;
    };
    
    // Helper: 从 shoulder/elbow 关节角解析计算 wrist 三轴初值
    // 输入: q0(pitch-Y), q1(roll-X), q2(yaw-Z), q3(elbow-Y) 和 R_wrist_target
    // 返回: [wrist_roll, wrist_pitch, wrist_yaw]
    //
    // URDF FK chain (left arm, torso_link → elbow_link):
    //   shoulder_pitch_joint: origin rpy(0.27931, 0, 0), axis Y
    //   shoulder_roll_joint:  origin rpy(-0.27925, 0, 0), axis X
    //   shoulder_yaw_joint:   origin rpy(0, 0, 0), axis Z
    //   elbow_joint:          origin rpy(0, 0, 0), axis Y
    //
    // 完整旋转: R_forearm = Rx(offset0) * Ry(q0) * Rx(offset1) * Rx(q1) * Rz(q2) * Ry(q3)
    //         = Rx(0.279) * Ry(q0) * Rx(-0.279 + q1) * Rz(q2) * Ry(q3)
    // 注意: offset0/offset1 对左右臂是相反符号 (右臂 rpy 为 -0.279/+0.279)
    //
    // 对于 seed 阶段的近似, 这个 ~16° 偏移对 wrist 角度估计有显著影响
    
    // URDF rpy offsets (from joint origins)
    // left:  shoulder_pitch rpy.x = +0.27931, shoulder_roll rpy.x = -0.27925
    // right: shoulder_pitch rpy.x = -0.27931, shoulder_roll rpy.x = +0.27925
    const double rpy_offset0 = (arm_side_ == "left") ?  0.27931 : -0.27931;
    const double rpy_offset1 = (arm_side_ == "left") ? -0.27925 :  0.27925;
    
    auto computeAnalyticalWrist = [&](double q0, double q1, double q2, double q3) 
        -> std::array<double, 3> 
    {
        // FK rotation: Rx(offset0) * Ry(q0) * Rx(offset1 + q1) * Rz(q2) * Ry(q3)
        Eigen::Matrix3d R_forearm = 
            Eigen::AngleAxisd(rpy_offset0, Eigen::Vector3d::UnitX()).toRotationMatrix()
          * Eigen::AngleAxisd(q0, Eigen::Vector3d::UnitY()).toRotationMatrix()
          * Eigen::AngleAxisd(rpy_offset1 + q1, Eigen::Vector3d::UnitX()).toRotationMatrix()
          * Eigen::AngleAxisd(q2, Eigen::Vector3d::UnitZ()).toRotationMatrix()
          * Eigen::AngleAxisd(q3, Eigen::Vector3d::UnitY()).toRotationMatrix();
        
        // R_diff = R_forearm^T * R_wrist  (wrist needs to produce this rotation)
        Eigen::Matrix3d R_diff = R_forearm.transpose() * R_wrist;
        
        // Extract intrinsic XYZ Euler angles (wrist axes: Roll-X, Pitch-Y, Yaw-Z)
        // For R = Rx(roll) * Ry(pitch) * Rz(yaw):
        //   pitch = asin(-R(2,0))
        //   roll  = atan2(R(2,1), R(2,2))  
        //   yaw   = atan2(R(1,0), R(0,0))
        double wr = 0.0, wp = 0.0, wy = 0.0;
        double sin_pitch = -R_diff(2, 0);
        sin_pitch = std::clamp(sin_pitch, -1.0, 1.0);
        wp = std::asin(sin_pitch);
        
        double cos_pitch = std::cos(wp);
        if (std::abs(cos_pitch) > 1e-6) {
            wr = std::atan2(R_diff(2, 1), R_diff(2, 2));
            wy = std::atan2(R_diff(1, 0), R_diff(0, 0));
        } else {
            // Gimbal lock: pitch ≈ ±90°, set roll=0 and yaw = atan2(-R(0,1), R(1,1))
            wr = 0.0;
            wy = std::atan2(-R_diff(0, 1), R_diff(1, 1));
        }
        
        // Normalize to [-PI, PI]
        wr = normalizeAngle(wr);
        wp = normalizeAngle(wp);
        wy = normalizeAngle(wy);
        
        // Clamp to joint limits
        wr = std::clamp(wr, joint_lower_limits_[4], joint_upper_limits_[4]);
        wp = std::clamp(wp, joint_lower_limits_[5], joint_upper_limits_[5]);
        wy = std::clamp(wy, joint_lower_limits_[6], joint_upper_limits_[6]);
        
        return {wr, wp, wy};
    };
    
    // 用 q_current 的 shoulder/elbow 角度做初始 wrist 估计 (用于 Step 4c)
    double wrist_roll_est = 0.0, wrist_pitch_est = 0.0, wrist_yaw_est = 0.0;
    if (q_current.size() >= 4) {
        auto w_init = computeAnalyticalWrist(q_current[0], q_current[1], q_current[2], q_current[3]);
        wrist_roll_est  = w_init[0];
        wrist_pitch_est = w_init[1];
        wrist_yaw_est   = w_init[2];
    }
    
    RCLCPP_WARN(rclcpp::get_logger("IK_Seeding"),
        "[SEED_V4] %s arm: wrist_est=[%.3f, %.3f, %.3f] (analytical from q_current)",
        arm_side_.c_str(), wrist_roll_est, wrist_pitch_est, wrist_yaw_est);
    
    // --- Step 4a: 固定 seed: q_current ---
    seeds.push_back(q_current);
    
    // --- Step 4b: 固定 seed: joint midpoints ---
    if (config.use_joint_midpoint) {
        seeds.push_back(getJointMidpoints());
    }
    
    // --- Step 4c: 固定 seed: q_current + wrist 估计值 ---
    {
        std::vector<double> seed_wrist = q_current;
        if (seed_wrist.size() >= 7) {
            seed_wrist[4] = wrist_roll_est;
            seed_wrist[5] = wrist_pitch_est;
            seed_wrist[6] = wrist_yaw_est;
        }
        seeds.push_back(seed_wrist);
    }
    
    // --- Step 5: 二连杆几何 seed (用 shoulder→TCP 距离) ---
    // 用 l_upper_ + l_fore_ 做二连杆: TRAC-IK 解的就是 shoulder→TCP 链
    bool use_geometric = (d > min_reach + 0.01 && d < max_reach - 0.005);
    
    // 肘角 (二连杆: l_upper_ 和 l_fore_, shoulder→TCP)
    double elbow_angle_est = 0.0;
    if (use_geometric) {
        double cos_e = (l_upper_*l_upper_ + l_fore_*l_fore_ - d*d) 
                       / (2.0 * l_upper_ * l_fore_);
        cos_e = std::clamp(cos_e, -1.0, 1.0);
        elbow_angle_est = -(M_PI - std::acos(cos_e));
        // clamp to joint limits
        elbow_angle_est = std::clamp(elbow_angle_est, joint_lower_limits_[3], joint_upper_limits_[3]);
    }
    
    int num_geometric_seeds = config.num_seeds - static_cast<int>(seeds.size());
    if (num_geometric_seeds < 10) num_geometric_seeds = 10;
    
    if (use_geometric) {
        // 正常二连杆几何 seed
        for (int i = 0; i < num_geometric_seeds; ++i) {
            double psi = -config.psi_range + 
                (2.0 * config.psi_range * i) / (num_geometric_seeds - 1);
            
            // 计算肘部位置 (用 shoulder→TCP 的二连杆)
            Eigen::Vector3d p_elbow = computeElbowPosition(p_shoulder, p_tcp, psi);
            
            std::vector<double> seed(n_joints);
            
            // 肩-肘方向
            Eigen::Vector3d se = (p_elbow - p_shoulder).normalized();
            
            // J0 (shoulder_pitch): 从肩-肘方向估算
            // G1 pitch 轴是 Y, 在 torso 坐标系下
            // 手臂向前(+X)且向下(-Z)时 pitch > 0
            seed[0] = std::atan2(-se.z(), se.x());
            
            // J1 (shoulder_roll): 侧向
            // 左臂向外(+Y) → positive roll; 右臂向外(-Y) → negative roll
            seed[1] = std::atan2(se.y(), std::sqrt(se.x()*se.x() + se.z()*se.z()));
            
            // J2 (shoulder_yaw): 在关节限位范围内均匀分布
            double yaw_range_low = joint_lower_limits_[2];
            double yaw_range_high = joint_upper_limits_[2];
            seed[2] = yaw_range_low + (yaw_range_high - yaw_range_low) * i / (num_geometric_seeds - 1);
            
            // J3 (elbow): 从二连杆几何
            seed[3] = elbow_angle_est;
            
            // J4-J6 (wrist): 解析式 FK 反推 (Position-Orientation Decoupling)
            // 用当前 seed 的 q0-q3 计算前臂 FK, 然后求 wrist 需要的旋转
            auto wrist_analytical = computeAnalyticalWrist(seed[0], seed[1], seed[2], seed[3]);
            seed[4] = wrist_analytical[0];
            seed[5] = wrist_analytical[1];
            seed[6] = wrist_analytical[2];
            
            // clamp all (redundant for wrist but needed for shoulder/elbow)
            for (size_t j = 0; j < seed.size() && j < joint_lower_limits_.size(); ++j) {
                seed[j] = std::clamp(seed[j], joint_lower_limits_[j], joint_upper_limits_[j]);
            }
            
            seeds.push_back(seed);
        }
    } else {
        // 不可达 / 边界区域 → 广撒网: 在关节空间均匀采样
        RCLCPP_WARN(rclcpp::get_logger("IK_Seeding"),
            "[SEED_V4] %s arm: NEAR-BOUNDARY (d=%.4f, max=%.4f), using joint-space sampling",
            arm_side_.c_str(), d, max_reach);
        
        for (int i = 0; i < num_geometric_seeds; ++i) {
            double t = static_cast<double>(i) / (num_geometric_seeds - 1);  // [0, 1]
            std::vector<double> seed(n_joints);
            
            // shoulder_pitch: 在常用范围 [0.3, 1.8] 内采样 (向前向下)
            seed[0] = 0.3 + 1.5 * t;
            
            // shoulder_roll: 在限位内采样
            seed[1] = joint_lower_limits_[1] + 
                     (joint_upper_limits_[1] - joint_lower_limits_[1]) * 
                     (0.5 + 0.4 * std::sin(2 * M_PI * t));
            
            // shoulder_yaw: 在限位内均匀采样
            seed[2] = joint_lower_limits_[2] + 
                     (joint_upper_limits_[2] - joint_lower_limits_[2]) * t;
            
            // elbow: 在常用范围内采样
            seed[3] = joint_lower_limits_[3] + 
                     (joint_upper_limits_[3] - joint_lower_limits_[3]) * 0.3 * (1.0 + std::sin(3 * M_PI * t));
            
            // wrist: 解析式 FK 反推 (与 geometric seed 使用相同逻辑)
            auto wrist_analytical = computeAnalyticalWrist(seed[0], seed[1], seed[2], seed[3]);
            seed[4] = wrist_analytical[0];
            seed[5] = wrist_analytical[1];
            seed[6] = wrist_analytical[2];
            
            // clamp all
            for (size_t j = 0; j < seed.size() && j < joint_lower_limits_.size(); ++j) {
                seed[j] = std::clamp(seed[j], joint_lower_limits_[j], joint_upper_limits_[j]);
            }
            
            seeds.push_back(seed);
        }
    }
    
    // --- DEBUG: 打印 seed 摘要 ---
    RCLCPP_WARN(rclcpp::get_logger("IK_Seeding"),
        "[SEED_V4] %s arm: Generated %zu seeds (geometric=%s, elbow_est=%.4f)",
        arm_side_.c_str(), seeds.size(), use_geometric ? "YES" : "NO", elbow_angle_est);
    for (size_t i = 0; i < seeds.size() && i < 5; ++i) {
        const auto& s = seeds[i];
        RCLCPP_WARN(rclcpp::get_logger("IK_Seeding"),
            "[SEED_V4] %s seed[%zu]: [%.4f, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f]",
            arm_side_.c_str(), i, s[0], s[1], s[2], s[3], s[4], s[5], s[6]);
    }
    if (seeds.size() > 5) {
        const auto& s = seeds.back();
        RCLCPP_WARN(rclcpp::get_logger("IK_Seeding"),
            "[SEED_V4] %s seed[%zu]: [%.4f, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f]",
            arm_side_.c_str(), seeds.size()-1, s[0], s[1], s[2], s[3], s[4], s[5], s[6]);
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

    // DEBUG: 输出 target_global 和 tip_link（只在第一次）
    static bool first_call = true;
    if (first_call || seed_joints.size() > 0) {
        Eigen::Vector3d pos = target_global.translation();
        Eigen::Quaterniond quat(target_global.rotation());
        RCLCPP_WARN(rclcpp::get_logger("IK_Solve"),
            "[IK_DEBUG] setFromIK: group=%s, tip_link=%s, target_global: pos=(%.4f, %.4f, %.4f), quat=(%.4f, %.4f, %.4f, %.4f)",
            planning_group_.c_str(), tip_link.c_str(),
            pos.x(), pos.y(), pos.z(),
            quat.x(), quat.y(), quat.z(), quat.w());
        first_call = false;
    }

    int seed_idx = 0;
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
            RCLCPP_WARN(rclcpp::get_logger("IK_Solve"),
                "[IK_DEBUG] seed[%d] SUCCESS: sol=[%.4f, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f]",
                seed_idx, sol.positions[0], sol.positions[1], sol.positions[2],
                sol.positions[3], sol.positions[4], sol.positions[5], sol.positions[6]);
        } else {
            sol.success = false;
            // DEBUG: 尝试不带 limit_callback 求解，看是否是限位导致失败
            if (seed_idx < 5) {
                robot_state_->setJointGroupPositions(joint_model_group_, seed);
                robot_state_->update();
                bool found_no_limit = robot_state_->setFromIK(
                    joint_model_group_, target_global, tip_link, 0.1);
                if (found_no_limit) {
                    std::vector<double> debug_sol;
                    robot_state_->copyJointGroupPositions(joint_model_group_, debug_sol);
                    RCLCPP_WARN(rclcpp::get_logger("IK_Solve"),
                        "[IK_DEBUG] seed[%d] FAILED with limit_callback, but SUCCEEDED without! sol=[%.4f, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f]",
                        seed_idx, debug_sol[0], debug_sol[1], debug_sol[2],
                        debug_sol[3], debug_sol[4], debug_sol[5], debug_sol[6]);
                    // 检查哪些关节超出yaml限位
                    for (size_t j = 0; j < debug_sol.size() && j < joint_lower_limits_.size(); ++j) {
                        if (debug_sol[j] < joint_lower_limits_[j] || debug_sol[j] > joint_upper_limits_[j]) {
                            RCLCPP_WARN(rclcpp::get_logger("IK_Solve"),
                                "[IK_DEBUG]   joint[%zu] = %.4f OUT OF YAML LIMIT [%.4f, %.4f]",
                                j, debug_sol[j], joint_lower_limits_[j], joint_upper_limits_[j]);
                        }
                    }
                } else {
                    RCLCPP_WARN(rclcpp::get_logger("IK_Solve"),
                        "[IK_DEBUG] seed[%d] FAILED both with and without limit_callback",
                        seed_idx);
                }
            }
        }
        
        solutions.push_back(sol);
        seed_idx++;
    }
    
    // ====== CSV DUMP: 所有 seed + IK 结果 ======
    {
        auto now = std::chrono::system_clock::now();
        auto t = std::chrono::system_clock::to_time_t(now);
        std::ostringstream fname;
        fname << "/tmp/ik_seeds_" << arm_side_ << "_" 
              << std::put_time(std::localtime(&t), "%Y%m%d_%H%M%S") << ".csv";
        std::ofstream csv(fname.str());
        if (csv.is_open()) {
            // Header
            csv << "seed_idx,type,"
                << "seed_pitch,seed_roll,seed_yaw,seed_elbow,seed_wrist_r,seed_wrist_p,seed_wrist_y,"
                << "ik_success,"
                << "sol_pitch,sol_roll,sol_yaw,sol_elbow,sol_wrist_r,sol_wrist_p,sol_wrist_y,"
                << "target_x,target_y,target_z,target_qx,target_qy,target_qz,target_qw" << std::endl;
            
            for (size_t i = 0; i < seed_joints.size(); ++i) {
                const auto& sd = seed_joints[i];
                std::string stype;
                if (i == 0) stype = "q_current";
                else if (i == 1) stype = "midpoint";
                else if (i == 2) stype = "q_cur+wrist";
                else stype = "geometric_" + std::to_string(i - 3);
                
                csv << i << "," << stype;
                // seed values
                for (size_t j = 0; j < sd.size(); ++j) {
                    csv << "," << std::fixed << std::setprecision(6) << sd[j];
                }
                // pad if seed has < 7 elements
                for (size_t j = sd.size(); j < 7; ++j) csv << ",";
                
                // IK result
                if (i < solutions.size()) {
                    csv << "," << (solutions[i].success ? 1 : 0);
                    if (solutions[i].success) {
                        for (size_t j = 0; j < solutions[i].positions.size(); ++j) {
                            csv << "," << std::fixed << std::setprecision(6) << solutions[i].positions[j];
                        }
                        for (size_t j = solutions[i].positions.size(); j < 7; ++j) csv << ",";
                    } else {
                        csv << ",,,,,,,";
                    }
                } else {
                    csv << ",0,,,,,,,";
                }
                
                // target pose
                csv << "," << std::fixed << std::setprecision(6)
                    << target_pose.pose.position.x << ","
                    << target_pose.pose.position.y << ","
                    << target_pose.pose.position.z << ","
                    << target_pose.pose.orientation.x << ","
                    << target_pose.pose.orientation.y << ","
                    << target_pose.pose.orientation.z << ","
                    << target_pose.pose.orientation.w;
                csv << std::endl;
            }
            
            // 额外写入限位信息
            csv << std::endl << "# Joint Limits (yaml)" << std::endl;
            csv << "lower";
            for (size_t j = 0; j < joint_lower_limits_.size(); ++j)
                csv << "," << std::fixed << std::setprecision(6) << joint_lower_limits_[j];
            csv << std::endl;
            csv << "upper";
            for (size_t j = 0; j < joint_upper_limits_.size(); ++j)
                csv << "," << std::fixed << std::setprecision(6) << joint_upper_limits_[j];
            csv << std::endl;
            
            csv.close();
            RCLCPP_WARN(rclcpp::get_logger("IK_Solve"),
                "[IK_CSV] Dumped %zu seeds to %s", seed_joints.size(), fname.str().c_str());
        }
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
    // V4.1: 使用 l_fore_ (shoulder→TCP 的二连杆)
    // 调用方传入的 wrist_pos 实际上是 TCP 位置
    
    Eigen::Vector3d sw = wrist_pos - shoulder_pos;
    double d = sw.norm();
    
    if (d > l_upper_ + l_fore_ || d < std::abs(l_upper_ - l_fore_)) {
        // 不可达, 返回中点作为 fallback
        return shoulder_pos + 0.5 * sw;
    }
    
    // 肘部在 shoulder→TCP 连线上的投影距离
    double cos_alpha = (l_upper_ * l_upper_ + d * d - l_fore_ * l_fore_) / (2 * l_upper_ * d);
    cos_alpha = std::clamp(cos_alpha, -1.0, 1.0);
    double h = l_upper_ * std::sqrt(1.0 - cos_alpha * cos_alpha);
    double t = l_upper_ * cos_alpha;
    
    // 连线上的投影点
    Eigen::Vector3d p = shoulder_pos + (t / d) * sw;
    
    // 垂直于 sw 的方向 (修复 perp1 退化问题)
    // 当 sw ∥ Z 时 cross(UnitZ) 趋近零, 改用 UnitY
    Eigen::Vector3d ref_axis = Eigen::Vector3d::UnitZ();
    Eigen::Vector3d sw_norm = sw.normalized();
    if (std::abs(sw_norm.dot(ref_axis)) > 0.95) {
        // sw 近乎竖直, 换用 Y 轴作参考
        ref_axis = Eigen::Vector3d::UnitY();
    }
    Eigen::Vector3d perp1 = sw.cross(ref_axis);
    double perp1_norm = perp1.norm();
    if (perp1_norm < 1e-10) {
        // 极端退化, 用 X
        perp1 = sw.cross(Eigen::Vector3d::UnitX());
        perp1_norm = perp1.norm();
    }
    perp1 /= perp1_norm;
    Eigen::Vector3d perp2 = sw.cross(perp1).normalized();
    
    // 臂角 psi 参数化的肘部位置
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

