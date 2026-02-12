/**
 * @file test_planmotion_init.cpp
 * @brief PlanMotion INIT 阶段测试节点
 * 
 * 功能:
 * 1. 构建 PlanMotion.Goal (INIT 阶段) 格式的数据
 * 2. 调用 GraspModule.init() 和 PlaceModule.init()
 * 3. 验证 IK 求解 + Quick Planning 功能
 * 4. 输出 ObjectIKSorted[] 和 PlanMsg[] 结果
 * 
 * 测试数据:
 *   arm: "right"
 *   grasp_target: (0.291, 0.031, 0.0), orientation: (0.0, -0.877, -0.481, 0.0)
 *   grasp_offset: 在 grasp_target 基础上 Z + 0.08m
 *   place_target: (0.35, -0.15, 0.05), orientation: (0, 0, 0, 1)
 *   place_offset: 在 place_target 基础上 Z + 0.08m
 * 
 * 用法:
 *   # 首先启动 MoveIt (使用 g1_startup)
 *   ros2 launch g1_startup g1_startup.launch.py use_executor:=false use_controlros:=false
 *   
 *   # 然后运行测试 (通过 launch 文件)
 *   ros2 launch g1_motion test_planmotion_init.launch.py
 * 
 * 对应文档:
 *   - 数据流-Task与Executor接口.md: Stage 1 INIT 阶段
 *   - 文档 C.1 graspModule.init()
 *   - 文档 C.2 placeModule.init()
 * 
 * @date 2026-02-03
 */

#include <rclcpp/rclcpp.hpp>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <fstream>
#include <thread>

// ROS Messages
#include <sensor_msgs/msg/joint_state.hpp>

// MoveIt
#include <moveit/robot_model_loader/robot_model_loader.h>
#include <moveit/robot_state/robot_state.h>
#include <moveit/planning_scene/planning_scene.h>
#include <moveit/move_group_interface/move_group_interface.h>

// G1 Interfaces
#include <g1_interfaces/msg/plan_target.hpp>
#include <g1_interfaces/msg/action_info.hpp>
#include <g1_interfaces/msg/action_comp.hpp>
#include <g1_interfaces/msg/object_info.hpp>
#include <g1_interfaces/msg/object_ik_sorted.hpp>
#include <g1_interfaces/msg/plan_msg.hpp>

// Executor Modules
#include "g1_motion/executor/grasp_module.hpp"
#include "g1_motion/executor/place_module.hpp"
#include "g1_motion/executor/trajectory_holders.hpp"
#include "g1_motion/executor/ik_kinematic_functions.hpp"

#include <ament_index_cpp/get_package_share_directory.hpp>
#include <yaml-cpp/yaml.h>
#include <tf2_eigen/tf2_eigen.hpp>

using namespace g1_motion::executor;

/**
 * @brief 测试点结构
 */
struct TestPoint {
    std::string name;
    double x, y, z;
    double qx, qy, qz, qw;
};

/**
 * @class PlanMotionInitTester
 * @brief PlanMotion INIT 阶段测试类
 */
class PlanMotionInitTester : public rclcpp::Node {
public:
    PlanMotionInitTester() : Node("planmotion_init_tester") {
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "╔══════════════════════════════════════════════════════════╗");
        RCLCPP_INFO(get_logger(), "║     PlanMotion INIT Stage Tester                         ║");
        RCLCPP_INFO(get_logger(), "║     验证 GraspModule.init() + PlaceModule.init()         ║");
        RCLCPP_INFO(get_logger(), "║     Quick Planning 功能测试                              ║");
        RCLCPP_INFO(get_logger(), "╚══════════════════════════════════════════════════════════╝");
        RCLCPP_INFO(get_logger(), " ");
    }
    
    bool initialize() {
        // 1. 加载机器人模型
        RCLCPP_INFO(get_logger(), "[Init] Loading robot model...");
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
        
        // 4. 初始化 joint_states 发布器 (模拟机器人关节状态)
        setupJointStatePublisher();
        
        // 5. 初始化 TrajectoryHolderManager
        holder_manager_ = std::make_unique<TrajectoryHolderManager>();
        RCLCPP_INFO(get_logger(), "[Init] TrajectoryHolderManager initialized");
        
        
        // 6. 初始化 GraspModule 和 PlaceModule (传入 ActiveContext)
        grasp_module_ = std::make_unique<GraspModule>(shared_from_this(), *holder_manager_);
        place_module_ = std::make_unique<PlaceModule>(shared_from_this(), *holder_manager_);
        RCLCPP_INFO(get_logger(), "[Init] GraspModule and PlaceModule initialized");
        
        return true;
    }
    
    /**
     * @brief 设置 joint_states 发布器
     * 
     * 测试模式: 总是发布 joint_states，使用 yaml 加载的 q_current 作为初始状态
     * 这样 MoveIt 的 getCurrentState() 才能正常工作
     * 
     * 注意: g1_startup 不发布 joint_states (只有 controlros 连接真机时才会发布)
     */
    void setupJointStatePublisher() {
        RCLCPP_INFO(get_logger(), "[Init] Starting joint_states publisher for testing...");
        
        // 创建发布器
        joint_state_pub_ = this->create_publisher<sensor_msgs::msg::JointState>("joint_states", 10);
        
        // 初始化 joint_state 消息 (使用 yaml 加载的 q_current)
        initJointStateMessage();
        
        // 创建定时器，100Hz 发布
        joint_state_timer_ = this->create_wall_timer(
            std::chrono::milliseconds(10),
            [this]() {
                joint_state_msg_.header.stamp = this->now();
                joint_state_pub_->publish(joint_state_msg_);
            }
        );
        
        RCLCPP_INFO(get_logger(), "[Init] Joint state publisher started (100Hz)");
        
        // 等待一小段时间让 MoveIt 接收到 joint_states
        rclcpp::sleep_for(std::chrono::milliseconds(500));
    }
    
    /**
     * @brief 初始化 joint_state 消息
     * 
     * 使用 yaml 加载的 q_current_left_ 和 q_current_right_ 作为手臂关节角度
     * 腿部和腰部使用默认站立姿态值
     * 
     * 注意: 必须在 loadJointConfigFromYaml() 之后调用
     */
    void initJointStateMessage() {
        // 关节名称 (按照 URDF 顺序)
        joint_state_msg_.name = {
            // Left leg (0-5)
            "left_hip_pitch_joint", "left_hip_roll_joint", "left_hip_yaw_joint",
            "left_knee_joint", "left_ankle_pitch_joint", "left_ankle_roll_joint",
            // Right leg (6-11)
            "right_hip_pitch_joint", "right_hip_roll_joint", "right_hip_yaw_joint",
            "right_knee_joint", "right_ankle_pitch_joint", "right_ankle_roll_joint",
            // Waist (12-14)
            "waist_yaw_joint", "waist_roll_joint", "waist_pitch_joint",
            // Left arm (15-21)
            "left_shoulder_pitch_joint", "left_shoulder_roll_joint", "left_shoulder_yaw_joint",
            "left_elbow_joint", "left_wrist_roll_joint", "left_wrist_pitch_joint", "left_wrist_yaw_joint",
            // Right arm (22-28)
            "right_shoulder_pitch_joint", "right_shoulder_roll_joint", "right_shoulder_yaw_joint",
            "right_elbow_joint", "right_wrist_roll_joint", "right_wrist_pitch_joint", "right_wrist_yaw_joint"
        };
        
        // 使用 yaml 加载的 q_current 作为手臂关节角度
        // 腿部和腰部使用默认值 (站立姿态)
        joint_state_msg_.position = {
            // Left leg (站立姿态)
            -0.2645, 0.0, 0.0, 0.475, -0.22, -0.02,
            // Right leg
            -0.2645, 0.0, 0.0, 0.475, -0.22, -0.02,
            // Waist
            0.0, 0.0, 0.0,
            // Left arm (从 yaml 加载的 q_current_left_)
            q_current_left_[0], q_current_left_[1], q_current_left_[2],
            q_current_left_[3], q_current_left_[4], q_current_left_[5], q_current_left_[6],
            // Right arm (从 yaml 加载的 q_current_right_)
            q_current_right_[0], q_current_right_[1], q_current_right_[2],
            q_current_right_[3], q_current_right_[4], q_current_right_[5], q_current_right_[6]
        };
        
        // 速度和力矩设置为0
        joint_state_msg_.velocity.resize(joint_state_msg_.name.size(), 0.0);
        joint_state_msg_.effort.resize(joint_state_msg_.name.size(), 0.0);
        
        RCLCPP_INFO(get_logger(), "[Init] Joint state message initialized with yaml q_current:");
        RCLCPP_INFO(get_logger(), "[Init]   Left arm: [%.3f, %.3f, %.3f, %.3f, %.3f, %.3f, %.3f]",
                   q_current_left_[0], q_current_left_[1], q_current_left_[2],
                   q_current_left_[3], q_current_left_[4], q_current_left_[5], q_current_left_[6]);
        RCLCPP_INFO(get_logger(), "[Init]   Right arm: [%.3f, %.3f, %.3f, %.3f, %.3f, %.3f, %.3f]",
                   q_current_right_[0], q_current_right_[1], q_current_right_[2],
                   q_current_right_[3], q_current_right_[4], q_current_right_[5], q_current_right_[6]);
    }
    
    void loadJointConfigFromYaml() {
        try {
            std::string pkg_path = ament_index_cpp::get_package_share_directory("g1_motion");
            std::string yaml_path = pkg_path + "/config/g1_joint_config.yaml";
            
            RCLCPP_INFO(get_logger(), "[Init] Loading joint config from: %s", yaml_path.c_str());
            
            YAML::Node config = YAML::LoadFile(yaml_path);
            
            // 加载 pre_grasp_mode 作为初始关节角
            // yaml 结构: pre_grasp_mode.joints.motor_X_xxx
            if (config["pre_grasp_mode"] && config["pre_grasp_mode"]["joints"]) {
                auto joints = config["pre_grasp_mode"]["joints"];
                
                // Left arm: motor_15 to motor_21 (shoulder_pitch, shoulder_roll, shoulder_yaw, elbow, wrist_roll, wrist_pitch, wrist_yaw)
                q_current_left_.clear();
                q_current_left_.push_back(joints["motor_15_left_shoulder_pitch"].as<double>(0.6));
                q_current_left_.push_back(joints["motor_16_left_shoulder_roll"].as<double>(0.1));
                q_current_left_.push_back(joints["motor_17_left_shoulder_yaw"].as<double>(0.0));
                q_current_left_.push_back(joints["motor_18_left_elbow"].as<double>(-0.7));
                q_current_left_.push_back(joints["motor_19_left_wrist_roll"].as<double>(0.0));
                q_current_left_.push_back(joints["motor_20_left_wrist_pitch"].as<double>(0.0));
                q_current_left_.push_back(joints["motor_21_left_wrist_yaw"].as<double>(0.0));
                
                // Right arm: motor_22 to motor_28
                q_current_right_.clear();
                q_current_right_.push_back(joints["motor_22_right_shoulder_pitch"].as<double>(0.6));
                q_current_right_.push_back(joints["motor_23_right_shoulder_roll"].as<double>(-0.1));
                q_current_right_.push_back(joints["motor_24_right_shoulder_yaw"].as<double>(0.0));
                q_current_right_.push_back(joints["motor_25_right_elbow"].as<double>(-0.7));
                q_current_right_.push_back(joints["motor_26_right_wrist_roll"].as<double>(0.0));
                q_current_right_.push_back(joints["motor_27_right_wrist_pitch"].as<double>(0.0));
                q_current_right_.push_back(joints["motor_28_right_wrist_yaw"].as<double>(0.0));
                
                RCLCPP_INFO(get_logger(), "[Init] Loaded pre_grasp_mode joint angles");
                RCLCPP_INFO(get_logger(), "[Init] Left arm: [%.3f, %.3f, %.3f, %.3f, %.3f, %.3f, %.3f]",
                           q_current_left_[0], q_current_left_[1], q_current_left_[2], q_current_left_[3],
                           q_current_left_[4], q_current_left_[5], q_current_left_[6]);
                RCLCPP_INFO(get_logger(), "[Init] Right arm: [%.3f, %.3f, %.3f, %.3f, %.3f, %.3f, %.3f]",
                           q_current_right_[0], q_current_right_[1], q_current_right_[2], q_current_right_[3],
                           q_current_right_[4], q_current_right_[5], q_current_right_[6]);
            } else {
                throw std::runtime_error("pre_grasp_mode.joints not found in yaml");
            }
        } catch (const std::exception& e) {
            RCLCPP_WARN(get_logger(), "[Init] Failed to load yaml: %s, using defaults", e.what());
            // 使用默认值
            q_current_left_ = {0.6, 0.1, 0.0, -0.7, 0.0, 0.0, 0.0};
            q_current_right_ = {0.6, -0.1, 0.0, -0.7, 0.0, 0.0, 0.0};
        }
    }
    
    /**
     * @brief 运行完整的 Executor 层测试
     * 
     * 测试流程:
     * 1. 构建多个 grasp 和 place 点的 plan_target[]
     * 2. 调用 init() 阶段 (GraspModule + PlaceModule)
     * 3. (TODO) 调用 evaluate() 阶段
     * 4. (TODO) 模拟 executionMotion 流程
     * 
     * 测试数据:
     *   Grasp Points:
     *     - workzone_right: (0.291, 0.031, 0.0)   - 当前测试点
     *     - workzone_left:  (0.291, -0.031, 0.0)  - 镜像 Y
     *     - workzone_shared: (0.291, -0.07, 0.0)  - 共享区域 (Y=-0.07)
     *   Place Points:
     *     - workzone_right: (0.25, -0.20, 0.05)   - 当前测试点
     *     - workzone_left:  (0.25, 0.20, 0.05)    - 镜像 Y
     */
    void runDefaultTest() {
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "╔══════════════════════════════════════════════════════════╗");
        RCLCPP_INFO(get_logger(), "║     Running Full Executor Layer Test                     ║");
        RCLCPP_INFO(get_logger(), "║     init() + evaluate() + executionMotion                ║");
        RCLCPP_INFO(get_logger(), "╚══════════════════════════════════════════════════════════╝");
        RCLCPP_INFO(get_logger(), " ");
        
        // 3 个 Grasp 点 (带手臂选择)
        // 规则: Y < 0 用 RIGHT, Y > 0 用 LEFT
        // 格式: {name, x, y, z, qx, qy, qz, qw, arm}
        struct TestPointWithArm {
            std::string name;
            double x, y, z;
            double qx, qy, qz, qw;
            std::string arm;  // "RIGHT" or "LEFT"
        };
        
        std::vector<TestPointWithArm> grasp_points = {
            {"workzone_right",  0.291, -0.031, 0.0, 0.0, -0.877, -0.481, 0.0, "RIGHT"},  // Y<0 用 RIGHT
            {"workzone_left",   0.291,  0.031, 0.0, 0.0, -0.877, -0.481, 0.0, "LEFT"},   // Y>0 用 LEFT
            {"workzone_shared", 0.291, -0.07,  0.0, 0.0, -0.877, -0.481, 0.0, "RIGHT"},  // Y<0 用 RIGHT
        };
        
        // 2 个 Place 点 (带手臂选择)
        std::vector<TestPointWithArm> place_points = {
            {"workzone_right", 0.32, -0.20, 0.05, -0.707, 0.707, 0.0, 0.0, "RIGHT"},  // Y<0 用 RIGHT
            {"workzone_left",  0.32,  0.20, 0.05, -0.707, 0.707, 0.0, 0.0, "LEFT"},   // Y>0 用 LEFT
        };
        
        // 测试配置
        double h_offset = 0.08;
        int32_t base_object_id = 1;
        
        RCLCPP_INFO(get_logger(), "【测试配置】");
        RCLCPP_INFO(get_logger(), "  h_offset: %.3f m", h_offset);
        RCLCPP_INFO(get_logger(), "  规则: Grasp 和 Place 必须使用同一只手臂才能组成有效测试");
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "【Grasp 测试点】 共 %zu 个", grasp_points.size());
        for (size_t i = 0; i < grasp_points.size(); ++i) {
            const auto& pt = grasp_points[i];
            RCLCPP_INFO(get_logger(), "  [%zu] %s: (%.3f, %.3f, %.3f), quat(%.3f, %.3f, %.3f, %.3f), arm=%s",
                       i, pt.name.c_str(), pt.x, pt.y, pt.z, pt.qx, pt.qy, pt.qz, pt.qw, pt.arm.c_str());
        }
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "【Place 测试点】 共 %zu 个", place_points.size());
        for (size_t i = 0; i < place_points.size(); ++i) {
            const auto& pt = place_points[i];
            RCLCPP_INFO(get_logger(), "  [%zu] %s: (%.3f, %.3f, %.3f), quat(%.3f, %.3f, %.3f, %.3f), arm=%s",
                       i, pt.name.c_str(), pt.x, pt.y, pt.z, pt.qx, pt.qy, pt.qz, pt.qw, pt.arm.c_str());
        }
        RCLCPP_INFO(get_logger(), " ");
        
        // 先收集有效测试组合 (grasp 和 place 手臂相同)
        struct TestCombo {
            TestPointWithArm grasp;
            TestPointWithArm place;
            std::string arm;
        };
        std::vector<TestCombo> valid_combos;
        for (const auto& grasp_pt : grasp_points) {
            for (const auto& place_pt : place_points) {
                if (grasp_pt.arm == place_pt.arm) {
                    valid_combos.push_back({grasp_pt, place_pt, grasp_pt.arm});
                }
            }
        }
        
        // 总测试计数
        size_t total_tests = valid_combos.size();
        size_t success_count = 0;
        size_t fail_count = 0;
        
        RCLCPP_INFO(get_logger(), "【有效测试组合】共 %zu 个 (排除了 grasp/place 手臂不匹配的组合)", total_tests);
        for (size_t i = 0; i < valid_combos.size(); ++i) {
            RCLCPP_INFO(get_logger(), "  [%zu] Grasp@%s(%s) → Place@%s(%s) => arm=%s", 
                       i+1,
                       valid_combos[i].grasp.name.c_str(), valid_combos[i].grasp.arm.c_str(),
                       valid_combos[i].place.name.c_str(), valid_combos[i].place.arm.c_str(),
                       valid_combos[i].arm.c_str());
        }
        RCLCPP_INFO(get_logger(), " ");
        
        // 在所有测试开始前清空一次 TrajHolder（而不是每个测试都清空）
        holder_manager_->clearAll();
        
        // ========== 遍历有效组合 ==========
        int test_idx = 0;
        for (const auto& combo : valid_combos) {
            test_idx++;
            
            RCLCPP_INFO(get_logger(), " ");
            RCLCPP_INFO(get_logger(), "┌──────────────────────────────────────────────────────────┐");
            RCLCPP_INFO(get_logger(), "│ Test %d/%zu: Grasp@%s → Place@%s [arm=%s]", 
                       test_idx, total_tests, combo.grasp.name.c_str(), combo.place.name.c_str(), combo.arm.c_str());
            RCLCPP_INFO(get_logger(), "└──────────────────────────────────────────────────────────┘");
            
            // 注意：不再清空 TrajHolder，保留所有测试的数据
            
            // 转换为 TestPoint (去掉 arm 字段，arm 单独传递)
            TestPoint grasp_pt = {combo.grasp.name, combo.grasp.x, combo.grasp.y, combo.grasp.z,
                                  combo.grasp.qx, combo.grasp.qy, combo.grasp.qz, combo.grasp.qw};
            TestPoint place_pt = {combo.place.name, combo.place.x, combo.place.y, combo.place.z,
                                  combo.place.qx, combo.place.qy, combo.place.qz, combo.place.qw};
            
            // 运行单个组合测试
            bool success = runSingleTest(
                combo.arm, h_offset, base_object_id + test_idx,
                grasp_pt, place_pt
            );
            
            if (success) {
                success_count++;
                RCLCPP_INFO(get_logger(), "  ✅ Test %d PASSED", test_idx);
            } else {
                fail_count++;
                RCLCPP_ERROR(get_logger(), "  ❌ Test %d FAILED", test_idx);
            }
        }
        
        // ========== 总结 ==========
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "【最终测试结果】");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  Total Tests: %zu", total_tests);
        RCLCPP_INFO(get_logger(), "  Passed: %zu", success_count);
        RCLCPP_INFO(get_logger(), "  Failed: %zu", fail_count);
        RCLCPP_INFO(get_logger(), "  ─────────────────────────────────────────────────────────");
        
        if (fail_count == 0) {
            RCLCPP_INFO(get_logger(), "  ✅ All tests PASSED!");
        } else {
            RCLCPP_ERROR(get_logger(), "  ❌ Some tests FAILED!");
        }
        RCLCPP_INFO(get_logger(), " ");
        
        // ========== 输出 CSV 文件 ==========
        exportTrajectoriesCSV();
        exportIKSolutionsCSV();
        
        // ========== 清理资源，防止段错误 ==========
        cleanup();
    }
    
    /**
     * @brief 导出轨迹数据到 CSV
     */
    void exportTrajectoriesCSV() {
        std::string output_dir = "/home/ntu/g1ws/unitree_ros2/g1duarm/src/output";
        std::string filename = output_dir + "/trajectories.csv";
        
        std::ofstream file(filename);
        if (!file.is_open()) {
            RCLCPP_ERROR(get_logger(), "Failed to open file: %s", filename.c_str());
            return;
        }
        
        // CSV Header
        file << "traj_id,holder_type,action_type,arm,stage,planner,";
        file << "plan_time_ms,num_points,duration_sec,";
        file << "q_start_0,q_start_1,q_start_2,q_start_3,q_start_4,q_start_5,q_start_6,";
        file << "q_end_0,q_end_1,q_end_2,q_end_3,q_end_4,q_end_5,q_end_6\n";
        
        // linearTrajHolder
        const auto& linear_entries = holder_manager_->linearTrajHolder().getAllEntries();
        for (const auto& [traj_id, entry] : linear_entries) {
            file << traj_id << ",";
            file << "linear,";
            file << entry.info.action_comp.type << ",";
            file << entry.info.action_comp.arm << ",";
            file << entry.info.action_comp.stage << ",";
            file << entry.comp.traj_planner << ",";
            file << (entry.comp.plan_time * 1000) << ",";
            file << entry.data.points.size() << ",";
            file << (entry.data.points.empty() ? 0.0 : 
                    (entry.data.points.back().time_from_start.sec + 
                     entry.data.points.back().time_from_start.nanosec * 1e-9)) << ",";
            
            // q_start
            for (size_t i = 0; i < 7; ++i) {
                if (i < entry.data.q_traj_start.size()) {
                    file << entry.data.q_traj_start[i];
                } else {
                    file << "0.0";
                }
                file << ",";
            }
            
            // q_end
            for (size_t i = 0; i < 7; ++i) {
                if (i < entry.data.q_traj_end.size()) {
                    file << entry.data.q_traj_end[i];
                } else {
                    file << "0.0";
                }
                if (i < 6) file << ",";
            }
            file << "\n";
        }
        
        // initTempTrajHolder
        const auto& temp_entries = holder_manager_->initTempTrajHolder().getAllEntries();
        for (const auto& [traj_id, entry] : temp_entries) {
            file << traj_id << ",";
            file << "temp,";
            file << entry.info.action_comp.type << ",";
            file << entry.info.action_comp.arm << ",";
            file << entry.info.action_comp.stage << ",";
            file << entry.comp.traj_planner << ",";
            file << (entry.comp.plan_time * 1000) << ",";
            file << entry.data.points.size() << ",";
            file << (entry.data.points.empty() ? 0.0 : 
                    (entry.data.points.back().time_from_start.sec + 
                     entry.data.points.back().time_from_start.nanosec * 1e-9)) << ",";
            
            // q_start
            for (size_t i = 0; i < 7; ++i) {
                if (i < entry.data.q_traj_start.size()) {
                    file << entry.data.q_traj_start[i];
                } else {
                    file << "0.0";
                }
                file << ",";
            }
            
            // q_end
            for (size_t i = 0; i < 7; ++i) {
                if (i < entry.data.q_traj_end.size()) {
                    file << entry.data.q_traj_end[i];
                } else {
                    file << "0.0";
                }
                if (i < 6) file << ",";
            }
            file << "\n";
        }
        
        // freeTrajHolder (evaluate 阶段的 FREE_SPACE 轨迹)
        const auto& free_entries = holder_manager_->freeTrajHolder().getAllEntries();
        for (const auto& [traj_id, entry] : free_entries) {
            file << traj_id << ",";
            file << "free,";
            file << entry.info.action_comp.type << ",";
            file << entry.info.action_comp.arm << ",";
            file << entry.info.action_comp.stage << ",";
            file << entry.comp.traj_planner << ",";
            file << (entry.comp.plan_time * 1000) << ",";
            file << entry.data.points.size() << ",";
            file << (entry.data.points.empty() ? 0.0 : 
                    (entry.data.points.back().time_from_start.sec + 
                     entry.data.points.back().time_from_start.nanosec * 1e-9)) << ",";
            
            // q_start
            for (size_t i = 0; i < 7; ++i) {
                if (i < entry.data.q_traj_start.size()) {
                    file << entry.data.q_traj_start[i];
                } else {
                    file << "0.0";
                }
                file << ",";
            }
            
            // q_end
            for (size_t i = 0; i < 7; ++i) {
                if (i < entry.data.q_traj_end.size()) {
                    file << entry.data.q_traj_end[i];
                } else {
                    file << "0.0";
                }
                if (i < 6) file << ",";
            }
            file << "\n";
        }
        
        file.close();
        RCLCPP_INFO(get_logger(), "【CSV 输出】Trajectories saved to: %s (linear: %zu, temp: %zu, free: %zu)", 
                    filename.c_str(), linear_entries.size(), temp_entries.size(), free_entries.size());
    }
    
    /**
     * @brief 导出 IK 解到 CSV
     */
    void exportIKSolutionsCSV() {
        std::string output_dir = "/home/ntu/g1ws/unitree_ros2/g1duarm/src/output";
        std::string filename = output_dir + "/ik_solutions.csv";
        
        std::ofstream file(filename);
        if (!file.is_open()) {
            RCLCPP_ERROR(get_logger(), "Failed to open file: %s", filename.c_str());
            return;
        }
        
        // CSV Header
        file << "stage_id,op_id,object_id,action_type,pose_type,pose_variant,";
        file << "q0,q1,q2,q3,q4,q5,q6\n";
        
        // 从 ikJointsHolder 获取 stage 1 的所有 IK 解
        const auto ik_entries = holder_manager_->ikJointsHolder().getByStage(1);
        
        for (const auto& entry : ik_entries) {
            file << entry.action_info.stage_id << ",";
            file << entry.action_info.op_id << ",";
            file << entry.object_info.object_id << ",";
            file << entry.action_comp.type << ",";
            file << entry.pose_type << ",";
            file << entry.pose_variant << ",";
            
            // Joint positions
            for (size_t i = 0; i < 7; ++i) {
                if (i < entry.data.positions.size()) {
                    file << entry.data.positions[i];
                } else {
                    file << "0.0";
                }
                if (i < 6) file << ",";
            }
            file << "\n";
        }
        
        file.close();
        RCLCPP_INFO(get_logger(), "【CSV 输出】IK solutions saved to: %s", filename.c_str());
    }
    
    /**
     * @brief 清理资源，在测试结束时调用
     */
    void cleanup() {
        RCLCPP_INFO(get_logger(), "【清理资源】");
        
        // 1. 清空所有 TrajHolder
        if (holder_manager_) {
            holder_manager_->clearAll();
        }
        
        // 2. 重置 shared_ptr (让析构顺序可控)
        holder_manager_.reset();
        robot_state_.reset();
        robot_model_.reset();
        robot_model_loader_.reset();
        
        RCLCPP_INFO(get_logger(), "  ✅ 资源清理完成");
    }
    
    /**
     * @brief 运行单个 grasp-place 组合测试
     */
    bool runSingleTest(
        const std::string& arm,
        double h_offset,
        int32_t object_id,
        const TestPoint& grasp_pt,
        const TestPoint& place_pt
    ) {
        std::string object_name = "test_object";
        std::string object_type = "cube";
        
        // 提取坐标
        double grasp_x = grasp_pt.x, grasp_y = grasp_pt.y, grasp_z = grasp_pt.z;
        double grasp_qx = grasp_pt.qx, grasp_qy = grasp_pt.qy, grasp_qz = grasp_pt.qz, grasp_qw = grasp_pt.qw;
        double place_x = place_pt.x, place_y = place_pt.y, place_z = place_pt.z;
        double place_qx = place_pt.qx, place_qy = place_pt.qy, place_qz = place_pt.qz, place_qw = place_pt.qw;
        
        RCLCPP_INFO(get_logger(), "【测试参数】");
        RCLCPP_INFO(get_logger(), "  Arm: %s", arm.c_str());
        RCLCPP_INFO(get_logger(), "  Object ID: %d, Name: %s, Type: %s", object_id, object_name.c_str(), object_type.c_str());
        RCLCPP_INFO(get_logger(), "  Grasp Target: [%.3f, %.3f, %.3f], Quat: [%.4f, %.4f, %.4f, %.4f]",
                   grasp_x, grasp_y, grasp_z, grasp_qx, grasp_qy, grasp_qz, grasp_qw);
        RCLCPP_INFO(get_logger(), "  Grasp Offset: Z + %.3f m", h_offset);
        RCLCPP_INFO(get_logger(), "  Place Target: [%.3f, %.3f, %.3f], Quat: [%.4f, %.4f, %.4f, %.4f]",
                   place_x, place_y, place_z, place_qx, place_qy, place_qz, place_qw);
        RCLCPP_INFO(get_logger(), "  Place Offset: Z + %.3f m", h_offset);
        RCLCPP_INFO(get_logger(), " ");
        
        // ========== 构建 ActionInfo ==========
        g1_interfaces::msg::ActionInfo action_info;
        action_info.scene_id = 1;
        action_info.stage_id = 1;  // Stage 1 INIT
        action_info.op_id = 1;
        
        // ========== 构建 ActionComp ==========
        g1_interfaces::msg::ActionComp action_comp;
        action_comp.type = "BOTH";    // GRASP + PLACE
        action_comp.stage = "init";   // INIT 阶段
        action_comp.arm = arm;
        
        // ========== 构建 PlanTarget[] (4 Blocks) ==========
        std::vector<g1_interfaces::msg::PlanTarget> plan_targets;
        
        // Helper: 构建 ObjectInfo
        auto makeObjectInfo = [&]() -> g1_interfaces::msg::ObjectInfo {
            g1_interfaces::msg::ObjectInfo info;
            info.object_id = object_id;
            info.object_class.name = object_name;
            info.object_class.type = object_type;
            return info;
        };
        
        // Helper: 构建 PoseStamped
        auto makePoseStamped = [](double x, double y, double z, 
                                  double qx, double qy, double qz, double qw) 
            -> geometry_msgs::msg::PoseStamped {
            geometry_msgs::msg::PoseStamped pose;
            pose.header.frame_id = "torso_link";
            pose.pose.position.x = x;
            pose.pose.position.y = y;
            pose.pose.position.z = z;
            pose.pose.orientation.x = qx;
            pose.pose.orientation.y = qy;
            pose.pose.orientation.z = qz;
            pose.pose.orientation.w = qw;
            return pose;
        };
        
        // ========== Block 1: Grasp Target Poses ==========
        RCLCPP_INFO(get_logger(), "Building Block 1: Grasp Target Poses");
        
        // Grasp Target - Original
        g1_interfaces::msg::PlanTarget grasp_target_orig;
        grasp_target_orig.object_info = makeObjectInfo();
        grasp_target_orig.object_pose = makePoseStamped(grasp_x, grasp_y, grasp_z, grasp_qx, grasp_qy, grasp_qz, grasp_qw);
        grasp_target_orig.pose_type = "target";
        grasp_target_orig.action_type = "grasp";
        grasp_target_orig.pose_variant = "original";
        grasp_target_orig.arm = arm;
        grasp_target_orig.h_offset_enable = false;
        grasp_target_orig.h_offset_distance = 0.0;
        plan_targets.push_back(grasp_target_orig);
        
        // Grasp Target - Symmetric (绕 Z 轴旋转 180°)
        // 计算对称四元数: q_sym = q_orig * q_rot180z
        // q_rot180z = (0, 0, 1, 0) 表示绕 Z 轴旋转 180°
        Eigen::Quaterniond q_orig(grasp_qw, grasp_qx, grasp_qy, grasp_qz);
        Eigen::Quaterniond q_rot180z(0, 0, 1, 0);  // 绕 Z 轴 180°
        Eigen::Quaterniond q_sym = q_orig * q_rot180z;
        q_sym.normalize();
        
        g1_interfaces::msg::PlanTarget grasp_target_sym;
        grasp_target_sym.object_info = makeObjectInfo();
        grasp_target_sym.object_pose = makePoseStamped(grasp_x, grasp_y, grasp_z, 
                                                        q_sym.x(), q_sym.y(), q_sym.z(), q_sym.w());
        grasp_target_sym.pose_type = "target";
        grasp_target_sym.action_type = "grasp";
        grasp_target_sym.pose_variant = "symmetric";
        grasp_target_sym.arm = arm;
        grasp_target_sym.h_offset_enable = false;
        grasp_target_sym.h_offset_distance = 0.0;
        plan_targets.push_back(grasp_target_sym);
        
        RCLCPP_INFO(get_logger(), "  - Original: quat [%.4f, %.4f, %.4f, %.4f]",
                   grasp_qx, grasp_qy, grasp_qz, grasp_qw);
        RCLCPP_INFO(get_logger(), "  - Symmetric: quat [%.4f, %.4f, %.4f, %.4f]",
                   q_sym.x(), q_sym.y(), q_sym.z(), q_sym.w());
        
        // ========== Block 2: Grasp Offset Poses ==========
        RCLCPP_INFO(get_logger(), "Building Block 2: Grasp Offset Poses");
        
        // Grasp Offset - Original (Z + h_offset)
        g1_interfaces::msg::PlanTarget grasp_offset_orig;
        grasp_offset_orig.object_info = makeObjectInfo();
        grasp_offset_orig.object_pose = makePoseStamped(grasp_x, grasp_y, grasp_z + h_offset, 
                                                         grasp_qx, grasp_qy, grasp_qz, grasp_qw);
        grasp_offset_orig.pose_type = "offset";
        grasp_offset_orig.action_type = "grasp";
        grasp_offset_orig.pose_variant = "original";
        grasp_offset_orig.arm = arm;
        grasp_offset_orig.h_offset_enable = true;
        grasp_offset_orig.h_offset_distance = h_offset;
        plan_targets.push_back(grasp_offset_orig);
        
        // Grasp Offset - Symmetric
        g1_interfaces::msg::PlanTarget grasp_offset_sym;
        grasp_offset_sym.object_info = makeObjectInfo();
        grasp_offset_sym.object_pose = makePoseStamped(grasp_x, grasp_y, grasp_z + h_offset,
                                                        q_sym.x(), q_sym.y(), q_sym.z(), q_sym.w());
        grasp_offset_sym.pose_type = "offset";
        grasp_offset_sym.action_type = "grasp";
        grasp_offset_sym.pose_variant = "symmetric";
        grasp_offset_sym.arm = arm;
        grasp_offset_sym.h_offset_enable = true;
        grasp_offset_sym.h_offset_distance = h_offset;
        plan_targets.push_back(grasp_offset_sym);
        
        RCLCPP_INFO(get_logger(), "  - Original offset at Z = %.3f", grasp_z + h_offset);
        RCLCPP_INFO(get_logger(), "  - Symmetric offset at Z = %.3f", grasp_z + h_offset);
        
        // ========== Block 3: Place Target Poses ==========
        RCLCPP_INFO(get_logger(), "Building Block 3: Place Target Poses");
        
        g1_interfaces::msg::PlanTarget place_target;
        place_target.object_info = makeObjectInfo();
        place_target.object_pose = makePoseStamped(place_x, place_y, place_z, 
                                                    place_qx, place_qy, place_qz, place_qw);
        place_target.pose_type = "target";
        place_target.action_type = "place";
        place_target.pose_variant = "original";  // place 没有 symmetric
        place_target.arm = arm;
        place_target.h_offset_enable = false;
        place_target.h_offset_distance = 0.0;
        plan_targets.push_back(place_target);
        
        RCLCPP_INFO(get_logger(), "  - Place target at [%.3f, %.3f, %.3f]", place_x, place_y, place_z);
        
        // ========== Block 4: Place Offset Poses ==========
        RCLCPP_INFO(get_logger(), "Building Block 4: Place Offset Poses");
        
        g1_interfaces::msg::PlanTarget place_offset;
        place_offset.object_info = makeObjectInfo();
        place_offset.object_pose = makePoseStamped(place_x, place_y, place_z + h_offset,
                                                    place_qx, place_qy, place_qz, place_qw);
        place_offset.pose_type = "offset";
        place_offset.action_type = "place";
        place_offset.pose_variant = "original";
        place_offset.arm = arm;
        place_offset.h_offset_enable = true;
        place_offset.h_offset_distance = h_offset;
        plan_targets.push_back(place_offset);
        
        RCLCPP_INFO(get_logger(), "  - Place offset at Z = %.3f", place_z + h_offset);
        
        // ========== 打印 plan_target[] 结构 ==========
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
        RCLCPP_INFO(get_logger(), "  plan_target[] 结构 (共 %zu 个)", plan_targets.size());
        RCLCPP_INFO(get_logger(), "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
        
        for (size_t i = 0; i < plan_targets.size(); ++i) {
            const auto& pt = plan_targets[i];
            RCLCPP_INFO(get_logger(), 
                       "  [%zu] action=%s, pose=%s, variant=%s, pos=[%.3f,%.3f,%.3f], quat=[%.4f,%.4f,%.4f,%.4f]",
                       i, pt.action_type.c_str(), pt.pose_type.c_str(), pt.pose_variant.c_str(),
                       pt.object_pose.pose.position.x,
                       pt.object_pose.pose.position.y,
                       pt.object_pose.pose.position.z,
                       pt.object_pose.pose.orientation.x,
                       pt.object_pose.pose.orientation.y,
                       pt.object_pose.pose.orientation.z,
                       pt.object_pose.pose.orientation.w);
        }
        
        // ========== 调用 GraspModule.init() ==========
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  Step 1: GraspModule.init()");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        
        // 获取当前关节角
        std::vector<double> q_current = (arm == "LEFT") ? q_current_left_ : q_current_right_;
        
        // 安全检查
        if (q_current.size() < 7) {
            RCLCPP_ERROR(get_logger(), "  q_current is empty or too small! size=%zu", q_current.size());
            return false;
        }
        
        RCLCPP_INFO(get_logger(), "  q_current (size=%zu): [%.4f, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f]",
                   q_current.size(),
                   q_current[0], q_current[1], q_current[2], q_current[3],
                   q_current[4], q_current[5], q_current[6]);
        
        auto start_time = std::chrono::high_resolution_clock::now();
        
        // 提取 grasp 相关的 targets (Block 1 + Block 2)
        std::vector<g1_interfaces::msg::PlanTarget> grasp_targets;
        for (const auto& pt : plan_targets) {
            if (pt.action_type == "grasp") {
                grasp_targets.push_back(pt);
            }
        }
        
        RCLCPP_INFO(get_logger(), "  Calling GraspModule.init() with %zu grasp targets...", grasp_targets.size());
        
        // 反馈回调
        auto feedback_cb = [this](const g1_interfaces::msg::PlanStatus& status) {
            RCLCPP_INFO(get_logger(), "  [Feedback] %s", status.info.c_str());
        };
        
        GraspModuleResult grasp_result = grasp_module_->init(
            action_info,
            action_comp,
            grasp_targets,
            q_current,
            "single",  // arm_num
            feedback_cb
        );
        
        auto grasp_end_time = std::chrono::high_resolution_clock::now();
        double grasp_time = std::chrono::duration<double, std::milli>(grasp_end_time - start_time).count();
        
        // 打印 Grasp 结果
        printGraspResult(grasp_result, grasp_time);
        
        // ========== 调用 PlaceModule.init() ==========
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  Step 2: PlaceModule.init()");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        
        // 提取 place 相关的 targets (Block 3 + Block 4)
        std::vector<g1_interfaces::msg::PlanTarget> place_targets;
        for (const auto& pt : plan_targets) {
            if (pt.action_type == "place") {
                place_targets.push_back(pt);
            }
        }
        
        // ★★★ 关键修复: PLACE FREE_SPACE 的起点应该是 q_grasp_offset (GRASP SEG2 的终点)
        // 而不是 q_current (机器人初始位姿)
        std::vector<double> q_after_grasp = q_current;  // 默认值
        if (!grasp_result.object_ik_sorted.empty() && grasp_result.object_ik_sorted[0].ik_success) {
            // 使用第一个成功的 grasp 的 q_grasp_offset 作为 place 的起点
            const auto& grasp_ik = grasp_result.object_ik_sorted[0];
            q_after_grasp.assign(grasp_ik.q_grasp_offset.begin(), grasp_ik.q_grasp_offset.end());
            RCLCPP_INFO(get_logger(), "  q_after_grasp (from grasp_offset): [%.4f, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f]",
                       q_after_grasp[0], q_after_grasp[1], q_after_grasp[2], q_after_grasp[3],
                       q_after_grasp[4], q_after_grasp[5], q_after_grasp[6]);
        } else {
            RCLCPP_WARN(get_logger(), "  No valid grasp IK result, using q_current as fallback");
        }
        
        RCLCPP_INFO(get_logger(), "  Calling PlaceModule.init() with %zu place targets...", place_targets.size());
        
        auto place_start_time = std::chrono::high_resolution_clock::now();
        
        PlaceModuleResult place_result = place_module_->init(
            action_info,
            action_comp,
            place_targets,
            q_after_grasp,  // ★ 使用 grasp_offset 作为起点，而不是 q_current
            "single",  // arm_num
            feedback_cb
        );
        
        auto place_end_time = std::chrono::high_resolution_clock::now();
        double place_time = std::chrono::duration<double, std::milli>(place_end_time - place_start_time).count();
        
        // 打印 Place 结果
        printPlaceResult(place_result, place_time);
        
        // ========== 汇总 ==========
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  Summary");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        
        double total_time = grasp_time + place_time;
        RCLCPP_INFO(get_logger(), "  GraspModule.init(): %.2f ms, success=%s", 
                   grasp_time, grasp_result.success ? "YES" : "NO");
        RCLCPP_INFO(get_logger(), "  PlaceModule.init(): %.2f ms, success=%s",
                   place_time, place_result.success ? "YES" : "NO");
        RCLCPP_INFO(get_logger(), "  ─────────────────────────────────────────────────────────");
        RCLCPP_INFO(get_logger(), "  Total time: %.2f ms", total_time);
        
        // 合并 IK 结果
        size_t total_ik = grasp_result.object_ik_sorted.size() + place_result.object_ik_sorted.size();
        size_t total_plans = grasp_result.plan_msgs.size() + place_result.plan_msgs.size();
        
        RCLCPP_INFO(get_logger(), "  IK Results: %zu objects", total_ik);
        RCLCPP_INFO(get_logger(), "  Plan Messages: %zu trajectories", total_plans);
        
        // 打印 TrajHolder 详细统计
        RCLCPP_INFO(get_logger(), "  ─────────────────────────────────────────────────────────");
        RCLCPP_INFO(get_logger(), "  【TrajHolder 统计】");
        RCLCPP_INFO(get_logger(), "    linearTrajHolder: %zu 条轨迹", 
                   holder_manager_->linearTrajHolder().size());
        RCLCPP_INFO(get_logger(), "    initTempTrajHolder: %zu 条轨迹", 
                   holder_manager_->initTempTrajHolder().size());
        
        // 打印详细的轨迹信息
        printTrajHolderDetails();
        
        bool init_success = grasp_result.success && place_result.success;
        if (init_success) {
            RCLCPP_INFO(get_logger(), " ");
            RCLCPP_INFO(get_logger(), "  ✅ INIT 阶段测试成功!");
        } else {
            RCLCPP_ERROR(get_logger(), " ");
            RCLCPP_ERROR(get_logger(), "  ❌ INIT 阶段测试失败!");
            if (!grasp_result.success) {
                RCLCPP_ERROR(get_logger(), "     Grasp error: %s", grasp_result.error_msg.c_str());
            }
            if (!place_result.success) {
                RCLCPP_ERROR(get_logger(), "     Place error: %s", place_result.error_msg.c_str());
            }
            return false;
        }
        
        // ========== Step 3: EVALUATE 阶段 ==========
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  Step 3: GraspModule.evaluate()");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  说明: evaluate() 从 TrajHolder 读取 IK 结果，进行精细规划");
        RCLCPP_INFO(get_logger(), " ");
        
        auto eval_grasp_start = std::chrono::high_resolution_clock::now();
        
        GraspModuleResult grasp_eval_result = grasp_module_->evaluate(
            action_info,
            action_comp,
            grasp_targets,
            q_current,
            "single",  // arm_num
            feedback_cb
        );
        
        auto eval_grasp_end = std::chrono::high_resolution_clock::now();
        double grasp_eval_time = std::chrono::duration<double, std::milli>(eval_grasp_end - eval_grasp_start).count();
        
        RCLCPP_INFO(get_logger(), "【GraspModule.evaluate() 结果】 耗时: %.2f ms", grasp_eval_time);
        RCLCPP_INFO(get_logger(), "  Success: %s", grasp_eval_result.success ? "YES" : "NO");
        RCLCPP_INFO(get_logger(), "  IK results from holder: %zu", grasp_eval_result.object_ik_sorted.size());
        RCLCPP_INFO(get_logger(), "  Plan messages: %zu", grasp_eval_result.plan_msgs.size());
        
        // ========== Step 4: PlaceModule.evaluate() ==========
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  Step 4: PlaceModule.evaluate()");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        
        auto eval_place_start = std::chrono::high_resolution_clock::now();
        
        PlaceModuleResult place_eval_result = place_module_->evaluate(
            action_info,
            action_comp,
            place_targets,
            q_after_grasp,  // 同样使用 grasp_offset 作为起点
            "single",  // arm_num
            feedback_cb
        );
        
        auto eval_place_end = std::chrono::high_resolution_clock::now();
        double place_eval_time = std::chrono::duration<double, std::milli>(eval_place_end - eval_place_start).count();
        
        RCLCPP_INFO(get_logger(), "【PlaceModule.evaluate() 结果】 耗时: %.2f ms", place_eval_time);
        RCLCPP_INFO(get_logger(), "  Success: %s", place_eval_result.success ? "YES" : "NO");
        RCLCPP_INFO(get_logger(), "  IK results from holder: %zu", place_eval_result.object_ik_sorted.size());
        RCLCPP_INFO(get_logger(), "  Plan messages: %zu", place_eval_result.plan_msgs.size());
        
        // ========== EVALUATE 汇总 ==========
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  EVALUATE Summary");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  GraspModule.evaluate(): %.2f ms, success=%s",
                   grasp_eval_time, grasp_eval_result.success ? "YES" : "NO");
        RCLCPP_INFO(get_logger(), "  PlaceModule.evaluate(): %.2f ms, success=%s",
                   place_eval_time, place_eval_result.success ? "YES" : "NO");
        RCLCPP_INFO(get_logger(), "  ─────────────────────────────────────────────────────────");
        RCLCPP_INFO(get_logger(), "  Total EVALUATE time: %.2f ms", grasp_eval_time + place_eval_time);
        
        bool eval_success = grasp_eval_result.success && place_eval_result.success;
        if (eval_success) {
            RCLCPP_INFO(get_logger(), "  ✅ EVALUATE 阶段测试成功!");
        } else {
            RCLCPP_WARN(get_logger(), "  ⚠️ EVALUATE 阶段失败 (可能是 Holder 为空)");
        }
        
        return init_success;
    }
    
    /**
     * @brief 打印 TrajHolder 详细信息
     */
    void printTrajHolderDetails() {
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  【linearTrajHolder 详细轨迹】(用于 ExecutionMotion)");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        
        const auto& linear_entries = holder_manager_->linearTrajHolder().getAllEntries();
        for (const auto& [traj_id, entry] : linear_entries) {
            std::string seg_type_str;
            switch (entry.comp.traj_segment.segment_type) {
                case g1_interfaces::msg::TrajSegment::FREE_SPACE:
                    seg_type_str = "FREE_SPACE";
                    break;
                case g1_interfaces::msg::TrajSegment::LINEAR_SEG1:
                    seg_type_str = "LINEAR_SEG1 (offset→target)";
                    break;
                case g1_interfaces::msg::TrajSegment::LINEAR_SEG2:
                    seg_type_str = "LINEAR_SEG2 (target→offset)";
                    break;
                default:
                    seg_type_str = "UNKNOWN";
            }
            
            RCLCPP_INFO(get_logger(), " ");
            RCLCPP_INFO(get_logger(), "  [traj_id=%d] %s %s", 
                       traj_id, 
                       entry.info.action_comp.type.c_str(),
                       seg_type_str.c_str());
            RCLCPP_INFO(get_logger(), "    action: %s, arm: %s, stage: %s",
                       entry.info.action_comp.type.c_str(),
                       entry.info.action_comp.arm.c_str(),
                       entry.info.action_comp.stage.c_str());
            RCLCPP_INFO(get_logger(), "    planner: %s, plan_time: %.3f ms",
                       entry.comp.traj_planner.c_str(),
                       entry.comp.plan_time * 1000);
            RCLCPP_INFO(get_logger(), "    points: %zu, duration: %.3f s",
                       entry.data.points.size(),
                       entry.data.points.empty() ? 0.0 : 
                       (entry.data.points.back().time_from_start.sec + 
                        entry.data.points.back().time_from_start.nanosec * 1e-9));
            
            // 打印起止关节角
            if (!entry.data.q_traj_start.empty()) {
                std::stringstream ss;
                ss << std::fixed << std::setprecision(4);
                for (size_t i = 0; i < entry.data.q_traj_start.size(); ++i) {
                    if (i > 0) ss << ", ";
                    ss << entry.data.q_traj_start[i];
                }
                RCLCPP_INFO(get_logger(), "    q_start: [%s]", ss.str().c_str());
            }
            if (!entry.data.q_traj_end.empty()) {
                std::stringstream ss;
                ss << std::fixed << std::setprecision(4);
                for (size_t i = 0; i < entry.data.q_traj_end.size(); ++i) {
                    if (i > 0) ss << ", ";
                    ss << entry.data.q_traj_end[i];
                }
                RCLCPP_INFO(get_logger(), "    q_end:   [%s]", ss.str().c_str());
            }
        }
        
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  【initTempTrajHolder 详细轨迹】(quick planning 验证)");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        
        const auto& temp_entries = holder_manager_->initTempTrajHolder().getAllEntries();
        for (const auto& [traj_id, entry] : temp_entries) {
            std::string seg_type_str;
            switch (entry.comp.traj_segment.segment_type) {
                case g1_interfaces::msg::TrajSegment::FREE_SPACE:
                    seg_type_str = "FREE_SPACE (current→offset)";
                    break;
                case g1_interfaces::msg::TrajSegment::LINEAR_SEG1:
                    seg_type_str = "LINEAR_SEG1";
                    break;
                case g1_interfaces::msg::TrajSegment::LINEAR_SEG2:
                    seg_type_str = "LINEAR_SEG2";
                    break;
                default:
                    seg_type_str = "UNKNOWN";
            }
            
            RCLCPP_INFO(get_logger(), " ");
            RCLCPP_INFO(get_logger(), "  [traj_id=%d] %s %s", 
                       traj_id, 
                       entry.info.action_comp.type.c_str(),
                       seg_type_str.c_str());
            RCLCPP_INFO(get_logger(), "    action: %s, arm: %s",
                       entry.info.action_comp.type.c_str(),
                       entry.info.action_comp.arm.c_str());
            RCLCPP_INFO(get_logger(), "    planner: %s, plan_time: %.3f ms",
                       entry.comp.traj_planner.c_str(),
                       entry.comp.plan_time * 1000);
            RCLCPP_INFO(get_logger(), "    points: %zu, duration: %.3f s",
                       entry.data.points.size(),
                       entry.data.points.empty() ? 0.0 : 
                       (entry.data.points.back().time_from_start.sec + 
                        entry.data.points.back().time_from_start.nanosec * 1e-9));
            
            // 打印起止关节角
            if (!entry.data.q_traj_start.empty()) {
                std::stringstream ss;
                ss << std::fixed << std::setprecision(4);
                for (size_t i = 0; i < entry.data.q_traj_start.size(); ++i) {
                    if (i > 0) ss << ", ";
                    ss << entry.data.q_traj_start[i];
                }
                RCLCPP_INFO(get_logger(), "    q_start: [%s]", ss.str().c_str());
            }
            if (!entry.data.q_traj_end.empty()) {
                std::stringstream ss;
                ss << std::fixed << std::setprecision(4);
                for (size_t i = 0; i < entry.data.q_traj_end.size(); ++i) {
                    if (i > 0) ss << ", ";
                    ss << entry.data.q_traj_end[i];
                }
                RCLCPP_INFO(get_logger(), "    q_end:   [%s]", ss.str().c_str());
            }
        }
        
        // 打印 ExecutionMotion 需要的轨迹排列说明
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  【ExecutionMotion 轨迹排列】(traj_execute_Holder)");
        RCLCPP_INFO(get_logger(), "══════════════════════════════════════════════════════════");
        RCLCPP_INFO(get_logger(), "  执行顺序:");
        RCLCPP_INFO(get_logger(), "    [0] GRASP FREE_SPACE  : current → grasp_offset");
        RCLCPP_INFO(get_logger(), "    [1] GRASP LINEAR_SEG1 : grasp_offset → grasp_target (接近)");
        RCLCPP_INFO(get_logger(), "    [2] GRASP LINEAR_SEG2 : grasp_target → grasp_offset (夹取后离开)");
        RCLCPP_INFO(get_logger(), "    [3] PLACE FREE_SPACE  : grasp_offset → place_offset");
        RCLCPP_INFO(get_logger(), "    [4] PLACE LINEAR_SEG1 : place_offset → place_target (接近)");
        RCLCPP_INFO(get_logger(), "    [5] PLACE LINEAR_SEG2 : place_target → place_offset (放置后离开)");
    }
    
private:
    // MoveIt
    std::shared_ptr<robot_model_loader::RobotModelLoader> robot_model_loader_;
    moveit::core::RobotModelPtr robot_model_;
    std::shared_ptr<moveit::core::RobotState> robot_state_;
    
    // Modules
    std::unique_ptr<TrajectoryHolderManager> holder_manager_;
    std::unique_ptr<GraspModule> grasp_module_;
    std::unique_ptr<PlaceModule> place_module_;
    
    // Joint states
    std::vector<double> q_current_left_;
    std::vector<double> q_current_right_;
    
    // Joint state publisher (模拟 joint_states topic)
    rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr joint_state_pub_;
    rclcpp::TimerBase::SharedPtr joint_state_timer_;
    sensor_msgs::msg::JointState joint_state_msg_;
    
    void printGraspResult(const GraspModuleResult& result, double time_ms) {
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "【GraspModule.init() 结果】 耗时: %.2f ms", time_ms);
        RCLCPP_INFO(get_logger(), "  Success: %s", result.success ? "YES" : "NO");
        
        if (!result.success) {
            RCLCPP_ERROR(get_logger(), "  Error: %s", result.error_msg.c_str());
            return;
        }
        
        // IK cost 说明
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "  【IK Cost 含义】");
        RCLCPP_INFO(get_logger(), "    grasp_total_cost = sum(|q_ik - q_current|) 距离当前位置的关节空间移动量");
        RCLCPP_INFO(get_logger(), "    sort_cost = grasp_total_cost (用于物体排序)");
        
        // 打印 ObjectIKSorted
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "  【object_ik_sorted[]】 共 %zu 个物体:", result.object_ik_sorted.size());
        
        for (size_t i = 0; i < result.object_ik_sorted.size(); ++i) {
            const auto& ik = result.object_ik_sorted[i];
            RCLCPP_INFO(get_logger(), " ");
            RCLCPP_INFO(get_logger(), "    Object[%zu]: ID=%d, IK_success=%s",
                       i, ik.object_info.object_id, ik.ik_success ? "YES" : "NO");
            
            if (ik.ik_success) {
                RCLCPP_INFO(get_logger(), "      Selected: target_variant=%s, offset_variant=%s",
                           ik.grasp_target_variant.c_str(), ik.grasp_offset_variant.c_str());
                RCLCPP_INFO(get_logger(), "      grasp_total_cost: %.4f", ik.grasp_total_cost);
                RCLCPP_INFO(get_logger(), "      sort_cost: %.4f", ik.sort_cost);
                
                // 打印关节角
                if (!ik.q_grasp_target.empty()) {
                    std::stringstream ss;
                    ss << std::fixed << std::setprecision(4);
                    for (size_t j = 0; j < ik.q_grasp_target.size(); ++j) {
                        if (j > 0) ss << ", ";
                        ss << ik.q_grasp_target[j];
                    }
                    RCLCPP_INFO(get_logger(), "      q_grasp_target: [%s]", ss.str().c_str());
                }
                
                if (!ik.q_grasp_offset.empty()) {
                    std::stringstream ss;
                    ss << std::fixed << std::setprecision(4);
                    for (size_t j = 0; j < ik.q_grasp_offset.size(); ++j) {
                        if (j > 0) ss << ", ";
                        ss << ik.q_grasp_offset[j];
                    }
                    RCLCPP_INFO(get_logger(), "      q_grasp_offset: [%s]", ss.str().c_str());
                }
            }
        }
        
        // 打印 PlanMsg
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "  【plan_msg[]】 共 %zu 条 (init() 只生成占位符，evaluate() 填充实际规划结果):", result.plan_msgs.size());
        RCLCPP_INFO(get_logger(), "    注: init()阶段 time=0, dist=0 是正常的，因为实际轨迹在 TrajHolder 中");
        
        for (size_t i = 0; i < result.plan_msgs.size(); ++i) {
            const auto& msg = result.plan_msgs[i];
            RCLCPP_INFO(get_logger(), "    [%zu] object_id=%d, success=%s, planner=%s",
                       i, msg.object_info.object_id, msg.success ? "YES" : "NO",
                       msg.traj_comp.traj_planner.c_str());
        }
    }
    
    void printPlaceResult(const PlaceModuleResult& result, double time_ms) {
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "【PlaceModule.init() 结果】 耗时: %.2f ms", time_ms);
        RCLCPP_INFO(get_logger(), "  Success: %s", result.success ? "YES" : "NO");
        
        if (!result.success) {
            RCLCPP_ERROR(get_logger(), "  Error: %s", result.error_msg.c_str());
            return;
        }
        
        // IK cost 说明
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "  【IK Cost 含义】");
        RCLCPP_INFO(get_logger(), "    place_total_cost = sum(|q_ik - q_grasp_offset|) 距离拾取结束位置的关节空间移动量");
        RCLCPP_INFO(get_logger(), "    sort_cost = grasp_total_cost + place_total_cost (用于物体排序)");
        
        // 打印 ObjectIKSorted
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "  【object_ik_sorted[]】 共 %zu 个物体:", result.object_ik_sorted.size());
        
        for (size_t i = 0; i < result.object_ik_sorted.size(); ++i) {
            const auto& ik = result.object_ik_sorted[i];
            RCLCPP_INFO(get_logger(), " ");
            RCLCPP_INFO(get_logger(), "    Object[%zu]: ID=%d, IK_success=%s",
                       i, ik.object_info.object_id, ik.ik_success ? "YES" : "NO");
            
            if (ik.ik_success) {
                RCLCPP_INFO(get_logger(), "      place_total_cost: %.4f", ik.place_total_cost);
                RCLCPP_INFO(get_logger(), "      sort_cost: %.4f", ik.sort_cost);
                
                // 打印关节角
                if (!ik.q_place_target.empty()) {
                    std::stringstream ss;
                    ss << std::fixed << std::setprecision(4);
                    for (size_t j = 0; j < ik.q_place_target.size(); ++j) {
                        if (j > 0) ss << ", ";
                        ss << ik.q_place_target[j];
                    }
                    RCLCPP_INFO(get_logger(), "      q_place_target: [%s]", ss.str().c_str());
                }
                
                if (!ik.q_place_offset.empty()) {
                    std::stringstream ss;
                    ss << std::fixed << std::setprecision(4);
                    for (size_t j = 0; j < ik.q_place_offset.size(); ++j) {
                        if (j > 0) ss << ", ";
                        ss << ik.q_place_offset[j];
                    }
                    RCLCPP_INFO(get_logger(), "      q_place_offset: [%s]", ss.str().c_str());
                }
            }
        }
        
        // 打印 PlanMsg
        RCLCPP_INFO(get_logger(), " ");
        RCLCPP_INFO(get_logger(), "  【plan_msg[]】 共 %zu 条 (init() 只生成占位符，evaluate() 填充实际规划结果):", result.plan_msgs.size());
        
        for (size_t i = 0; i < result.plan_msgs.size(); ++i) {
            const auto& msg = result.plan_msgs[i];
            RCLCPP_INFO(get_logger(), "    [%zu] object_id=%d, success=%s, planner=%s",
                       i, msg.object_info.object_id, msg.success ? "YES" : "NO",
                       msg.traj_comp.traj_planner.c_str());
        }
    }
};


int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    
    auto node = std::make_shared<PlanMotionInitTester>();
    
    // 使用多线程执行器，让 joint_states 发布器和测试可以同时运行
    rclcpp::executors::MultiThreadedExecutor executor;
    executor.add_node(node);
    
    // 在单独线程中运行 executor
    std::thread executor_thread([&executor]() {
        executor.spin();
    });
    
    // 初始化
    if (!node->initialize()) {
        RCLCPP_ERROR(node->get_logger(), "Failed to initialize tester!");
        executor.cancel();
        executor_thread.join();
        rclcpp::shutdown();
        return 1;
    }
    
    // 运行默认测试
    node->runDefaultTest();
    
    // 停止 executor
    executor.cancel();
    executor_thread.join();
    
    rclcpp::shutdown();
    return 0;
}
