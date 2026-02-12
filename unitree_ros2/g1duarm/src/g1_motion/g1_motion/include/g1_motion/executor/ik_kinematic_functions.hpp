/**
 * @file ik_kinematic_functions.hpp
 * @brief IK 运动学函数定义
 * 
 * 对应文档 A.1 ik_kinematicFunction():
 * - ik_nullSpaceSeeding(): 零空间种子生成
 * - ik_solveJoints(): IK 求解
 * - ik_jointCostFunction(): 关节代价函数
 * 
 * @version 1.0
 * @date 2026-01-31
 */

#pragma once

#include <vector>
#include <string>
#include <Eigen/Dense>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <rclcpp/rclcpp.hpp>

// MoveIt
#include <moveit/robot_model/robot_model.h>
#include <moveit/robot_state/robot_state.h>

namespace g1_motion {
namespace executor {

/**
 * @brief IK 种子关节配置
 */
struct IKSeedConfig {
    int num_seeds = 50;             // 臂角采样数量 (增加到50以提高解的多样性)
    double psi_range = M_PI;        // 臂角范围 [-psi_range, psi_range]
    bool use_joint_midpoint = true; // 使用关节中值作为 seed 参考 (而非 q_current)
};

/**
 * @brief IK 求解结果
 */
struct IKSolution {
    bool success = false;
    std::vector<double> positions;  // 7 DOF 关节角
    double psi = 0.0;               // 臂角
};

/**
 * @brief IK 代价权重配置
 * 
 * 对应文档 A.1.3 评价函数权重
 * 
 * V2.1 更新: 提升 shoulder_yaw 权重，避免极端肩部外旋导致自碰撞
 */
struct IKCostWeights {
    double lambda_displ = 1.0;      // 关节位移成本权重
    double lambda_limit = 3.0;      // 关节限位成本权重
    double lambda_manip = 2.0;      // 可操作度成本权重
    double lambda_flip = 4.0;       // 连续性成本权重
    double lambda_midpoint = 2.5;   // 关节中值偏离成本权重 (V2.1 新增)
    
    // 关节位移权重 (V2.1: 大幅提升 shoulder_yaw 权重，避免极端外旋)
    // [shoulder_pitch, shoulder_roll, shoulder_yaw, elbow, wrist_roll, wrist_pitch, wrist_yaw]
    std::vector<double> joint_weights = {1.0, 2.5, 4.0, 1.0, 0.3, 0.3, 0.3};
    
    // 关节中值偏离权重 (V2.1: shoulder_yaw 更高权重，引导肘部弯曲而非肩部极端外旋)
    std::vector<double> midpoint_weights = {0.5, 0.8, 3.0, 1.5, 0.2, 0.2, 0.2};
    
    // Flip 检测阈值
    double flip_threshold = 1.5;    // rad
};

/**
 * @brief IK 代价详情
 */
struct IKCostResult {
    double cost_displ = 0.0;        // 加权关节位移成本
    double cost_limit = 0.0;        // 关节限位成本
    double cost_manip = 0.0;        // 可操作度成本
    double cost_flip = 0.0;         // 连续性成本
    double cost_midpoint = 0.0;     // 关节中值偏离成本 (V2.1 新增)
    double cost_total = 0.0;        // 总代价
    bool is_valid = true;           // 解是否有效 (未被 flip 淘汰)
};

/**
 * @class IKKinematicFunctions
 * @brief IK 运动学函数类
 */
class IKKinematicFunctions {
public:
    /**
     * @brief 构造函数 (从 ROS2 参数读取 joint_limits.yaml)
     * @param arm_side "left" 或 "right"
     * @param robot_model 机器人模型 (用于初始化 RobotState)
     * @param node ROS2 节点 (用于读取 joint_limits 参数)
     */
    explicit IKKinematicFunctions(
        const std::string& arm_side, 
        moveit::core::RobotModelConstPtr robot_model,
        rclcpp::Node::SharedPtr node = nullptr
    );
    
    /**
     * @brief 零空间种子生成
     * 
     * 对应文档 A.1.1 ik_nullSpaceSeeding()
     * 
     * @param q_current 当前关节角
     * @param target_pose 目标末端位姿
     * @param config 种子配置
     * @return N 个种子关节配置
     */
    std::vector<std::vector<double>> ik_nullSpaceSeeding(
        const std::vector<double>& q_current,
        const geometry_msgs::msg::PoseStamped& target_pose,
        const IKSeedConfig& config = IKSeedConfig()
    );
    
    /**
     * @brief IK 求解
     * 
     * 对应文档 A.1.2 ik_solveJoints()
     * 调用 MoveIt RobotState::setFromIK()
     * 
     * @param seed_joints N 个种子关节
     * @param target_pose 目标位姿
     * @return N 个 IK 解 (成功的)
     */
    std::vector<IKSolution> ik_solveJoints(
        const std::vector<std::vector<double>>& seed_joints,
        const geometry_msgs::msg::PoseStamped& target_pose
    );
    
    /**
     * @brief 关节代价函数
     * 
     * 对应文档 A.1.3 ik_jointCostFunction()
     * 
     * @param seed_joints 种子关节角
     * @param solutions IK 解
     * @param q_current 当前/基准关节角
     * @param weights 代价权重
     * @return 每个解的代价结果
     */
    std::vector<IKCostResult> ik_jointCostFunction(
        const std::vector<std::vector<double>>& seed_joints,
        const std::vector<IKSolution>& solutions,
        const std::vector<double>& q_current,
        const IKCostWeights& weights = IKCostWeights()
    );
    
    /**
     * @brief 选择最优 IK 解
     * @param solutions IK 解列表
     * @param costs 代价结果列表
     * @return 最优解的索引，-1 表示没有有效解
     */
    int selectOptimalSolution(
        const std::vector<IKSolution>& solutions,
        const std::vector<IKCostResult>& costs
    );

private:
    std::string arm_side_;
    std::string planning_group_;
    
    // MoveIt
    moveit::core::RobotModelConstPtr robot_model_;
    moveit::core::RobotStatePtr robot_state_;
    const moveit::core::JointModelGroup* joint_model_group_;

    // G1 机器人几何参数 (from URDF joint origins, 一次性计算写死)
    // === 二连杆模型 (用于 seed 几何计算) ===
    // shoulder_roll → elbow: ~0.185m (刚性, 中间只有 shoulder_yaw 旋转)
    // elbow → wrist_yaw_link: ~0.184m (刚性, 中间的 wrist_roll/pitch 不改变距离)
    // wrist_yaw_link → TCP: ~0.122m (固定偏移, 含 gripper 安装旋转)
    double l_upper_ = 0.185;            // 上臂: shoulder_roll → elbow
    double l_fore_wrist_ = 0.184;       // 前臂: elbow → wrist_yaw_link (刚性段)
    double l_fore_ = 0.306;             // elbow → TCP (仅用于旧的可达性粗判)
    
    // === 肩部位置 (torso_link 坐标系, 从 URDF 计算, 写死) ===
    // left_shoulder_pitch_joint origin: (0.00396, 0.10022, 0.24778) rpy(0.279,0,0)
    // + left_shoulder_roll_joint origin: (0, 0.038, -0.0138) rpy(-0.279,0,0)
    // 合计 shoulder_roll_link 在 torso 下约 (0.007, 0.141, 0.245)
    // (实际值依赖 q_reference, 但 pitch 关节旋转影响不大, 取 home 姿态值)
    static constexpr double shoulder_pos_left_[3]  = {0.0068, 0.1405, 0.2453};
    static constexpr double shoulder_pos_right_[3] = {0.0068, -0.1405, 0.2453};
    
    // === wrist_yaw_link → TCP 的固定偏移 (在 wrist_yaw_link 坐标系下) ===
    // gripper_base_joint: xyz(0.0415, 0.003, 0) rpy(π/2, 0, π/2)
    // TCP_joint: xyz(0.0018, 0, 0.08) rpy(0,0,0) relative to gripper_base
    // 经旋转变换后在 wrist_yaw 坐标系下: (0.1215, 0.0048, ~0)
    static constexpr double wrist_to_tcp_local_[3] = {0.1215, 0.0048, 0.0};
    
    // === gripper 安装旋转 rpy(π/2, 0, π/2) ===
    // 用于从 TCP 目标朝向反推 wrist_yaw_link 朝向
    // R_gripper_mount 的逆 (预计算写死):
    //   R_mount = Rz(π/2) * Ry(0) * Rx(π/2)
    //   R_mount^{-1} 存为 3x3, row-major
    // 实际计算: 通过 Eigen 在构造函数初始化一次
    
    // 关节限位 (从 joint_limits.yaml 参数获取)
    std::vector<double> joint_lower_limits_;
    std::vector<double> joint_upper_limits_;
    
    /**
     * @brief 从 ROS2 参数读取 joint_limits.yaml (V3.2 新增)
     * @param node ROS2 节点
     * @param arm_lower "left" 或 "right" (小写)
     * @return 是否成功读取
     */
    bool loadJointLimitsFromParams(rclcpp::Node::SharedPtr node, const std::string& arm_lower);
    
    /**
     * @brief 计算肘部位置
     */
    Eigen::Vector3d computeElbowPosition(
        const Eigen::Vector3d& shoulder_pos,
        const Eigen::Vector3d& wrist_pos,
        double psi  // 臂角
    );
    
    /**
     * @brief 计算可操作度成本 (基于 Yoshikawa Index)
     * 
     * 使用 MoveIt 的 getJacobian() 计算雅可比矩阵
     * Yoshikawa Index: w = sqrt(det(J * J^T))
     * 返回成本: C_manip = 1 / (w + epsilon)
     * 
     * @param joint_positions 关节角度
     * @return 可操作度成本 (w 越大成本越低)
     */
    double computeManipulability(const std::vector<double>& joint_positions);
    
    /**
     * @brief 检测关节 flip
     */
    bool checkFlip(
        const std::vector<double>& seed,
        const std::vector<double>& solution,
        double threshold
    );
    
    /**
     * @brief 获取关节中值 (V2.1 新增)
     * 
     * 返回各关节限位的中点值，作为更合理的 seed 参考
     * 这样可以避免从极端位置开始搜索，引导 IK 解向舒适区收敛
     */
    std::vector<double> getJointMidpoints() const;
    
    /**
     * @brief 计算关节中值偏离成本 (V2.1 新增)
     * 
     * 惩罚远离关节中值的解，特别是 shoulder_yaw 的极端值
     */
    double computeMidpointCost(
        const std::vector<double>& solution,
        const std::vector<double>& midpoint_weights
    ) const;
};

}  // namespace executor
}  // namespace g1_motion
