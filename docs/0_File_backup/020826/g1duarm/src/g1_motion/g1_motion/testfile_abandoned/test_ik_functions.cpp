/**
 * @file test_ik_functions.cpp
 * @brief IK 函数测试节点 - 验证 ik_kinematicFunction() 实现
 * 
 * 功能:
 * 1. 使用 g1_startup 的 MoveIt 配置
 * 2. 从 g1_joint_config.yaml 读取初始关节角
 * 3. 测试默认 pose: torso_link, position[0.32, 0.15, 0.015], orientation[0,0,0,1]
 * 4. 详细输出:
 *    - q_seedJoints[N]: 每个种子关节
 *    - q_sol[N]: 每个 IK 解
 *    - 最终 q_sol 和每个 cost 分量
 * 
 * 用法:
 *   # 首先启动 MoveIt
 *   ros2 launch g1_startup g1_startup.launch.py use_executor:=false use_controlros:=false
 *   
 *   # 然后运行测试
 *   ros2 run g1_motion test_ik_functions
 * 
 * @date 2026-02-03
 */

#include <rclcpp/rclcpp.hpp>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <fstream>

// MoveIt
#include <moveit/robot_model_loader/robot_model_loader.h>
#include <moveit/robot_state/robot_state.h>
#include <moveit/planning_scene/planning_scene.h>

// 自定义 IK 函数
#include "g1_motion/executor/ik_kinematic_functions.hpp"

#include <tf2_eigen/tf2_eigen.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <ament_index_cpp/get_package_share_directory.hpp>
#include <yaml-cpp/yaml.h>

using namespace g1_motion::executor;

class IKTester : public rclcpp::Node {
public:
    IKTester() : Node("ik_tester") {
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "╔══════════════════════════════════════════════════════════╗");
        RCLCPP_INFO(get_logger(), "║     IK Kinematic Functions Tester                        ║");
        RCLCPP_INFO(get_logger(), "║     验证 ik_nullSpaceSeeding / ik_solveJoints /          ║");
        RCLCPP_INFO(get_logger(), "║     ik_jointCostFunction 实现                            ║");
        RCLCPP_INFO(get_logger(), "╚══════════════════════════════════════════════════════════╝");
        RCLCPP_INFO(get_logger(), " ");
    }
    
    bool initialize() {

        // 1. 加载机器人模型 (使用 g1_startup 配置)
        RCLCPP_INFO(get_logger(), "[Init] Loading robot model from g1_startup...");
        robot_model_loader_ = std::make_shared<robot_model_loader::RobotModelLoader>(
            shared_from_this(), "robot_description");
        robot_model_ = robot_model_loader_->getModel();
        
        if (!robot_model_) {
            RCLCPP_ERROR(get_logger(), "Failed to load robot model!");
            RCLCPP_ERROR(get_logger(), "请先启动 MoveIt:");
            RCLCPP_ERROR(get_logger(), "  ros2 launch g1_startup g1_startup.launch.py use_executor:=false use_controlros:=false");
            return false;
        }
        
        RCLCPP_INFO(get_logger(), "[Init] Robot model loaded: %s", robot_model_->getName().c_str());
        
        // 2. 初始化 RobotState
        robot_state_ = std::make_shared<moveit::core::RobotState>(robot_model_);
        robot_state_->setToDefaultValues();
        
        // 3. 从 yaml 加载初始关节角
        loadJointConfigFromYaml();
        
        // 4. 初始化 IK 求解器 (传入 node 以读取 joint_limits.yaml)
        ik_left_ = std::make_unique<IKKinematicFunctions>("left", robot_model_, shared_from_this());
        ik_right_ = std::make_unique<IKKinematicFunctions>("right", robot_model_, shared_from_this());
        
        RCLCPP_INFO(get_logger(), "[Init] IK solvers initialized for left and right arms");
        
        // 5. 显示 group 信息
        printGroupInfo();
        
        return true;
    }
    
    void loadJointConfigFromYaml() {
        try {
            std::string pkg_path = ament_index_cpp::get_package_share_directory("g1_motion");
            std::string yaml_path = pkg_path + "/config/g1_joint_config.yaml";
            
            RCLCPP_INFO(get_logger(), "[Init] Loading joint config from: %s", yaml_path.c_str());
            
            YAML::Node config = YAML::LoadFile(yaml_path);
            
            // 使用 GP_State_HC 作为初始位置
            if (config["GP_State_HC"] && config["GP_State_HC"]["joints"]) {
                auto joints = config["GP_State_HC"]["joints"];
                
                // 左臂 (7 DOF)
                q_init_left_ = {
                    joints["motor_15_left_shoulder_pitch"].as<double>(),
                    joints["motor_16_left_shoulder_roll"].as<double>(),
                    joints["motor_17_left_shoulder_yaw"].as<double>(),
                    joints["motor_18_left_elbow"].as<double>(),
                    joints["motor_19_left_wrist_roll"].as<double>(),
                    joints["motor_20_left_wrist_pitch"].as<double>(),
                    joints["motor_21_left_wrist_yaw"].as<double>()
                };
                
                // 右臂 (7 DOF)
                q_init_right_ = {
                    joints["motor_22_right_shoulder_pitch"].as<double>(),
                    joints["motor_23_right_shoulder_roll"].as<double>(),
                    joints["motor_24_right_shoulder_yaw"].as<double>(),
                    joints["motor_25_right_elbow"].as<double>(),
                    joints["motor_26_right_wrist_roll"].as<double>(),
                    joints["motor_27_right_wrist_pitch"].as<double>(),
                    joints["motor_28_right_wrist_yaw"].as<double>()
                };
                
                RCLCPP_INFO(get_logger(), "[Init] Loaded GP_State_HC joint config");
            }
        } catch (const std::exception& e) {
            RCLCPP_WARN(get_logger(), "[Init] Failed to load yaml config: %s", e.what());
            RCLCPP_WARN(get_logger(), "[Init] Using default joint values");
            
            // 默认值 (来自 GP_State_HC)
            q_init_left_ = {0.8, 0.3, 0.0, -0.8, 0.0, 0.0, 0.0};
            q_init_right_ = {0.8, -0.3, 0.0, -0.8, 0.0, 0.0, 0.0};
        }
    }
    
    void printGroupInfo() {
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "──────────────────────────────────────────");
        RCLCPP_INFO(get_logger(), " Joint Model Groups Info");
        RCLCPP_INFO(get_logger(), "──────────────────────────────────────────");
        
        const auto* left_group = robot_model_->getJointModelGroup("left_arm");
        const auto* right_group = robot_model_->getJointModelGroup("right_arm");
        
        if (left_group) {
            RCLCPP_INFO(get_logger(), "left_arm joints: %u", left_group->getVariableCount());
            const auto& names = left_group->getVariableNames();
            for (size_t i = 0; i < names.size(); ++i) {
                RCLCPP_INFO(get_logger(), "  [%zu] %s", i, names[i].c_str());
            }
            RCLCPP_INFO(get_logger(), "left_arm links: %zu", left_group->getLinkModelNames().size());
            RCLCPP_INFO(get_logger(), "  End effector: %s", left_group->getLinkModelNames().back().c_str());
        }
        
        if (right_group) {
            RCLCPP_INFO(get_logger(), "right_arm joints: %u", right_group->getVariableCount());
            const auto& names = right_group->getVariableNames();
            for (size_t i = 0; i < names.size(); ++i) {
                RCLCPP_INFO(get_logger(), "  [%zu] %s", i, names[i].c_str());
            }
        }
    }
    
    void runDefaultTest() {
        // 默认测试: 左臂, torso_link, position[0.32, 0.15, 0.0], orientation[0,0,0,1]
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "╔══════════════════════════════════════════════════════════╗");
        RCLCPP_INFO(get_logger(), "║     Running Default Test                                 ║");
        RCLCPP_INFO(get_logger(), "╚══════════════════════════════════════════════════════════╝");
        
        runFullTest("right", 0.291, 0.031, 0.0, 0.0, -0.877, -0.481, 0.0);
    }
    
    void runFullTest(const std::string& arm, double x, double y, double z,
                     double qx, double qy, double qz, double qw) {
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  Testing %s arm IK", arm.c_str());
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        
        // ========================================
        // 输入参数
        // ========================================
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "【输入参数】");
        RCLCPP_INFO(get_logger(), "  Frame: torso_link");
        RCLCPP_INFO(get_logger(), "  Target Position: [%.4f, %.4f, %.4f] m", x, y, z);
        RCLCPP_INFO(get_logger(), "  Target Orientation (qxyzw): [%.4f, %.4f, %.4f, %.4f]", qx, qy, qz, qw);
        
        // 构建目标位姿
        geometry_msgs::msg::PoseStamped target_pose;
        target_pose.header.frame_id = "torso_link";
        target_pose.header.stamp = now();
        target_pose.pose.position.x = x;
        target_pose.pose.position.y = y;
        target_pose.pose.position.z = z;
        target_pose.pose.orientation.x = qx;
        target_pose.pose.orientation.y = qy;
        target_pose.pose.orientation.z = qz;
        target_pose.pose.orientation.w = qw;
        
        // 获取初始关节角
        std::vector<double> q_current = (arm == "left") ? q_init_left_ : q_init_right_;
        
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "【q_current (初始关节角，来自 g1_joint_config.yaml GP_State_HC)】");
        printJointsDetailed(q_current, arm);
        
        // 选择 IK 求解器
        IKKinematicFunctions* ik_solver = (arm == "left") ? ik_left_.get() : ik_right_.get();
        
        // ========================================
        // Step 1: ik_nullSpaceSeeding()
        // ========================================
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
        RCLCPP_INFO(get_logger(), "  Step 1: ik_nullSpaceSeeding()");
        RCLCPP_INFO(get_logger(), "  按照文档 A.1.1: 根据 target_pose 和臂角 ψ 生成种子");
        RCLCPP_INFO(get_logger(), "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
        
        IKSeedConfig config;
        config.num_seeds = 50;  // 增加到50个种子，更好地覆盖零空间
        config.psi_range = M_PI;
        
        RCLCPP_INFO(get_logger(), "  Config: num_seeds=%d, psi_range=[-π, π]", config.num_seeds);
        
        auto start_time = std::chrono::high_resolution_clock::now();
        auto seeds = ik_solver->ik_nullSpaceSeeding(q_current, target_pose, config);
        auto end_time = std::chrono::high_resolution_clock::now();
        
        double seed_time = std::chrono::duration<double, std::milli>(end_time - start_time).count();
        RCLCPP_INFO(get_logger(), "  执行时间: %.3f ms", seed_time);
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "【q_seedJoints[N] 输出】共 %zu 个种子:", seeds.size());
        
        for (size_t i = 0; i < seeds.size(); ++i) {
            double psi = -config.psi_range + (2.0 * config.psi_range * i) / (config.num_seeds - 1);
            std::stringstream ss;
            ss << "  Seed[" << i << "] (ψ=" << std::fixed << std::setprecision(2) << psi << " rad): [";
            for (size_t j = 0; j < seeds[i].size(); ++j) {
                ss << std::fixed << std::setprecision(4) << seeds[i][j];
                if (j < seeds[i].size() - 1) ss << ", ";
            }
            ss << "]";
            RCLCPP_INFO(get_logger(), "%s", ss.str().c_str());
        }
        
        // ========================================
        // Step 2: ik_solveJoints()
        // ========================================
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
        RCLCPP_INFO(get_logger(), "  Step 2: ik_solveJoints()");
        RCLCPP_INFO(get_logger(), "  按照文档 A.1.2: 调用 MoveIt setFromIK() 求解");
        RCLCPP_INFO(get_logger(), "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
        
        start_time = std::chrono::high_resolution_clock::now();
        auto solutions = ik_solver->ik_solveJoints(seeds, target_pose);
        end_time = std::chrono::high_resolution_clock::now();
        
        double solve_time = std::chrono::duration<double, std::milli>(end_time - start_time).count();
        
        int success_count = 0;
        for (const auto& sol : solutions) {
            if (sol.success) success_count++;
        }
        
        RCLCPP_INFO(get_logger(), "  执行时间: %.3f ms", solve_time);
        RCLCPP_INFO(get_logger(), "  成功率: %d / %zu (%.1f%%)", success_count, solutions.size(), 
            100.0 * success_count / solutions.size());
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "【q_sol[N] 输出】:");
        
        for (size_t i = 0; i < solutions.size(); ++i) {
            if (solutions[i].success) {
                std::stringstream ss;
                ss << "  q_sol[" << i << "]: ✓ [";
                for (size_t j = 0; j < solutions[i].positions.size(); ++j) {
                    ss << std::fixed << std::setprecision(4) << solutions[i].positions[j];
                    if (j < solutions[i].positions.size() - 1) ss << ", ";
                }
                ss << "]";
                RCLCPP_INFO(get_logger(), "%s", ss.str().c_str());
            } else {
                RCLCPP_INFO(get_logger(), "  q_sol[%zu]: ✗ FAILED (IK 无解)", i);
            }
        }
        
        // ========================================
        // Step 3: ik_jointCostFunction()
        // ========================================
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
        RCLCPP_INFO(get_logger(), "  Step 3: ik_jointCostFunction()");
        RCLCPP_INFO(get_logger(), "  按照文档 A.1.3: 计算代价函数");
        RCLCPP_INFO(get_logger(), "  C_total = λ1·C_displ + λ2·C_limit + λ3·C_manip + λ4·C_flip");
        RCLCPP_INFO(get_logger(), "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
        
        IKCostWeights weights;
        RCLCPP_INFO(get_logger(), "  Weights: λ_displ=%.1f, λ_limit=%.1f, λ_manip=%.1f, λ_flip=%.1f",
            weights.lambda_displ, weights.lambda_limit, weights.lambda_manip, weights.lambda_flip);
        RCLCPP_INFO(get_logger(), "  Joint weights: [%.1f, %.1f, %.1f, %.1f, %.1f, %.1f, %.1f]",
            weights.joint_weights[0], weights.joint_weights[1], weights.joint_weights[2],
            weights.joint_weights[3], weights.joint_weights[4], weights.joint_weights[5],
            weights.joint_weights[6]);
        
        start_time = std::chrono::high_resolution_clock::now();
        auto costs = ik_solver->ik_jointCostFunction(seeds, solutions, q_current, weights);
        end_time = std::chrono::high_resolution_clock::now();
        
        double cost_time = std::chrono::duration<double, std::milli>(end_time - start_time).count();
        RCLCPP_INFO(get_logger(), "  执行时间: %.3f ms", cost_time);
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "【每个解的 Cost 分量】:");
        RCLCPP_INFO(get_logger(), "  %-8s %-10s %-10s %-10s %-10s %-10s %-6s", 
            "Index", "C_displ", "C_limit", "C_manip", "C_flip", "C_total", "Valid");
        RCLCPP_INFO(get_logger(), "  ──────────────────────────────────────────────────────────────");
        
        for (size_t i = 0; i < costs.size(); ++i) {
            if (solutions[i].success) {
                RCLCPP_INFO(get_logger(), "  %-8zu %-10.4f %-10.4f %-10.4f %-10.4f %-10.4f %-6s",
                    i, costs[i].cost_displ, costs[i].cost_limit, 
                    costs[i].cost_manip, costs[i].cost_flip, costs[i].cost_total,
                    costs[i].is_valid ? "YES" : "NO");
            }
        }
        
        // ========================================
        // Step 4: selectOptimalSolution()
        // ========================================
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
        RCLCPP_INFO(get_logger(), "  Step 4: selectOptimalSolution()");
        RCLCPP_INFO(get_logger(), "  选择 is_valid=true 且 C_total 最小的解");
        RCLCPP_INFO(get_logger(), "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
        
        int best_idx = ik_solver->selectOptimalSolution(solutions, costs);
        
        if (best_idx >= 0) {
            RCLCPP_INFO(get_logger(), " ");
            RCLCPP_INFO(get_logger(), "【最优解】 Index = %d", best_idx);
            RCLCPP_INFO(get_logger(), " ");
            RCLCPP_INFO(get_logger(), " ");
            RCLCPP_INFO(get_logger(), "  最终 Cost 分量:");
            RCLCPP_INFO(get_logger(), "    C_displ (加权关节位移):  %.6f", costs[best_idx].cost_displ);
            RCLCPP_INFO(get_logger(), "    C_limit (关节限位):      %.6f", costs[best_idx].cost_limit);
            RCLCPP_INFO(get_logger(), "    C_manip (可操作度):      %.6f", costs[best_idx].cost_manip);
            RCLCPP_INFO(get_logger(), "    C_flip  (连续性):        %.6f", costs[best_idx].cost_flip);
            RCLCPP_INFO(get_logger(), "    ─────────────────────────────────");
            RCLCPP_INFO(get_logger(), "    C_total (总代价):        %.6f", costs[best_idx].cost_total);
            
            // ========================================
            // Step 5: FK 验证
            // ========================================
            RCLCPP_INFO(get_logger(), " ");
            RCLCPP_INFO(get_logger(), "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
            RCLCPP_INFO(get_logger(), "  Step 5: FK 验证 (验证 IK 解的准确性)");
            RCLCPP_INFO(get_logger(), "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
            
            std::string group_name = (arm == "left") ? "left_arm" : "right_arm";
            const auto* joint_group = robot_model_->getJointModelGroup(group_name);
            
            robot_state_->setJointGroupPositions(joint_group, solutions[best_idx].positions);
            robot_state_->update();
            
            // 查找末端 link
            std::string tip_link = joint_group->getLinkModelNames().back();
            
            // 获取全局坐标系下的 FK 结果
            const Eigen::Isometry3d& fk_global = robot_state_->getGlobalLinkTransform(tip_link);
            
            // 获取 torso_link 相对于全局坐标系的变换
            const Eigen::Isometry3d& torso_tf = robot_state_->getGlobalLinkTransform("torso_link");
            
            // 将 FK 结果转换到 torso_link 坐标系下
            Eigen::Isometry3d fk_in_torso = torso_tf.inverse() * fk_global;
            Eigen::Vector3d fk_pos = fk_in_torso.translation();
            Eigen::Quaterniond fk_quat(fk_in_torso.rotation());
            
            RCLCPP_INFO(get_logger(), " ");
            RCLCPP_INFO(get_logger(), "  FK 末端 Link: %s", tip_link.c_str());
            RCLCPP_INFO(get_logger(), "  FK Position (torso_link 坐标系): [%.6f, %.6f, %.6f] m", fk_pos.x(), fk_pos.y(), fk_pos.z());
            RCLCPP_INFO(get_logger(), "  FK Orientation: [%.6f, %.6f, %.6f, %.6f]", 
                fk_quat.x(), fk_quat.y(), fk_quat.z(), fk_quat.w());
            
            // 计算误差
            double pos_error = std::sqrt(
                std::pow(fk_pos.x() - x, 2) + 
                std::pow(fk_pos.y() - y, 2) + 
                std::pow(fk_pos.z() - z, 2)
            );
            
            // 姿态误差 (角度)
            Eigen::Quaterniond target_quat(qw, qx, qy, qz);
            double angle_error = fk_quat.angularDistance(target_quat) * 180.0 / M_PI;
            
            RCLCPP_INFO(get_logger(), " ");
            RCLCPP_INFO(get_logger(), "  【误差分析】");
            RCLCPP_INFO(get_logger(), "    Position Error:    %.6f m (%.3f mm)", pos_error, pos_error * 1000);
            RCLCPP_INFO(get_logger(), "    Orientation Error: %.3f deg", angle_error);
            
            if (pos_error < 0.001 && angle_error < 1.0) {
                RCLCPP_INFO(get_logger(), "    ✅ IK 解精度: EXCELLENT (pos < 1mm, angle < 1°)");
            } else if (pos_error < 0.005 && angle_error < 5.0) {
                RCLCPP_INFO(get_logger(), "    ✅ IK 解精度: GOOD (pos < 5mm, angle < 5°)");
            } else if (pos_error < 0.01) {
                RCLCPP_WARN(get_logger(), "    ⚠️ IK 解精度: MODERATE (pos < 10mm)");
            } else {
                RCLCPP_ERROR(get_logger(), "    ❌ IK 解精度: POOR (pos > 10mm)");
            }
        } else {
            RCLCPP_ERROR(get_logger(), " ");
            RCLCPP_ERROR(get_logger(), "【失败】没有找到有效的 IK 解!");
            RCLCPP_ERROR(get_logger(), "  可能原因:");
            RCLCPP_ERROR(get_logger(), "    1. 目标位置超出工作空间");
            RCLCPP_ERROR(get_logger(), "    2. 所有解都被 flip 检测淘汰");
            RCLCPP_ERROR(get_logger(), "    3. IK 求解器无法收敛");
        }
        
        // ========================================
        // 总结
        // ========================================
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  Summary");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  ik_nullSpaceSeeding(): %.3f ms (%zu seeds)", seed_time, seeds.size());
        RCLCPP_INFO(get_logger(), "  ik_solveJoints():      %.3f ms (%d/%zu success)", solve_time, success_count, solutions.size());
        RCLCPP_INFO(get_logger(), "  ik_jointCostFunction(): %.3f ms", cost_time);
        RCLCPP_INFO(get_logger(), "  ─────────────────────────────────────────────────────────");
        RCLCPP_INFO(get_logger(), "  Total time:           %.3f ms", seed_time + solve_time + cost_time);
        RCLCPP_INFO(get_logger(), "  Best solution:        %s", (best_idx >= 0) ? "FOUND" : "NOT FOUND");
        RCLCPP_INFO(get_logger(), " ");
    }
    
    void printJointsDetailed(const std::vector<double>& joints, const std::string& arm) {
        std::vector<std::string> joint_names;
        if (arm == "left") {
            joint_names = {"shoulder_pitch", "shoulder_roll", "shoulder_yaw", 
                          "elbow", "wrist_roll", "wrist_pitch", "wrist_yaw"};
        } else {
            joint_names = {"shoulder_pitch", "shoulder_roll", "shoulder_yaw", 
                          "elbow", "wrist_roll", "wrist_pitch", "wrist_yaw"};
        }
        
        for (size_t i = 0; i < joints.size() && i < joint_names.size(); ++i) {
            double deg = joints[i] * 180.0 / M_PI;
            RCLCPP_INFO(get_logger(), "    [%zu] %-16s: %8.4f rad (%7.2f°)", 
                i, joint_names[i].c_str(), joints[i], deg);
        }
    }
    
    bool isValid() const { return robot_model_ != nullptr; }

private:
    std::shared_ptr<robot_model_loader::RobotModelLoader> robot_model_loader_;
    moveit::core::RobotModelConstPtr robot_model_;
    moveit::core::RobotStatePtr robot_state_;
    
    std::unique_ptr<IKKinematicFunctions> ik_left_;
    std::unique_ptr<IKKinematicFunctions> ik_right_;
    
    std::vector<double> q_init_left_;
    std::vector<double> q_init_right_;
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    
    auto tester = std::make_shared<IKTester>();
    
    // 初始化 (需要在 shared_from_this 可用后)
    if (!tester->initialize()) {
        rclcpp::shutdown();
        return 1;
    }
    
    // 运行默认测试
    tester->runDefaultTest();
    
    // 可选: 交互模式
    std::cout << "\n";
    std::cout << "════════════════════════════════════════════════════════════\n";
    std::cout << "  Interactive Mode\n";
    std::cout << "════════════════════════════════════════════════════════════\n";
    std::cout << "  Input format: <arm> <x> <y> <z> [qx qy qz qw]\n";
    std::cout << "  Examples:\n";
    std::cout << "    left 0.32 0.15 0.015\n";
    std::cout << "    right 0.32 -0.15 0.015\n";
    std::cout << "    left 0.30 0.20 0.10 0 0.707 0 0.707\n";
    std::cout << "  Commands: q/quit/exit to exit, h/help for help\n";
    std::cout << "════════════════════════════════════════════════════════════\n";
    
    std::string line;
    while (rclcpp::ok()) {
        std::cout << "\nInput [arm x y z]: ";
        std::cout.flush();
        
        if (!std::getline(std::cin, line)) {
            break;
        }
        
        // 去除首尾空白
        size_t start = line.find_first_not_of(" \t");
        size_t end = line.find_last_not_of(" \t");
        if (start == std::string::npos) continue;
        line = line.substr(start, end - start + 1);
        
        if (line == "q" || line == "quit" || line == "exit") {
            std::cout << "Exiting...\n";
            break;
        }
        
        if (line == "h" || line == "help") {
            std::cout << "  Input: <arm> <x> <y> <z> [qx qy qz qw]\n";
            std::cout << "  arm: left or right\n";
            std::cout << "  x,y,z: target position in torso_link frame (meters)\n";
            std::cout << "  qx,qy,qz,qw: target orientation (default: 0 0 0 1)\n";
            continue;
        }
        
        if (line == "default" || line == "d") {
            tester->runDefaultTest();
            continue;
        }
        
        // 解析输入
        std::istringstream iss(line);
        std::string arm;
        double x, y, z;
        double qx = 0.0, qy = 0.0, qz = 0.0, qw = 1.0;
        
        if (!(iss >> arm >> x >> y >> z)) {
            std::cerr << "Invalid input! Use: <arm> <x> <y> <z> [qx qy qz qw]\n";
            continue;
        }
        
        iss >> qx >> qy >> qz >> qw;
        
        if (arm != "left" && arm != "right" && arm != "l" && arm != "r") {
            std::cerr << "Invalid arm! Use 'left' or 'right'\n";
            continue;
        }
        if (arm == "l") arm = "left";
        if (arm == "r") arm = "right";
        
        tester->runFullTest(arm, x, y, z, qx, qy, qz, qw);
    }
    
    rclcpp::shutdown();
    return 0;
}
