/**
 * @file g1_motion_executor.cpp
 * @brief G1 Motion Executor 节点实现 (底层-轨迹规划层)
 * 
 * 对应文档 底层-轨迹规划层g1_motion_executor.md V2.3
 * 
 * @version 2.4
 * @date 2026-02-03
 * @note 添加 Debug Topics 和 CSV 导出功能
 */

#include "g1_motion/executor/g1_motion_executor.hpp"
#include <functional>
#include <chrono>
#include <thread>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <filesystem>
#include <cmath>
#include <algorithm>
#include <limits>
#include <map>
#include <set>
#include <yaml-cpp/yaml.h>
#include <ament_index_cpp/get_package_share_directory.hpp>

// JSON 简易序列化 (无需外部库)
namespace {
std::string escapeJson(const std::string& s) {
    std::string result;
    for (char c : s) {
        switch (c) {
            case '"': result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            case '\n': result += "\\n"; break;
            case '\r': result += "\\r"; break;
            case '\t': result += "\\t"; break;
            default: result += c;
        }
    }
    return result;
}

std::string getTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time), "%Y-%m-%d_%H-%M-%S");
    return ss.str();
}
}  // anonymous namespace

namespace g1_motion {
namespace executor {

// ============================================================================
// 构造/析构
// ============================================================================

G1MotionExecutor::G1MotionExecutor(const rclcpp::NodeOptions& options)
    : Node("g1_motion_executor", options)
{
    RCLCPP_INFO(get_logger(), "G1MotionExecutor constructed");
    LoadExecutorConfig();
    declareParameters();
}

G1MotionExecutor::~G1MotionExecutor() {
    RCLCPP_INFO(get_logger(), "G1MotionExecutor destroyed");
}

// ============================================================================
// YAML 配置加载
// ============================================================================

void G1MotionExecutor::LoadExecutorConfig() {
    std::string pkg_share;
    try {
        pkg_share = ament_index_cpp::get_package_share_directory("g1_motion");
    } catch (const std::exception& e) {
        RCLCPP_FATAL(get_logger(),
            "Cannot find g1_motion package share directory: %s", e.what());
        throw std::runtime_error("g1_motion package share directory not found");
    }

    std::string yaml_path = pkg_share + "/config/g1_motion_executor.yaml";
    RCLCPP_INFO(get_logger(), "Loading executor config: %s", yaml_path.c_str());

    if (!std::filesystem::exists(yaml_path)) {
        RCLCPP_FATAL(get_logger(),
            "Executor config file not found: %s", yaml_path.c_str());
        throw std::runtime_error("g1_motion_executor.yaml not found: " + yaml_path);
    }

    YAML::Node cfg;
    try {
        cfg = YAML::LoadFile(yaml_path);
    } catch (const YAML::Exception& e) {
        RCLCPP_FATAL(get_logger(),
            "Failed to parse executor config: %s", e.what());
        throw std::runtime_error("g1_motion_executor.yaml parse error: " +
                                 std::string(e.what()));
    }

    // --- timeouts ---
    if (cfg["timeouts"]) {
        auto t = cfg["timeouts"];
        if (t["action_server_wait"])  cfg_action_server_wait_timeout_  = t["action_server_wait"].as<int>();
        if (t["action_goal_send"])    cfg_action_goal_send_timeout_    = t["action_goal_send"].as<int>();
        if (t["action_result_wait"])  cfg_action_result_wait_timeout_  = t["action_result_wait"].as<int>();
        if (t["gripper_service"])     cfg_gripper_service_timeout_     = t["gripper_service"].as<int>();
        if (t["joint_state_wait"])    cfg_joint_state_wait_timeout_    = t["joint_state_wait"].as<int>();
    }

    // --- retry ---
    if (cfg["retry"]) {
        auto r = cfg["retry"];
        if (r["max_retry_count"])  cfg_max_retry_count_ = r["max_retry_count"].as<int>();
    }

    // --- moveit ---
    if (cfg["moveit"]) {
        auto m = cfg["moveit"];
        if (m["left_arm_group"])   left_arm_group_  = m["left_arm_group"].as<std::string>();
        if (m["right_arm_group"])  right_arm_group_ = m["right_arm_group"].as<std::string>();
        if (m["ik_timeout"])       ik_timeout_      = m["ik_timeout"].as<double>();
        if (m["ik_attempts"])      ik_attempts_     = m["ik_attempts"].as<int>();
        if (m["planning_time"])    planning_time_   = m["planning_time"].as<double>();
    }

    // --- smoothing ---
    if (cfg["smoothing"]) {
        auto s = cfg["smoothing"];
        if (s["jump_threshold"])     cfg_jump_threshold_     = s["jump_threshold"].as<double>();
        if (s["max_velocity"])       cfg_max_velocity_       = s["max_velocity"].as<double>();
        if (s["min_interp_points"])  cfg_min_interp_points_  = s["min_interp_points"].as<int>();
        if (s["hold_time"])          cfg_hold_time_          = s["hold_time"].as<double>();
    }

    // --- validation ---
    if (cfg["validation"]) {
        auto v = cfg["validation"];
        if (v["place_thresh_exact_deg"])      cfg_place_thresh_exact_deg_      = v["place_thresh_exact_deg"].as<double>();
        if (v["place_thresh_tolerable_deg"])  cfg_place_thresh_tolerable_deg_  = v["place_thresh_tolerable_deg"].as<double>();
    }

    // --- output ---
    if (cfg["output"]) {
        auto o = cfg["output"];
        if (o["csv_dir"]) {
            cfg_csv_dir_ = o["csv_dir"].as<std::string>();
            // Expand ~ to $HOME
            if (!cfg_csv_dir_.empty() && cfg_csv_dir_[0] == '~') {
                const char* home = std::getenv("HOME");
                cfg_csv_dir_ = std::string(home ? home : "/tmp") + cfg_csv_dir_.substr(1);
            }
        }
    }

    RCLCPP_INFO(get_logger(), "Executor config loaded successfully:");
    RCLCPP_INFO(get_logger(), "  timeouts: server_wait=%d, goal_send=%d, result_wait=%d, gripper=%d, joint_state=%d",
        cfg_action_server_wait_timeout_, cfg_action_goal_send_timeout_,
        cfg_action_result_wait_timeout_, cfg_gripper_service_timeout_,
        cfg_joint_state_wait_timeout_);
    RCLCPP_INFO(get_logger(), "  retry: max=%d", cfg_max_retry_count_);
    RCLCPP_INFO(get_logger(), "  moveit: left=%s, right=%s, ik_timeout=%.3f, ik_attempts=%d, planning_time=%.1f",
        left_arm_group_.c_str(), right_arm_group_.c_str(),
        ik_timeout_, ik_attempts_, planning_time_);
    RCLCPP_INFO(get_logger(), "  smoothing: jump_thresh=%.3f, max_vel=%.1f, min_interp=%d, hold=%.1f",
        cfg_jump_threshold_, cfg_max_velocity_, cfg_min_interp_points_, cfg_hold_time_);
    RCLCPP_INFO(get_logger(), "  validation: exact_deg=%.1f, tolerable_deg=%.1f",
        cfg_place_thresh_exact_deg_, cfg_place_thresh_tolerable_deg_);
    RCLCPP_INFO(get_logger(), "  output: csv_dir=%s", cfg_csv_dir_.c_str());
}

// ============================================================================
// 参数
// ============================================================================

void G1MotionExecutor::declareParameters() {
    declare_parameter("left_arm_group", left_arm_group_);
    declare_parameter("right_arm_group", right_arm_group_);
    declare_parameter("ik_timeout", ik_timeout_);
    declare_parameter("ik_attempts", ik_attempts_);
    declare_parameter("planning_time", planning_time_);
    declare_parameter("ik_solve_mode", ik_solve_mode_);
}

void G1MotionExecutor::loadParameters() {
    left_arm_group_ = get_parameter("left_arm_group").as_string();
    right_arm_group_ = get_parameter("right_arm_group").as_string();
    ik_timeout_ = get_parameter("ik_timeout").as_double();
    ik_attempts_ = get_parameter("ik_attempts").as_int();
    planning_time_ = get_parameter("planning_time").as_double();
    ik_solve_mode_ = get_parameter("ik_solve_mode").as_string();
    
    RCLCPP_INFO(get_logger(), "Parameters loaded:");
    RCLCPP_INFO(get_logger(), "  left_arm_group: %s", left_arm_group_.c_str());
    RCLCPP_INFO(get_logger(), "  right_arm_group: %s", right_arm_group_.c_str());
    RCLCPP_INFO(get_logger(), "  ik_timeout: %.3f", ik_timeout_);
    RCLCPP_INFO(get_logger(), "  ik_solve_mode: %s", ik_solve_mode_.c_str());
    RCLCPP_INFO(get_logger(), "  ik_attempts: %d", ik_attempts_);
    RCLCPP_INFO(get_logger(), "  planning_time: %.1f", planning_time_);
}

// ============================================================================
// 初始化
// ============================================================================

bool G1MotionExecutor::initialize() {
    RCLCPP_INFO(get_logger(), "Initializing G1MotionExecutor...");
    
    loadParameters();
    
    // 初始化 Holders
    holder_manager_ = std::make_unique<TrajectoryHolderManager>();
    
    // 初始化 GraspModule / PlaceModule (文档 C.1/C.2)
    // V4.0: 传入 ik_solve_mode ("full" or "simple")
    grasp_module_ = std::make_unique<GraspModule>(
        shared_from_this(), *holder_manager_, ik_solve_mode_);
    place_module_ = std::make_unique<PlaceModule>(
        shared_from_this(), *holder_manager_, ik_solve_mode_);
    
    using namespace std::placeholders;
    
    // ========== Action Servers (Task -> Executor) ==========
    
    // PlanMotion Action Server (文档 1.1)
    plan_motion_server_ = rclcpp_action::create_server<PlanMotionAction>(
        this,
        "plan_motion_action",
        std::bind(&G1MotionExecutor::handlePlanMotionGoal, this, _1, _2),
        std::bind(&G1MotionExecutor::handlePlanMotionCancel, this, _1),
        std::bind(&G1MotionExecutor::handlePlanMotionAccepted, this, _1)
    );
    RCLCPP_INFO(get_logger(), "Action Server: /plan_motion_action created");
    
    // ExecutionMotion Action Server (文档 1.2)
    execution_motion_server_ = rclcpp_action::create_server<ExecutionMotionAction>(
        this,
        "execution_motion_action",
        std::bind(&G1MotionExecutor::handleExecutionMotionGoal, this, _1, _2),
        std::bind(&G1MotionExecutor::handleExecutionMotionCancel, this, _1),
        std::bind(&G1MotionExecutor::handleExecutionMotionAccepted, this, _1)
    );
    RCLCPP_INFO(get_logger(), "Action Server: /execution_motion_action created");
    
    // ========== Action Clients (Executor -> Controlros) ==========
    
    left_arm_client_ = rclcpp_action::create_client<LeftArmAction>(
        this, "/left_arm_controller/execute");
    RCLCPP_INFO(get_logger(), "Action Client: /left_arm_controller/execute created");
    
    right_arm_client_ = rclcpp_action::create_client<RightArmAction>(
        this, "/right_arm_controller/execute");
    RCLCPP_INFO(get_logger(), "Action Client: /right_arm_controller/execute created");
    
    dual_arm_client_ = rclcpp_action::create_client<DualArmAction>(
        this, "/dual_arm_controller/execute");
    RCLCPP_INFO(get_logger(), "Action Client: /dual_arm_controller/execute created");
    
    // ========== Publishers ==========
    
    pub_executor_status_ = create_publisher<std_msgs::msg::String>(
        "executor/status", 10);
    
    // Debug Topic Publishers (文档 2.9.4)
    debug_init_pub_ = create_publisher<std_msgs::msg::String>(
        "executor_debug/init_stage", 10);
    debug_eval_pub_ = create_publisher<std_msgs::msg::String>(
        "executor_debug/evaluate_stage", 10);
    debug_exec_pub_ = create_publisher<std_msgs::msg::String>(
        "executor_debug/execution", 10);
    RCLCPP_INFO(get_logger(), "Debug Publishers created: executor_debug/*");
    
    // 设置 CSV 输出目录 (文档 2.9.3)
    if (cfg_csv_dir_.empty()) {
        output_dir_ = std::string(std::getenv("HOME") ? std::getenv("HOME") : "/tmp") + 
                      "/g1ws/unitree_ros2/g1duarm/src/output";
    } else {
        output_dir_ = cfg_csv_dir_;
    }
    std::filesystem::create_directories(output_dir_);
    RCLCPP_INFO(get_logger(), "CSV output directory: %s", output_dir_.c_str());
    
    // ========== Subscribers ==========
    
    sub_joint_state_ = create_subscription<sensor_msgs::msg::JointState>(
        "joint_states", 10,
        std::bind(&G1MotionExecutor::jointStateCallback, this, _1));
    
    // 订阅 ArmStates (Topic 名称: /arm_states)
    sub_arm_states_ = create_subscription<g1_interfaces::msg::ArmStates>(
        "arm_states", 10,
        std::bind(&G1MotionExecutor::armStatesCallback, this, _1));
    
    // ========== Service Clients ==========
    
    gripper_service_client_ = create_client<SetBool>("/set_gripper");
    
    setState(ExecutorState::IDLE);
    RCLCPP_INFO(get_logger(), "G1MotionExecutor initialized successfully");
    
    return true;
}

// ============================================================================
// PlanMotion Action Server Callbacks (文档 1.1)
// ============================================================================

rclcpp_action::GoalResponse G1MotionExecutor::handlePlanMotionGoal(
    const rclcpp_action::GoalUUID& uuid,
    std::shared_ptr<const PlanMotionAction::Goal> goal)
{
    (void)uuid;
    
    RCLCPP_INFO(get_logger(), 
        "[PlanMotion] Goal received: type=%s, stage=%s, arm=%s, targets=%zu",
        goal->action_comp.type.c_str(),
        goal->action_comp.stage.c_str(),
        goal->action_comp.arm.c_str(),
        goal->plan_target.size());
    
    if (state_ != ExecutorState::IDLE) {
        RCLCPP_WARN(get_logger(), "[PlanMotion] Executor busy, rejecting goal");
        return rclcpp_action::GoalResponse::REJECT;
    }
    
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
}

rclcpp_action::CancelResponse G1MotionExecutor::handlePlanMotionCancel(
    const std::shared_ptr<GoalHandlePlanMotion> goal_handle)
{
    (void)goal_handle;
    RCLCPP_INFO(get_logger(), "[PlanMotion] Cancel requested");
    return rclcpp_action::CancelResponse::ACCEPT;
}

void G1MotionExecutor::handlePlanMotionAccepted(
    const std::shared_ptr<GoalHandlePlanMotion> goal_handle)
{
    std::thread{
        std::bind(&G1MotionExecutor::executePlanMotion, this, goal_handle)
    }.detach();
}

void G1MotionExecutor::executePlanMotion(
    const std::shared_ptr<GoalHandlePlanMotion> goal_handle)
{
    RCLCPP_INFO(get_logger(), "[PlanMotion] Executing...");
    
    const auto goal = goal_handle->get_goal();
    const auto& action_info = goal->action_info;
    const auto& action_comp = goal->action_comp;
    const auto& plan_targets = goal->plan_target;

    ensureStage(action_info.stage_id);
    
    auto result = std::make_shared<PlanMotionAction::Result>();
    result->header.stamp = now();
    result->action_info = action_info;
    
    // 根据 stage 决定处理流程 (文档 Action Service 接口逻辑 - 1. PlanMotionAction)
    const std::string& stage = action_comp.stage;
    
    if (stage == "INIT" || stage == "init") {
        // INIT 阶段: 调用 graspModule.init() + placeModule.init()
        // 获取 arm_num 参数（从 Goal 中读取）
        std::string arm_num = goal->arm_num;
        if (arm_num.empty()) {
            arm_num = "single";  // 默认单臂模式
        }
        
        auto [ik_sorted, plan_msgs] = processInitStage(
            action_info, action_comp, plan_targets, arm_num, goal_handle);
        
        result->object_ik_sorted = ik_sorted;
        result->plan_msg = plan_msgs;
        
    } else if (stage == "EVALUATE" || stage == "evaluate") {
        // EVALUATE 阶段: 调用 graspModule.evaluate() + placeModule.evaluate()
        // 获取 arm_num 参数（从 Goal 中读取）
        std::string arm_num = goal->arm_num;
        if (arm_num.empty()) {
            arm_num = "single";  // 默认单臂模式
        }
        
        auto [plan_msgs, plan_infos] = processEvaluateStage(
            action_info, action_comp, plan_targets, arm_num, goal_handle);
        
        result->plan_msg = plan_msgs;
        result->plan_info = plan_infos;
        
    } else {
        RCLCPP_ERROR(get_logger(), "[PlanMotion] Unknown stage: %s", stage.c_str());
        goal_handle->abort(result);
        setState(ExecutorState::IDLE);
        return;
    }
    
    setState(ExecutorState::FINISHED);
    goal_handle->succeed(result);
    RCLCPP_INFO(get_logger(), "[PlanMotion] Completed");
    setState(ExecutorState::IDLE);
}

// ============================================================================
// ExecutionMotion Action Server Callbacks (文档 1.2)
// ============================================================================

rclcpp_action::GoalResponse G1MotionExecutor::handleExecutionMotionGoal(
    const rclcpp_action::GoalUUID& uuid,
    std::shared_ptr<const ExecutionMotionAction::Goal> goal)
{
    (void)uuid;
    
    // ========== V2.4 新语义: 基于 arm_num 检查 ==========
    std::string arm_num = goal->arm_num;
    if (arm_num.empty()) {
        arm_num = "single";
    }
    
    RCLCPP_INFO(get_logger(), 
        "[ExecutionMotion] Goal received: arm_num=%s", arm_num.c_str());
    
    // 使用成员函数验证 plan_info 有效性
    bool has_a = isValidPlanInfo(goal->plan_info_a);
    bool has_b = isValidPlanInfo(goal->plan_info_b);
    
    RCLCPP_INFO(get_logger(), "  plan_info_a: %s (traj_id=%d, obj_id=%d)", 
                has_a ? "valid" : "empty",
                goal->plan_info_a.traj_id,
                goal->plan_info_a.object_info.object_id);
    RCLCPP_INFO(get_logger(), "  plan_info_b: %s (traj_id=%d, obj_id=%d)", 
                has_b ? "valid" : "empty",
                goal->plan_info_b.traj_id,
                goal->plan_info_b.object_info.object_id);
    
    // 根据 arm_num 验证必要的 plan_info
    if (arm_num == "multi" && (!has_a || !has_b)) {
        RCLCPP_WARN(get_logger(), 
            "[ExecutionMotion] arm_num=multi requires both plan_info_a and plan_info_b, rejecting");
        return rclcpp_action::GoalResponse::REJECT;
    }
    if (arm_num == "single" && !has_a) {
        RCLCPP_WARN(get_logger(), 
            "[ExecutionMotion] arm_num=single requires plan_info_a, rejecting");
        return rclcpp_action::GoalResponse::REJECT;
    }
    
    if (state_ != ExecutorState::IDLE) {
        RCLCPP_WARN(get_logger(), "[ExecutionMotion] Executor busy, rejecting goal");
        return rclcpp_action::GoalResponse::REJECT;
    }
    
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
}

rclcpp_action::CancelResponse G1MotionExecutor::handleExecutionMotionCancel(
    const std::shared_ptr<GoalHandleExecutionMotion> goal_handle)
{
    (void)goal_handle;
    RCLCPP_INFO(get_logger(), "[ExecutionMotion] Cancel requested");
    return rclcpp_action::CancelResponse::ACCEPT;
}

void G1MotionExecutor::handleExecutionMotionAccepted(
    const std::shared_ptr<GoalHandleExecutionMotion> goal_handle)
{
    std::thread{
        std::bind(&G1MotionExecutor::executeExecutionMotion, this, goal_handle)
    }.detach();
}

void G1MotionExecutor::executeExecutionMotion(
    const std::shared_ptr<GoalHandleExecutionMotion> goal_handle)
{
    RCLCPP_INFO(get_logger(), "[ExecutionMotion] Executing 5-phase workflow...");
    
    setState(ExecutorState::EXECUTING);
    
    const auto goal = goal_handle->get_goal();
    
    // ========== V2.4 新语义: 基于 arm_num 判断执行模式 ==========
    // arm_num = "single": type_A 有值 (单物体), type_B 为空
    // arm_num = "multi":  type_A + type_B 都有值 (双物体, 14DOF 融合)
    std::string arm_num = goal->arm_num;
    if (arm_num.empty()) {
        arm_num = "single";  // 默认单臂模式
    }
    RCLCPP_INFO(get_logger(), "[ExecutionMotion] arm_num=%s", arm_num.c_str());
    
    auto result = std::make_shared<ExecutionMotionAction::Result>();
    result->header_a.stamp = now();
    result->header_b.stamp = now();
    
    // 使用成员函数验证 plan_info 有效性
    bool has_a = isValidPlanInfo(goal->plan_info_a);
    bool has_b = isValidPlanInfo(goal->plan_info_b);
    
    RCLCPP_INFO(get_logger(), "[ExecutionMotion] has_a=%s, has_b=%s", 
                has_a ? "true" : "false", has_b ? "true" : "false");

    // Stage 切换处理
    int32_t stage_id_for_clear = 0;
    if (has_a) {
        stage_id_for_clear = goal->plan_info_a.action_info.stage_id;
    } else if (has_b) {
        stage_id_for_clear = goal->plan_info_b.action_info.stage_id;
    }
    if (stage_id_for_clear != 0) {
        ensureStage(stage_id_for_clear);
    }
    
    // ========== 根据 arm_num 决定执行模式 (V2.4 新逻辑) ==========
    if (arm_num == "multi") {
        // Multi 模式: 双物体 14DOF 融合执行
        if (!has_a || !has_b) {
            RCLCPP_ERROR(get_logger(), 
                "[ExecutionMotion] arm_num=multi requires both plan_info_a and plan_info_b");
            goal_handle->abort(result);
            setState(ExecutorState::IDLE);
            return;
        }
        
        RCLCPP_INFO(get_logger(), "[ExecutionMotion] MULTI mode: executing dual-object workflow");
        auto [exec_msg_a, exec_msg_b] = executeDualArmPhases(
            goal->plan_info_a, goal->plan_info_b, goal_handle);
        result->execute_msg_a = exec_msg_a;
        result->execute_msg_b = exec_msg_b;
        
    } else {
        // Single 模式: 单物体执行 (type_A 必须有值)
        if (!has_a) {
            RCLCPP_ERROR(get_logger(), 
                "[ExecutionMotion] arm_num=single requires plan_info_a");
            goal_handle->abort(result);
            setState(ExecutorState::IDLE);
            return;
        }
        
        // 从 plan_info_a 获取执行手臂信息
        std::string arm = goal->plan_info_a.action_comp.arm;
        if (arm.empty()) {
            arm = "LEFT";  // 默认左臂
        }
        // 转为大写
        std::transform(arm.begin(), arm.end(), arm.begin(), ::toupper);
        
        RCLCPP_INFO(get_logger(), "[ExecutionMotion] SINGLE mode: arm=%s", arm.c_str());
        result->execute_msg_a = executeSingleArmPhases(arm, goal->plan_info_a, goal_handle);
    }

    // 检查执行结果
    bool execute_success = true;
    if (arm_num == "multi") {
        if (!result->execute_msg_a.success || !result->execute_msg_b.success) {
            execute_success = false;
        }
    } else {
        if (!result->execute_msg_a.success) {
            execute_success = false;
        }
    }

    if (!execute_success) {
        RCLCPP_ERROR(get_logger(), "[ExecutionMotion] Execution failed, aborting action");
        setState(ExecutorState::ERROR);
        goal_handle->abort(result);
        setState(ExecutorState::IDLE);
        return;
    }
    
    setState(ExecutorState::FINISHED);
    goal_handle->succeed(result);
    RCLCPP_INFO(get_logger(), "[ExecutionMotion] Completed");
    setState(ExecutorState::IDLE);
}

// ============================================================================
// Subscriber Callbacks
// ============================================================================

void G1MotionExecutor::jointStateCallback(
    const sensor_msgs::msg::JointState::SharedPtr msg)
{
    std::lock_guard<std::mutex> lock(joint_state_mutex_);
    
    q_current_left_.clear();
    q_current_right_.clear();
    
    // V3.2: 只提取手臂关节 (排除腿部关节)
    // 左臂关节名: left_shoulder_*, left_elbow_*, left_wrist_*
    // 右臂关节名: right_shoulder_*, right_elbow_*, right_wrist_*
    for (size_t i = 0; i < msg->name.size(); ++i) {
        const auto& name = msg->name[i];
        double position = (i < msg->position.size()) ? msg->position[i] : 0.0;
        
        // 检查是否是手臂关节 (包含 shoulder, elbow, 或 wrist)
        bool is_arm_joint = (name.find("shoulder") != std::string::npos ||
                            name.find("elbow") != std::string::npos ||
                            name.find("wrist") != std::string::npos);
        
        if (!is_arm_joint) continue;
        
        if (name.find("left_") != std::string::npos) {
            q_current_left_.push_back(position);
        } else if (name.find("right_") != std::string::npos) {
            q_current_right_.push_back(position);
        }
    }
}

void G1MotionExecutor::armStatesCallback(
    const g1_interfaces::msg::ArmStates::SharedPtr msg)
{
    std::lock_guard<std::mutex> lock(arm_states_mutex_);
    current_arm_states_ = *msg;
}

// ============================================================================
// Processing Functions - PlanMotion (文档 1.1)
// ============================================================================

std::pair<std::vector<g1_interfaces::msg::ObjectIKSorted>,
          std::vector<g1_interfaces::msg::PlanMsg>>
G1MotionExecutor::processInitStage(
    const g1_interfaces::msg::ActionInfo& action_info,
    const g1_interfaces::msg::ActionComp& action_comp,
    const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
    const std::string& arm_num,
    const std::shared_ptr<GoalHandlePlanMotion> goal_handle)
{
    std::vector<g1_interfaces::msg::ObjectIKSorted> all_ik_sorted;
    std::vector<g1_interfaces::msg::PlanMsg> all_plan_msgs;
    
    // V2.5: 等待 joint_states 数据 (不使用默认值，避免轨迹跳变)
    std::string wait_arm = (arm_num == "multi") ? "DUAL" : action_comp.arm;
    if (!waitForJointStates(wait_arm, cfg_joint_state_wait_timeout_)) {  // 10秒超时
        RCLCPP_ERROR(get_logger(), 
            "[processInitStage] FAILED: No joint_states data! Cannot proceed.");
        return {all_ik_sorted, all_plan_msgs};  // 返回空结果
    }
    
    // V2.4: 根据 arm_num 获取当前关节
    // - single 模式: 7DOF (对应手臂)
    // - multi 模式: 14DOF (左臂 7DOF + 右臂 7DOF)
    std::vector<double> q_current;
    if (arm_num == "multi") {
        std::vector<double> q_left = getCurrentJoints("LEFT");
        std::vector<double> q_right = getCurrentJoints("RIGHT");
        if (q_left.empty() || q_right.empty()) {
            RCLCPP_ERROR(get_logger(), "[processInitStage] FAILED: Invalid joint states!");
            return {all_ik_sorted, all_plan_msgs};
        }
        q_current.reserve(14);
        q_current.insert(q_current.end(), q_left.begin(), q_left.end());
        q_current.insert(q_current.end(), q_right.begin(), q_right.end());
        RCLCPP_INFO(get_logger(), "[processInitStage] Multi mode: 14DOF q_current ready");
    } else {
        q_current = getCurrentJoints(action_comp.arm);
        if (q_current.empty()) {
            RCLCPP_ERROR(get_logger(), "[processInitStage] FAILED: Invalid joint states!");
            return {all_ik_sorted, all_plan_msgs};
        }
        RCLCPP_INFO(get_logger(), "[processInitStage] Single mode: 7DOF q_current ready");
    }
    
    // Feedback 回调
    auto feedback_cb = [this, goal_handle, &action_info, &action_comp](
        const g1_interfaces::msg::PlanStatus& status) {
        sendPlanMotionFeedback(goal_handle, action_info, action_comp, status);
    };
    
    const std::string& type = action_comp.type;
    
    // ========== 根据 type 调用不同模块 ==========
    if (type == "GRASP" || type == "grasp") {
        // 只调用 graspModule.init()
        setState(ExecutorState::INIT_PLANNING);
        auto grasp_result = grasp_module_->init(
            action_info, action_comp, plan_targets, q_current, arm_num, feedback_cb);
        
        all_ik_sorted = grasp_result.object_ik_sorted;
        all_plan_msgs = grasp_result.plan_msgs;
        
    } else if (type == "PLACE" || type == "place") {
        // 只调用 placeModule.init()
        setState(ExecutorState::INIT_PLANNING);
        auto place_result = place_module_->init(
            action_info, action_comp, plan_targets, q_current, arm_num, feedback_cb);
        
        all_ik_sorted = place_result.object_ik_sorted;
        all_plan_msgs = place_result.plan_msgs;
        
    } else if (type == "BOTH" || type == "both") {
        // 调用 graspModule.init() + placeModule.init() (文档流程)
        setState(ExecutorState::INIT_PLANNING);
        
        // Step 1: graspModule.init()
        g1_interfaces::msg::PlanStatus status;
        status.info = "INFO: Start Grasping Initialization Module";
        sendPlanMotionFeedback(goal_handle, action_info, action_comp, status);
        
        auto grasp_comp = action_comp;
        grasp_comp.type = "GRASP";
        auto grasp_result = grasp_module_->init(
            action_info, grasp_comp, plan_targets, q_current, arm_num, feedback_cb);
        
        status.info = "INFO: Completed Grasping Initialization Module";
        sendPlanMotionFeedback(goal_handle, action_info, action_comp, status);
        
        // Step 2: placeModule.init()
        // V3.7: 使用 grasp 结果中每个 object 的 q_grasp_offset 作为 PLACE IK seed
        // 替代 V3.5 的 q_current (idle 姿态)，使 place offset IK 从抓取完成姿态出发
        std::map<int32_t, std::vector<double>> grasp_offset_map;
        for (const auto& ik : grasp_result.object_ik_sorted) {
            if (ik.ik_success && !ik.q_grasp_offset.empty()) {
                grasp_offset_map[ik.object_info.object_id] = 
                    std::vector<double>(ik.q_grasp_offset.begin(), ik.q_grasp_offset.end());
                RCLCPP_INFO(get_logger(), 
                    "[processInitStage] V3.7: obj_id=%d grasp_offset_map built (%zu joints)",
                    ik.object_info.object_id, ik.q_grasp_offset.size());
            }
        }
        RCLCPP_INFO(get_logger(), 
            "[processInitStage] V3.7: Built grasp_offset_map with %zu entries for PLACE IK seeding",
            grasp_offset_map.size());
        
        // V4.1: 构建 grasp_selected_variants — 每个 object 的 grasp 选中 variant
        // 用于 PlaceModule 优化: 优先求解与 grasp 相同方向的 place variant
        std::map<int32_t, std::string> grasp_selected_variants;
        for (const auto& ik : grasp_result.object_ik_sorted) {
            if (ik.ik_success && !ik.grasp_target_variant.empty()) {
                grasp_selected_variants[ik.object_info.object_id] = ik.grasp_target_variant;
                RCLCPP_INFO(get_logger(), 
                    "[processInitStage] V4.1: obj_id=%d grasp_selected_variant='%s'",
                    ik.object_info.object_id, ik.grasp_target_variant.c_str());
            }
        }
        RCLCPP_INFO(get_logger(), 
            "[processInitStage] V4.1: Built grasp_selected_variants with %zu entries",
            grasp_selected_variants.size());
        
        // V3.7: 过滤 plan_targets，只保留 grasp 成功的 object 的 targets
        // grasp 失败的 object 没有 q_grasp_offset，place 没有合法起始点，不应继续求解
        std::set<int32_t> grasp_success_obj_ids;
        for (const auto& [obj_id, _] : grasp_offset_map) {
            grasp_success_obj_ids.insert(obj_id);
        }
        
        std::vector<g1_interfaces::msg::PlanTarget> place_targets;
        for (const auto& target : plan_targets) {
            if (grasp_success_obj_ids.count(target.object_info.object_id) > 0) {
                place_targets.push_back(target);
            }
        }
        
        RCLCPP_INFO(get_logger(), 
            "[processInitStage] V3.7: Filtered targets for PLACE: %zu/%zu (grasp-succeeded objects only)",
            place_targets.size(), plan_targets.size());
        
        PlaceModuleResult place_result;
        if (place_targets.empty()) {
            RCLCPP_WARN(get_logger(), 
                "[processInitStage] V3.7: All grasp failed, skipping PLACE module entirely");
            // place_result 保持默认空值
        } else {
            std::vector<double> q_for_place_init = q_current;
            
            status.info = "INFO: Start Placing Initialization Module";
            sendPlanMotionFeedback(goal_handle, action_info, action_comp, status);
            
            auto place_comp = action_comp;
            place_comp.type = "PLACE";
            place_result = place_module_->init(
                action_info, place_comp, place_targets, q_for_place_init, arm_num, feedback_cb,
                grasp_offset_map, grasp_selected_variants);
            
            status.info = "INFO: Completed Placing Initialization Module";
            sendPlanMotionFeedback(goal_handle, action_info, action_comp, status);
        }
        
        // 合并结果
        all_ik_sorted = grasp_result.object_ik_sorted;
        for (const auto& ik : place_result.object_ik_sorted) {
            all_ik_sorted.push_back(ik);
        }
        all_plan_msgs = grasp_result.plan_msgs;
        for (const auto& msg : place_result.plan_msgs) {
            all_plan_msgs.push_back(msg);
        }
    }
    
    RCLCPP_INFO(get_logger(), "[processInitStage] Complete: %zu IK, %zu plans",
        all_ik_sorted.size(), all_plan_msgs.size());
    
    // Debug Topic: 发布 init stage 调试信息 (文档 2.9.1)
    publishDebugInit(action_info, action_comp, all_ik_sorted, all_plan_msgs);
    
    // CSV Export: 导出 IK 信息 (文档 2.9.2)
    exportIKInfoCSV(all_ik_sorted);
    
    // CSV Export: 导出 Init 阶段 Holder 内容 (包含 linearTrajHolder 中的 SEG1/SEG2)
    exportInitHolderCSV("init");
    
    // Debug: 打印 Holder 内容摘要
    debugPrintHolders("INIT_COMPLETE");
    
    return {all_ik_sorted, all_plan_msgs};
}

std::pair<std::vector<g1_interfaces::msg::PlanMsg>,
          std::vector<g1_interfaces::msg::PlanOneInfo>>
G1MotionExecutor::processEvaluateStage(
    const g1_interfaces::msg::ActionInfo& action_info,
    const g1_interfaces::msg::ActionComp& action_comp,
    const std::vector<g1_interfaces::msg::PlanTarget>& plan_targets,
    const std::string& arm_num,
    const std::shared_ptr<GoalHandlePlanMotion> goal_handle)
{
    std::vector<g1_interfaces::msg::PlanMsg> all_plan_msgs;
    std::vector<g1_interfaces::msg::PlanOneInfo> all_plan_infos;
    
    // V2.5: 等待 joint_states 数据 (不使用默认值，避免轨迹跳变)
    std::string wait_arm = (arm_num == "multi") ? "DUAL" : action_comp.arm;
    if (!waitForJointStates(wait_arm, cfg_joint_state_wait_timeout_)) {  // 10秒超时
        RCLCPP_ERROR(get_logger(), 
            "[processEvaluateStage] FAILED: No joint_states data! Cannot proceed.");
        return {all_plan_msgs, all_plan_infos};  // 返回空结果
    }
    
    // V2.4: 根据 arm_num 获取当前关节
    // - single 模式: 7DOF (对应手臂)
    // - multi 模式: 14DOF (左臂 7DOF + 右臂 7DOF)
    std::vector<double> q_current;
    if (arm_num == "multi") {
        auto q_left = getCurrentJoints("LEFT");
        auto q_right = getCurrentJoints("RIGHT");
        if (q_left.empty() || q_right.empty()) {
            RCLCPP_ERROR(get_logger(), "[processEvaluateStage] FAILED: Invalid joint states!");
            return {all_plan_msgs, all_plan_infos};
        }
        q_current.reserve(14);
        q_current.insert(q_current.end(), q_left.begin(), q_left.end());
        q_current.insert(q_current.end(), q_right.begin(), q_right.end());
        RCLCPP_INFO(get_logger(), "[processEvaluateStage] multi mode: q_current 14DOF ready");
    } else {
        q_current = getCurrentJoints(action_comp.arm);
        if (q_current.empty()) {
            RCLCPP_ERROR(get_logger(), "[processEvaluateStage] FAILED: Invalid joint states!");
            return {all_plan_msgs, all_plan_infos};
        }
        RCLCPP_INFO(get_logger(), "[processEvaluateStage] single mode: q_current 7DOF ready");
    }
    
    auto feedback_cb = [this, goal_handle, &action_info, &action_comp](
        const g1_interfaces::msg::PlanStatus& status) {
        sendPlanMotionFeedback(goal_handle, action_info, action_comp, status);
    };
    
    const std::string& type = action_comp.type;
    
    // 每次 evaluate 前清空执行轨迹缓存，确保只保留本轮生成的轨迹点
    // 根据 arm_num 清空对应的 holder
    if (arm_num == "multi") {
        holder_manager_->multiArmExecTrajHolder().clearAll();
    } else {
        holder_manager_->oneArmExecTrajHolder().clearAll();
    }

    setState(ExecutorState::EVAL_PLANNING);
    
    RCLCPP_INFO(get_logger(), "[processEvaluateStage] arm_num=%s, type=%s", 
                arm_num.c_str(), type.c_str());
    
    if (type == "GRASP" || type == "grasp") {
        auto grasp_result = grasp_module_->evaluate(
            action_info, action_comp, plan_targets, q_current, arm_num, feedback_cb);
        all_plan_msgs = grasp_result.plan_msgs;
        
    } else if (type == "PLACE" || type == "place") {
        auto place_result = place_module_->evaluate(
            action_info, action_comp, plan_targets, q_current, arm_num, feedback_cb);
        all_plan_msgs = place_result.plan_msgs;
        
    } else if (type == "BOTH" || type == "both") {
        // 调用 graspModule.evaluate() + placeModule.evaluate()
        g1_interfaces::msg::PlanStatus status;
        
        status.info = "INFO: Start Grasping Evaluation Module";
        sendPlanMotionFeedback(goal_handle, action_info, action_comp, status);
        
        auto grasp_comp = action_comp;
        grasp_comp.type = "GRASP";
        auto grasp_result = grasp_module_->evaluate(
            action_info, grasp_comp, plan_targets, q_current, arm_num, feedback_cb);
        
        status.info = "INFO: Completed Grasping Evaluation Module";
        sendPlanMotionFeedback(goal_handle, action_info, action_comp, status);
        
        status.info = "INFO: Start Placing Evaluation Module";
        sendPlanMotionFeedback(goal_handle, action_info, action_comp, status);
        
        // ========== V2.6: PLACE 起点使用规划的 q_offset ==========
        // 修正 (2026-02-05): 在 Evaluate 阶段，GRASP 还未执行，q_current 是初始位置
        // PLACE 的起点应该是 GRASP 完成后的位置 (q_offset)，不是 q_current
        // 因为执行顺序是: GRASP → PLACE，所以 PLACE 一定从 q_offset 开始
        std::vector<double> q_for_place = q_current;  // 默认值（用于找不到 q_offset 的情况）
        
        for (const auto& target : plan_targets) {
            std::string target_action = target.action_type;
            std::transform(target_action.begin(), target_action.end(), 
                           target_action.begin(), ::toupper);
            
            if (target_action == "GRASP") {
                int32_t object_id = target.object_info.object_id;
                std::string arm = action_comp.arm;
                
                // 获取 GRASP 预期结束位置 (从 INIT 阶段的 Linear 轨迹)
                // 这就是 PLACE 的起点位置
                auto q_offset_opt = getGraspExpectedQFinal(object_id, arm);
                
                if (q_offset_opt.has_value()) {
                    q_for_place = *q_offset_opt;
                    RCLCPP_INFO(get_logger(), 
                        "[processEvaluateStage] PLACE will use q_offset (GRASP end position) for object %d",
                        object_id);
                } else {
                    RCLCPP_WARN(get_logger(), 
                        "[processEvaluateStage] Could not find q_offset for object %d, using q_current as fallback",
                        object_id);
                }
                break;  // 只处理第一个 GRASP 目标
            }
        }
        
        // V2.6: 不再验证 q_current vs q_expected，直接使用 q_offset 作为 PLACE 起点
        auto place_comp = action_comp;
        place_comp.type = "PLACE";
        auto place_result = place_module_->evaluate(
            action_info, place_comp, plan_targets, q_for_place, arm_num, feedback_cb);
        
        status.info = "INFO: Completed Placing Evaluation Module";
        sendPlanMotionFeedback(goal_handle, action_info, action_comp, status);
        
        // 合并
        all_plan_msgs = grasp_result.plan_msgs;
        for (const auto& msg : place_result.plan_msgs) {
            all_plan_msgs.push_back(msg);
        }
    }
    
    // ========================================================================
    // V3.0: 构建汇总的 PlanOneInfo (每个物体一个，而不是每条轨迹一个)
    // Task Layer 期望收到的是"一个点的完整规划信息"，而不是"多条轨迹信息"
    // action_comp.type 保持原始值 (BOTH/GRASP/PLACE)，由 trajSegmentParser 决定找几条轨迹
    // ========================================================================
    
    // 收集每个物体的第一个成功轨迹 ID (用于索引)
    std::map<int32_t, g1_interfaces::msg::PlanOneInfo> object_summary_map;
    
    for (const auto& m : all_plan_msgs) {
        int32_t obj_id = m.object_info.object_id;
        
        // 只取每个物体的第一条成功轨迹作为汇总 info
        if (object_summary_map.find(obj_id) == object_summary_map.end() && m.traj_id > 0) {
            g1_interfaces::msg::PlanOneInfo summary_info;
            summary_info.object_info = m.object_info;
            summary_info.action_info = m.action_info;
            
            // V3.0: 保持原始的 action_comp (BOTH/GRASP/PLACE)，不使用轨迹的单独类型
            summary_info.action_comp = action_comp;  // 使用传入的原始 action_comp
            summary_info.traj_id = m.traj_id;  // 使用第一条轨迹的 ID 作为索引
            
            // 基础 traj_COMP 字段 (使用第一条轨迹的统计信息，后续可累加)
            summary_info.traj_planner = m.traj_comp.traj_planner;
            summary_info.plan_time = m.traj_comp.plan_time;
            summary_info.traj_distance = m.traj_comp.traj_distance;
            
            // 统计字段: 从 Holder 中获取
            auto entry = holder_manager_->oneArmExecTrajHolder().findByTrajId(m.traj_id);
            if (!entry) {
                entry = holder_manager_->multiArmExecTrajHolder().findByTrajId(m.traj_id);
            }
            if (entry) {
                summary_info.traj_duration = entry->comp.traj_duration;
                summary_info.max_velocity = entry->comp.max_velocity;
                summary_info.avg_velocity = entry->comp.avg_velocity;
                summary_info.max_acceleration = entry->comp.max_acceleration;
                summary_info.avg_acceleration = entry->comp.avg_acceleration;
                summary_info.num_points = entry->comp.num_points;
            }
            
            object_summary_map[obj_id] = summary_info;
            
            RCLCPP_INFO(get_logger(), 
                "[processEvaluateStage] Created summary for object %d: type=%s, traj_id=%d",
                obj_id, action_comp.type.c_str(), m.traj_id);
        }
    }
    
    // 转换为 vector
    for (const auto& [obj_id, info] : object_summary_map) {
        all_plan_infos.push_back(info);
    }
    
    RCLCPP_INFO(get_logger(), "[processEvaluateStage] Complete: %zu plans, %zu summary infos",
        all_plan_msgs.size(), all_plan_infos.size());
    
    // Debug Topic: 发布 evaluate stage 调试信息 (文档 2.9.1)
    publishDebugEvaluate(action_info, action_comp, all_plan_msgs, all_plan_infos);
    
    // CSV Export: 导出轨迹信息 (文档 2.9.2)
    exportTrajInfoCSV(all_plan_infos);
    
    // CSV Export: 导出 Evaluate 阶段 Holder 内容 (包含 FREE + LINEAR SEG1/SEG2)
    exportEvaluateHolderCSV(arm_num, "evaluate");
    
    // CSV Export: 导出 FREE_SPACE 全量轨迹点
    exportFreeSpaceWaypointsCSV(arm_num);
    
    // Debug: 打印 Holder 内容摘要
    debugPrintHolders("EVALUATE_COMPLETE");
    
    return {all_plan_msgs, all_plan_infos};
}

// ============================================================================
// 5阶段执行实现 (文档 2. ExecutionMotionAction)
// ============================================================================

// 辅助方法: 从 oneArmExecTrajHolder 或 multiArmExecTrajHolder 中查找轨迹
std::optional<TrajHolderEntry> G1MotionExecutor::findExecTrajByTrajId(int32_t traj_id)
{
    // 优先从 oneArmExecTrajHolder 查找
    auto entry = holder_manager_->oneArmExecTrajHolder().findByTrajId(traj_id);
    if (entry) {
        return entry;
    }
    // 如果找不到，再从 multiArmExecTrajHolder 查找
    return holder_manager_->multiArmExecTrajHolder().findByTrajId(traj_id);
}

std::optional<TrajHolderEntry> G1MotionExecutor::findExecTraj(
    int32_t stage_id, int32_t object_id, const std::string& action_type)
{
    // 优先从 oneArmExecTrajHolder 查找
    auto entry = holder_manager_->oneArmExecTrajHolder().find(stage_id, object_id, action_type);
    if (entry) {
        return entry;
    }
    // 如果找不到，再从 multiArmExecTrajHolder 查找
    return holder_manager_->multiArmExecTrajHolder().find(stage_id, object_id, action_type);
}

std::optional<TrajHolderEntry> G1MotionExecutor::findExecTrajBySegmentType(
    int32_t object_id, const std::string& action_type, int32_t segment_type)
{
    // 遍历 oneArmExecTrajHolder 查找匹配 object_id + action_type + segment_type 的条目
    // 因为 LINEAR SEG1/SEG2 都以相同 action_type 存储，需要用 segment_type 区分
    
    // 将 action_type 转换为大写以便匹配
    std::string action_upper = action_type;
    std::transform(action_upper.begin(), action_upper.end(), action_upper.begin(), ::toupper);
    
    RCLCPP_INFO(get_logger(), 
        "[findExecTrajBySegmentType] Searching: object=%d, action=%s, seg_type=%d",
        object_id, action_upper.c_str(), segment_type);
    
    auto& one_arm_holder = holder_manager_->oneArmExecTrajHolder();
    
    // 调试：打印 holder 中所有条目
    RCLCPP_INFO(get_logger(), 
        "[findExecTrajBySegmentType] oneArmExecTrajHolder has %zu entries",
        one_arm_holder.getAllEntries().size());
    for (const auto& [traj_id, entry] : one_arm_holder.getAllEntries()) {
        RCLCPP_INFO(get_logger(), 
            "  traj_id=%d, obj=%d, type=%s, seg_type=%d",
            traj_id, entry.getObjectId(), entry.getActionType().c_str(), 
            entry.comp.traj_segment.segment_type);
    }
    
    for (const auto& [traj_id, entry] : one_arm_holder.getAllEntries()) {
        if (entry.getObjectId() != object_id) continue;
        
        // 检查 action_type 匹配 (支持包含关系，如 "GRASP_LINEAR" 匹配 "GRASP")
        std::string entry_type = entry.getActionType();
        std::transform(entry_type.begin(), entry_type.end(), entry_type.begin(), ::toupper);
        
        // 精确匹配或包含匹配 (如 "GRASP_LINEAR" 包含 "GRASP")
        if (entry_type != action_upper && entry_type.find(action_upper) == std::string::npos) {
            continue;
        }
        
        // 检查 segment_type 匹配 (segment_type 存储在 comp.traj_segment 中)
        if (entry.comp.traj_segment.segment_type != segment_type) continue;
        
        RCLCPP_INFO(get_logger(), 
            "[findExecTrajBySegmentType] Found: object=%d, type=%s, seg_type=%d, traj_id=%d",
            object_id, entry_type.c_str(), segment_type, traj_id);
        return entry;
    }
    
    // 同样检查 multiArmExecTrajHolder
    auto& multi_arm_holder = holder_manager_->multiArmExecTrajHolder();
    for (const auto& [traj_id, entry] : multi_arm_holder.getAllEntries()) {
        if (entry.getObjectId() != object_id) continue;
        
        std::string entry_type = entry.getActionType();
        std::transform(entry_type.begin(), entry_type.end(), entry_type.begin(), ::toupper);
        
        if (entry_type != action_upper && entry_type.find(action_upper) == std::string::npos) {
            continue;
        }
        
        if (entry.comp.traj_segment.segment_type != segment_type) continue;
        
        RCLCPP_DEBUG(get_logger(), 
            "[findExecTrajBySegmentType] Found in multi: object=%d, type=%s, seg_type=%d, traj_id=%d",
            object_id, entry_type.c_str(), segment_type, traj_id);
        return entry;
    }
    
    return std::nullopt;
}

void G1MotionExecutor::eraseExecTrajByTrajId(int32_t traj_id)
{
    // 从两个 holder 中都尝试删除
    holder_manager_->oneArmExecTrajHolder().eraseByTrajId(traj_id);
    holder_manager_->multiArmExecTrajHolder().eraseByTrajId(traj_id);
}

void G1MotionExecutor::clearExecHolderStage(int32_t stage_id)
{
    // 清空两个 holder 的指定 stage
    holder_manager_->oneArmExecTrajHolder().clearStage(stage_id);
    holder_manager_->multiArmExecTrajHolder().clearStage(stage_id);
}

int G1MotionExecutor::trajSegmentParser(const g1_interfaces::msg::PlanOneInfo& plan_info)
{
    // 清空 traj_execute_holder_
    traj_execute_holder_.clear();
    
    RCLCPP_INFO(get_logger(), "[trajSegmentParser] Parsing traj_id=%d, object=%s, type=%s",
        plan_info.traj_id, plan_info.object_info.object_class.name.c_str(),
        plan_info.action_comp.type.c_str());
    
    // ========================================================================
    // V3.0: 根据 action_comp.type 严格决定需要的轨迹数量
    // - BOTH: 必须找到 6 段 (3 GRASP + 3 PLACE)，多一个少一个都是错误
    // - GRASP: 必须找到 3 段 GRASP
    // - PLACE: 必须找到 3 段 PLACE
    // ========================================================================
    std::string action_type = plan_info.action_comp.type;
    std::transform(action_type.begin(), action_type.end(), action_type.begin(), ::toupper);
    
    bool need_grasp = (action_type == "BOTH" || action_type == "GRASP");
    bool need_place = (action_type == "BOTH" || action_type == "PLACE");
    
    RCLCPP_INFO(get_logger(), "[trajSegmentParser] action_type=%s → need_grasp=%d, need_place=%d",
        action_type.c_str(), need_grasp, need_place);
    
    const int32_t object_id = plan_info.object_info.object_id;
    const int32_t stage_id_free = plan_info.action_info.stage_id;
    
    // ========================================================================
    // V2.7: 根据 action_type 动态查找需要的轨迹段
    // - GRASP only: 3 段 (grasp_free + grasp_seg1 + grasp_seg2)
    // - PLACE only: 3 段 (place_free + place_seg1 + place_seg2)
    // - BOTH: 6 段 (grasp + place)
    // ========================================================================
    
    std::optional<TrajHolderEntry> grasp_free_opt, grasp_linear_seg1_opt, grasp_linear_seg2_opt;
    std::optional<TrajHolderEntry> place_free_opt, place_linear_seg1_opt, place_linear_seg2_opt;
    
    if (need_grasp) {
        // FREE_SPACE: 使用当前 stage_id (evaluate), segment_type = 0
        grasp_free_opt = findExecTrajBySegmentType(object_id, "GRASP", 
            g1_interfaces::msg::TrajSegment::FREE_SPACE);
        // 如果 FREE_SPACE 没找到，尝试用旧的 action_type 命名方式
        if (!grasp_free_opt) {
            grasp_free_opt = findExecTraj(stage_id_free, object_id, "GRASP_FREE");
        }
        // LINEAR SEG1/SEG2: 直接按 segment_type 查找
        grasp_linear_seg1_opt = findExecTrajBySegmentType(object_id, "GRASP_LINEAR", 
            g1_interfaces::msg::TrajSegment::LINEAR_SEG1);
        grasp_linear_seg2_opt = findExecTrajBySegmentType(object_id, "GRASP_LINEAR", 
            g1_interfaces::msg::TrajSegment::LINEAR_SEG2);
    }
    
    if (need_place) {
        place_free_opt = findExecTrajBySegmentType(object_id, "PLACE", 
            g1_interfaces::msg::TrajSegment::FREE_SPACE);
        if (!place_free_opt) {
            place_free_opt = findExecTraj(stage_id_free, object_id, "PLACE_FREE");
        }
        place_linear_seg1_opt = findExecTrajBySegmentType(object_id, "PLACE_LINEAR", 
            g1_interfaces::msg::TrajSegment::LINEAR_SEG1);
        place_linear_seg2_opt = findExecTrajBySegmentType(object_id, "PLACE_LINEAR", 
            g1_interfaces::msg::TrajSegment::LINEAR_SEG2);
    }
    
    // 打印查找结果
    RCLCPP_INFO(get_logger(), 
        "[trajSegmentParser] Search results: grasp_free=%s, grasp_seg1=%s, grasp_seg2=%s, "
        "place_free=%s, place_seg1=%s, place_seg2=%s (need_grasp=%d, need_place=%d)",
        grasp_free_opt ? "OK" : (need_grasp ? "MISSING" : "N/A"),
        grasp_linear_seg1_opt ? "OK" : (need_grasp ? "MISSING" : "N/A"),
        grasp_linear_seg2_opt ? "OK" : (need_grasp ? "MISSING" : "N/A"),
        place_free_opt ? "OK" : (need_place ? "MISSING" : "N/A"),
        place_linear_seg1_opt ? "OK" : (need_place ? "MISSING" : "N/A"),
        place_linear_seg2_opt ? "OK" : (need_place ? "MISSING" : "N/A"),
        need_grasp ? 1 : 0, need_place ? 1 : 0);
    
    // 验证是否找到所有需要的轨迹
    bool grasp_complete = !need_grasp || 
        (grasp_free_opt && grasp_linear_seg1_opt && grasp_linear_seg2_opt);
    bool place_complete = !need_place || 
        (place_free_opt && place_linear_seg1_opt && place_linear_seg2_opt);
    
    if (grasp_complete && place_complete) {
        int segment_count = 0;
        
        if (need_grasp) {
            // [0] grasp FREE_SPACE
            traj_execute_holder_.push_back(*grasp_free_opt);
            // [1] grasp LINEAR_SEG1 (offset → target)
            traj_execute_holder_.push_back(*grasp_linear_seg1_opt);
            // [2] grasp LINEAR_SEG2 (target → offset)
            traj_execute_holder_.push_back(*grasp_linear_seg2_opt);
            segment_count += 3;
        }
        
        if (need_place) {
            // [3 or 0] place FREE_SPACE
            traj_execute_holder_.push_back(*place_free_opt);
            // [4 or 1] place LINEAR_SEG1 (offset → target)
            traj_execute_holder_.push_back(*place_linear_seg1_opt);
            // [5 or 2] place LINEAR_SEG2 (target → offset)
            traj_execute_holder_.push_back(*place_linear_seg2_opt);
            segment_count += 3;
        }
        
        RCLCPP_INFO(get_logger(), "[trajSegmentParser] Parsed %d segments successfully", 
            segment_count);
        
        // CSV Export: 导出 Execute 阶段准备执行的轨迹
        exportExecuteHolderCSV("execute_parser");
        
        return segment_count;
    }
    
    // ========================================================================
    // 未找到完整的轨迹，返回错误
    // ========================================================================
    RCLCPP_ERROR(get_logger(), 
        "[trajSegmentParser] Failed to find all required trajectory segments for object %d",
        object_id);
    
    std::string missing;
    if (need_grasp) {
        if (!grasp_free_opt) missing += "GRASP_FREE ";
        if (!grasp_linear_seg1_opt) missing += "GRASP_LINEAR_SEG1 ";
        if (!grasp_linear_seg2_opt) missing += "GRASP_LINEAR_SEG2 ";
    }
    if (need_place) {
        if (!place_free_opt) missing += "PLACE_FREE ";
        if (!place_linear_seg1_opt) missing += "PLACE_LINEAR_SEG1 ";
        if (!place_linear_seg2_opt) missing += "PLACE_LINEAR_SEG2 ";
    }
    RCLCPP_ERROR(get_logger(), "  Missing: %s", missing.c_str());
    
    return 0;
}

int G1MotionExecutor::parseDualArmTrajectories(int32_t stage_id, int32_t object_id_left)
{
    // ========================================================================
    // 从 multiArmExecTrajHolder 检索 14DOF 融合轨迹
    // 
    // 14DOF 轨迹存储时使用的 action_type (根据 TrajSegment.msg):
    // - FREE_SPACE = 0: action_type + "_FREE_SPACE_14DOF"
    // - LINEAR_SEG1 = 1: action_type + "_LINEAR_14DOF_seg1" (offset → target)
    // - LINEAR_SEG2 = 2: action_type + "_LINEAR_14DOF_seg2" (target → offset)
    // ========================================================================
    traj_execute_holder_.clear();
    
    RCLCPP_INFO(get_logger(), 
        "[parseDualArmTrajectories] Parsing 14DOF trajectories for stage=%d, object_left=%d",
        stage_id, object_id_left);
    
    auto& holder = holder_manager_->multiArmExecTrajHolder();
    
    // 定义需要检索的 6 段轨迹类型
    // 按照 traj_execute_holder_ 的顺序:
    // [0]: GRASP_FREE_SPACE
    // [1]: GRASP_LINEAR_SEG1 (offset → target)
    // [2]: GRASP_LINEAR_SEG2 (target → offset)
    // [3]: PLACE_FREE_SPACE
    // [4]: PLACE_LINEAR_SEG1 (offset → target)
    // [5]: PLACE_LINEAR_SEG2 (target → offset)
    std::vector<std::string> action_types = {
        "GRASP_FREE_SPACE_14DOF",
        "GRASP_LINEAR_14DOF_seg1",   // seg1 = LINEAR_SEG1 (offset → target)
        "GRASP_LINEAR_14DOF_seg2",   // seg2 = LINEAR_SEG2 (target → offset)
        "PLACE_FREE_SPACE_14DOF",
        "PLACE_LINEAR_14DOF_seg1",   // seg1 = LINEAR_SEG1 (offset → target)
        "PLACE_LINEAR_14DOF_seg2"    // seg2 = LINEAR_SEG2 (target → offset)
    };
    
    for (const auto& action_type : action_types) {
        auto entry_opt = holder.find(stage_id, object_id_left, action_type);
        if (entry_opt) {
            traj_execute_holder_.push_back(*entry_opt);
            RCLCPP_INFO(get_logger(), 
                "[parseDualArmTrajectories] Found %s: traj_id=%d, points=%zu",
                action_type.c_str(), entry_opt->info.traj_id, entry_opt->data.points.size());
        } else {
            // 尝试不带 "_14DOF" 后缀的版本
            std::string alt_type = action_type;
            auto pos = alt_type.find("_14DOF");
            if (pos != std::string::npos) {
                alt_type.erase(pos, 6);  // 移除 "_14DOF"
            }
            
            auto alt_entry_opt = holder.find(stage_id, object_id_left, alt_type);
            if (alt_entry_opt) {
                traj_execute_holder_.push_back(*alt_entry_opt);
                RCLCPP_INFO(get_logger(), 
                    "[parseDualArmTrajectories] Found alt %s: traj_id=%d",
                    alt_type.c_str(), alt_entry_opt->info.traj_id);
            } else {
                // 创建空占位符
                TrajHolderEntry empty_entry;
                empty_entry.info.action_info.stage_id = stage_id;
                empty_entry.info.object_info.object_id = object_id_left;
                empty_entry.info.action_comp.type = action_type;
                traj_execute_holder_.push_back(empty_entry);
                RCLCPP_WARN(get_logger(), 
                    "[parseDualArmTrajectories] Missing %s, using empty placeholder",
                    action_type.c_str());
            }
        }
    }
    
    RCLCPP_INFO(get_logger(), 
        "[parseDualArmTrajectories] Parsed %zu 14DOF trajectory segments",
        traj_execute_holder_.size());
    
    return static_cast<int>(traj_execute_holder_.size());
}

g1_interfaces::msg::ExecuteMsg G1MotionExecutor::executeSingleArmPhases(
    const std::string& arm,
    const g1_interfaces::msg::PlanOneInfo& plan_info,
    const std::shared_ptr<GoalHandleExecutionMotion> goal_handle)
{
    g1_interfaces::msg::ExecuteMsg result;
    result.success = false;
    result.plan_info = plan_info;
    
    RCLCPP_INFO(get_logger(), "[executeSingleArmPhases] Starting %s arm, 5-phase workflow", arm.c_str());
    
    // 构建 ActionInfo/ActionComp
    g1_interfaces::msg::ActionInfo action_info;
    action_info.scene_id = plan_info.action_info.scene_id;
    action_info.stage_id = plan_info.action_info.stage_id;
    action_info.op_id = generateOpId();
    
    g1_interfaces::msg::ActionComp action_comp;
    action_comp.type = plan_info.action_comp.type;
    action_comp.stage = "EXECUTE";
    action_comp.arm = arm;
    
    // 空 ActionInfo/ActionComp 用于另一侧
    g1_interfaces::msg::ActionInfo empty_action_info;
    g1_interfaces::msg::ActionComp empty_action_comp;
    
    // ========== Step 0: 分解轨迹 ==========
    g1_interfaces::msg::ExecuteStatus status;
    status = createExecuteStatus(ExecutionPhase::PHASE_IDLE, plan_info.object_info,
        "INFO: Start Trajectory Segment Parsing");
    
    if (arm == "LEFT") {
        sendExecutionMotionFeedback(goal_handle, action_info, action_comp, status,
            empty_action_info, empty_action_comp, g1_interfaces::msg::ExecuteStatus());
    } else {
        sendExecutionMotionFeedback(goal_handle, empty_action_info, empty_action_comp,
            g1_interfaces::msg::ExecuteStatus(), action_info, action_comp, status);
    }
    
    int segments = trajSegmentParser(plan_info);
    if (segments == 0) {
        status = createExecuteStatus(ExecutionPhase::PHASE_IDLE, plan_info.object_info,
            "ERROR: Failed to parse trajectory segments", false);
        result.success = false;
        return result;
    }
    
    // 判断执行模式：GRASP-only (3段), PLACE-only (3段), 或 BOTH (6段)
    // action_comp.type 格式: "GRASP", "PLACE", 或 "GRASP_LINEAR", "PLACE_LINEAR" 等
    std::string action_type = plan_info.action_comp.type;
    std::transform(action_type.begin(), action_type.end(), action_type.begin(), ::toupper);
    
    bool is_grasp_only = (action_type.find("GRASP") != std::string::npos && 
                          action_type.find("PLACE") == std::string::npos && segments == 3);
    bool is_place_only = (action_type.find("PLACE") != std::string::npos && 
                          action_type.find("GRASP") == std::string::npos && segments == 3);
    bool is_full_mode = (segments == 6);
    
    RCLCPP_INFO(get_logger(), "[executeSingleArmPhases] Mode: %s (segments=%d, action=%s)",
        is_grasp_only ? "GRASP-only" : (is_place_only ? "PLACE-only" : "FULL(GRASP+PLACE)"),
        segments, action_type.c_str());
    
    status = createExecuteStatus(ExecutionPhase::PHASE_IDLE, plan_info.object_info,
        "INFO: Completed Trajectory Segment Parsing, " + std::to_string(segments) + " segments, mode=" +
        (is_grasp_only ? "GRASP-only" : (is_place_only ? "PLACE-only" : "FULL")));
    
    // ========== Phase 1: Grasp 接近 / Place 接近 ==========
    // GRASP-only/FULL: 融合 traj[0] + traj[1] (grasp FREE_SPACE + grasp LINEAR_SEG1)
    // PLACE-only: 融合 traj[0] + traj[1] (place FREE_SPACE + place LINEAR_SEG1)
    
    if (is_place_only) {
        RCLCPP_INFO(get_logger(), "[Phase 1] Place Approach (PLACE-only mode)");
        status = createExecuteStatus(ExecutionPhase::PHASE_1_GRASP_APPROACH, plan_info.object_info,
            "INFO: Execute Phase 1 - Place Approach (PLACE-only mode)");
    } else {
        RCLCPP_INFO(get_logger(), "[Phase 1] Grasp Approach");
        status = createExecuteStatus(ExecutionPhase::PHASE_1_GRASP_APPROACH, plan_info.object_info,
            "INFO: Execute Phase 1 - Grasp Approach");
    }
    
    // Debug 发布 (文档 2.9.1)
    publishDebugExecution(arm, plan_info, ExecutionPhase::PHASE_1_GRASP_APPROACH, true, "Starting Phase 1");
    
    if (arm == "LEFT") {
        sendExecutionMotionFeedback(goal_handle, action_info, action_comp, status,
            empty_action_info, empty_action_comp, g1_interfaces::msg::ExecuteStatus());
    } else {
        sendExecutionMotionFeedback(goal_handle, empty_action_info, empty_action_comp,
            g1_interfaces::msg::ExecuteStatus(), action_info, action_comp, status);
    }
    
    // Phase 1 轨迹: 融合 traj[0] + traj[1]
    {
        g1_interfaces::msg::TrajData phase1_traj;
        if (traj_execute_holder_.size() >= 2) {
            // 标准模式: 融合 traj[0] + traj[1]
            phase1_traj = mergeTrajSegments({0, 1});
        } else if (!traj_execute_holder_.empty()) {
            // 后备: 使用第一段
            phase1_traj = traj_execute_holder_[0].data;
        }
        
        if (!phase1_traj.points.empty()) {
            auto exec_status = sendTrajWithRetry(arm, action_info, action_comp, phase1_traj);
            if (!exec_status.success) {
                status = createExecuteStatus(ExecutionPhase::PHASE_1_GRASP_APPROACH, 
                    plan_info.object_info, "ERROR: Phase 1 execution failed", false);
                result.success = false;
                return result;
            }
        }
    }
    
    // ========== Phase 2: Gripper 关闭 (GRASP) / 打开 (PLACE) ==========
    // GRASP-only/FULL: 关闭夹爪
    // PLACE-only: 打开夹爪释放物体
    if (is_place_only) {
        RCLCPP_INFO(get_logger(), "[Phase 2] Gripper Open (PLACE-only mode)");
        status = createExecuteStatus(ExecutionPhase::PHASE_2_GRIPPER_CLOSE, plan_info.object_info,
            "INFO: Execute Phase 2 - Gripper Open (PLACE release)");
    } else {
        RCLCPP_INFO(get_logger(), "[Phase 2] Gripper Close");
        status = createExecuteStatus(ExecutionPhase::PHASE_2_GRIPPER_CLOSE, plan_info.object_info,
            "INFO: Execute Phase 2 - Gripper Close");
    }
    
    // Debug 发布 (文档 2.9.1)
    publishDebugExecution(arm, plan_info, ExecutionPhase::PHASE_2_GRIPPER_CLOSE, true, "Starting Phase 2");
    
    if (arm == "LEFT") {
        sendExecutionMotionFeedback(goal_handle, action_info, action_comp, status,
            empty_action_info, empty_action_comp, g1_interfaces::msg::ExecuteStatus());
    } else {
        sendExecutionMotionFeedback(goal_handle, empty_action_info, empty_action_comp,
            g1_interfaces::msg::ExecuteStatus(), action_info, action_comp, status);
    }
    
    // PLACE-only 模式: 打开夹爪; GRASP/FULL 模式: 关闭夹爪
    bool gripper_success;
    if (is_place_only) {
        gripper_success = callGripperService(arm, true);  // true = OPEN
        if (!gripper_success) {
            RCLCPP_ERROR(get_logger(), "[Phase 2] Gripper open failed (PLACE-only)");
            result.success = false;
            return result;
        }
    } else {
        gripper_success = callGripperService(arm, false);  // false = CLOSE
        if (!gripper_success) {
            RCLCPP_ERROR(get_logger(), "[Phase 2] Gripper close failed");
            result.success = false;
            return result;
        }
    }
    
    // ========== Phase 3: Retreat ==========
    // GRASP-only: traj[2] (grasp LINEAR_SEG2 撤离)
    // PLACE-only: traj[2] (place LINEAR_SEG2 撤离)
    // FULL: 融合 traj[2] + traj[3] + traj[4] (grasp SEG2 + place FREE + place SEG1)
    
    if (is_grasp_only) {
        RCLCPP_INFO(get_logger(), "[Phase 3] Grasp Retreat (GRASP-only mode)");
        status = createExecuteStatus(ExecutionPhase::PHASE_3_RETREAT_AND_APPROACH, plan_info.object_info,
            "INFO: Execute Phase 3 - Grasp Retreat (GRASP-only)");
    } else if (is_place_only) {
        RCLCPP_INFO(get_logger(), "[Phase 3] Place Retreat (PLACE-only mode)");
        status = createExecuteStatus(ExecutionPhase::PHASE_3_RETREAT_AND_APPROACH, plan_info.object_info,
            "INFO: Execute Phase 3 - Place Retreat (PLACE-only)");
    } else {
        RCLCPP_INFO(get_logger(), "[Phase 3] Grasp Retreat & Place Approach");
        status = createExecuteStatus(ExecutionPhase::PHASE_3_RETREAT_AND_APPROACH, plan_info.object_info,
            "INFO: Execute Phase 3 - Grasp Retreat & Place Approach");
    }
    
    // Debug 发布 (文档 2.9.1)
    publishDebugExecution(arm, plan_info, ExecutionPhase::PHASE_3_RETREAT_AND_APPROACH, true, "Starting Phase 3");
    
    if (arm == "LEFT") {
        sendExecutionMotionFeedback(goal_handle, action_info, action_comp, status,
            empty_action_info, empty_action_comp, g1_interfaces::msg::ExecuteStatus());
    } else {
        sendExecutionMotionFeedback(goal_handle, empty_action_info, empty_action_comp,
            g1_interfaces::msg::ExecuteStatus(), action_info, action_comp, status);
    }
    
    // Phase 3 轨迹选择:
    // - GRASP-only (3段): traj[2] (grasp SEG2 撤离)
    // - PLACE-only (3段): traj[2] (place SEG2 撤离)
    // - FULL (6段): 融合 traj[2] + traj[3] + traj[4]
    {
        g1_interfaces::msg::TrajData phase3_traj;
        if (is_grasp_only || is_place_only) {
            // 3段模式: 只使用 traj[2] (撤离轨迹)
            if (traj_execute_holder_.size() >= 3) {
                phase3_traj = traj_execute_holder_[2].data;
                RCLCPP_INFO(get_logger(), "[Phase 3] Using traj[2] for retreat (3-segment mode)");
            }
        } else if (is_full_mode && traj_execute_holder_.size() >= 5) {
            // 6段模式: 融合 traj[2] + traj[3] + traj[4]
            phase3_traj = mergeTrajSegments({2, 3, 4});
            RCLCPP_INFO(get_logger(), "[Phase 3] Using merged traj[2,3,4] (6-segment mode)");
        }
        
        if (!phase3_traj.points.empty()) {
            auto exec_status = sendTrajWithRetry(arm, action_info, action_comp, phase3_traj);
            if (!exec_status.success) {
                status = createExecuteStatus(ExecutionPhase::PHASE_3_RETREAT_AND_APPROACH,
                    plan_info.object_info, "ERROR: Phase 3 execution failed", false);
                result.success = false;
                return result;
            }
        } else {
            RCLCPP_WARN(get_logger(), "[Phase 3] No trajectory available, skipping");
        }
    }
    
    // ========== Phase 4 & 5: 仅在 FULL 模式下执行 ==========
    // GRASP-only: 跳过 Phase 4/5 (没有 PLACE，不需要再次打开夹爪)
    // PLACE-only: 跳过 Phase 4/5 (已在 Phase 2 打开夹爪，Phase 3 完成撤离)
    if (is_grasp_only || is_place_only) {
        RCLCPP_INFO(get_logger(), "[Phase 4/5] Skipped - %s mode complete", 
            is_grasp_only ? "GRASP-only" : "PLACE-only");
        
        status = createExecuteStatus(ExecutionPhase::PHASE_COMPLETE, plan_info.object_info,
            "INFO: " + std::string(is_grasp_only ? "GRASP-only" : "PLACE-only") + 
            " phases completed successfully (3-phase mode)");
        
        // Debug 发布
        publishDebugExecution(arm, plan_info, ExecutionPhase::PHASE_COMPLETE, true, 
            "3-phase mode completed");
        
        result.success = true;
        eraseExecTrajByTrajId(plan_info.traj_id);
        RCLCPP_INFO(get_logger(), "[executeSingleArmPhases] %s arm completed (3-phase mode)", arm.c_str());
        return result;
    }
    
    // ========== Phase 4: Gripper 打开 (仅 FULL 模式) ==========
    // FULL 模式: 在 PLACE 位置打开夹爪释放物体
    RCLCPP_INFO(get_logger(), "[Phase 4] Gripper Open (FULL mode - release at place position)");
    status = createExecuteStatus(ExecutionPhase::PHASE_4_GRIPPER_OPEN, plan_info.object_info,
        "INFO: Execute Phase 4 - Gripper Open (FULL mode)");
    
    // Debug 发布 (文档 2.9.1)
    publishDebugExecution(arm, plan_info, ExecutionPhase::PHASE_4_GRIPPER_OPEN, true, "Starting Phase 4");
    
    if (arm == "LEFT") {
        sendExecutionMotionFeedback(goal_handle, action_info, action_comp, status,
            empty_action_info, empty_action_comp, g1_interfaces::msg::ExecuteStatus());
    } else {
        sendExecutionMotionFeedback(goal_handle, empty_action_info, empty_action_comp,
            g1_interfaces::msg::ExecuteStatus(), action_info, action_comp, status);
    }
    
    if (!callGripperService(arm, true)) {  // true = OPEN
        RCLCPP_ERROR(get_logger(), "[Phase 4] Gripper open failed");
        result.success = false;
        return result;
    }
    
    // ========== Phase 5: Place 离开 (仅 FULL 模式) ==========
    // FULL 模式: 使用 traj[5] (place LINEAR_SEG2) 从放置位置撤离
    RCLCPP_INFO(get_logger(), "[Phase 5] Place Retreat (FULL mode)");
    status = createExecuteStatus(ExecutionPhase::PHASE_5_PLACE_RETREAT, plan_info.object_info,
        "INFO: Execute Phase 5 - Place Retreat");
    
    // Debug 发布 (文档 2.9.1)
    publishDebugExecution(arm, plan_info, ExecutionPhase::PHASE_5_PLACE_RETREAT, true, "Starting Phase 5");
    
    if (arm == "LEFT") {
        sendExecutionMotionFeedback(goal_handle, action_info, action_comp, status,
            empty_action_info, empty_action_comp, g1_interfaces::msg::ExecuteStatus());
    } else {
        sendExecutionMotionFeedback(goal_handle, empty_action_info, empty_action_comp,
            g1_interfaces::msg::ExecuteStatus(), action_info, action_comp, status);
    }
    
    // Phase 5 轨迹: 使用 traj[5]
    {
        g1_interfaces::msg::TrajData phase5_traj;
        if (traj_execute_holder_.size() >= 6) {
            // 完整 6 段模式: 使用 traj[5]
            phase5_traj = traj_execute_holder_[5].data;
        }
        // 简化模式下跳过 Phase 5
        
        if (!phase5_traj.points.empty()) {
            auto exec_status = sendTrajWithRetry(arm, action_info, action_comp, phase5_traj);
            if (!exec_status.success) {
                status = createExecuteStatus(ExecutionPhase::PHASE_5_PLACE_RETREAT,
                    plan_info.object_info, "ERROR: Phase 5 execution failed", false);
                result.success = false;
                return result;
            }
        } else {
            RCLCPP_WARN(get_logger(), "[Phase 5] No trajectory available, skipping");
        }
    }
    
    // ========== Complete ==========
    status = createExecuteStatus(ExecutionPhase::PHASE_COMPLETE, plan_info.object_info,
        "INFO: All phases completed successfully");
    
    // Debug 发布 (文档 2.9.1)
    publishDebugExecution(arm, plan_info, ExecutionPhase::PHASE_COMPLETE, true, "All phases completed");
    
    result.success = true;
    // 单臂成功后清理执行用轨迹缓存，失败则保留以便重试
    eraseExecTrajByTrajId(plan_info.traj_id);
    RCLCPP_INFO(get_logger(), "[executeSingleArmPhases] %s arm completed", arm.c_str());
    
    return result;
}

std::pair<g1_interfaces::msg::ExecuteMsg, g1_interfaces::msg::ExecuteMsg>
G1MotionExecutor::executeDualArmPhases(
    const g1_interfaces::msg::PlanOneInfo& plan_info_a,
    const g1_interfaces::msg::PlanOneInfo& plan_info_b,
    const std::shared_ptr<GoalHandleExecutionMotion> goal_handle)
{
    g1_interfaces::msg::ExecuteMsg result_a, result_b;
    result_a.success = false;
    result_b.success = false;
    result_a.plan_info = plan_info_a;
    result_b.plan_info = plan_info_b;
    
    RCLCPP_INFO(get_logger(), "[executeDualArmPhases] Starting DUAL arm 5-phase workflow (V2.4: 14DOF)");
    
    // ========================================================================
    // V2.4: plan_info_a/b 仅用于定位物体信息和元数据
    // 轨迹从 multiArmExecTrajHolder 获取 (6 条 14DOF 融合轨迹)
    // ========================================================================
    
    // 构建 ActionInfo/ActionComp
    g1_interfaces::msg::ActionInfo action_info_a, action_info_b;
    uint32_t shared_op_id = generateOpId();
    action_info_a.scene_id = plan_info_a.action_info.scene_id;
    action_info_a.stage_id = plan_info_a.action_info.stage_id;
    action_info_a.op_id = shared_op_id;
    action_info_b.scene_id = plan_info_b.action_info.scene_id;
    action_info_b.stage_id = plan_info_b.action_info.stage_id;
    action_info_b.op_id = shared_op_id;

    g1_interfaces::msg::ActionComp action_comp;
    action_comp.type = plan_info_a.action_comp.type;
    action_comp.stage = "EXECUTE";
    action_comp.arm = "DUAL";
    
    const int32_t stage_id = plan_info_a.action_info.stage_id;
    const int32_t object_id_left = plan_info_a.object_info.object_id;
    
    // ========================================================================
    // 从 multiArmExecTrajHolder 获取 6 条 14DOF 轨迹
    // [0]: GRASP_FREE_SPACE (14DOF)
    // [1]: GRASP_LINEAR_SEG1 (14DOF) - offset → target
    // [2]: GRASP_LINEAR_SEG2 (14DOF) - target → offset
    // [3]: PLACE_FREE_SPACE (14DOF)
    // [4]: PLACE_LINEAR_SEG1 (14DOF) - offset → target
    // [5]: PLACE_LINEAR_SEG2 (14DOF) - target → offset
    // ========================================================================
    
    // V2.4: 使用专用的 14DOF 轨迹检索方法
    // 14DOF 轨迹存储使用特殊的 action_type 如 "GRASP_FREE_SPACE_14DOF"
    int parsed = parseDualArmTrajectories(stage_id, object_id_left);
    
    if (parsed < 6 || traj_execute_holder_.size() < 6) {
        RCLCPP_ERROR(get_logger(), 
            "[executeDualArmPhases] Insufficient 14DOF trajectory segments: got %zu, need 6",
            traj_execute_holder_.size());
        return {result_a, result_b};
    }
    
    RCLCPP_INFO(get_logger(), "[executeDualArmPhases] Found %zu 14DOF trajectory segments",
        traj_execute_holder_.size());
    
    // ========================================================================
    // Phase 1: 双臂 Grasp 接近 (traj[0] + traj[1])
    // ========================================================================
    {
        auto status_a = createExecuteStatus(ExecutionPhase::PHASE_1_GRASP_APPROACH, 
            plan_info_a.object_info, "INFO: Execute Phase 1 - Grasp Approach");
        auto status_b = createExecuteStatus(ExecutionPhase::PHASE_1_GRASP_APPROACH,
            plan_info_b.object_info, "INFO: Execute Phase 1 - Grasp Approach");
        sendExecutionMotionFeedback(goal_handle, action_info_a, action_comp, status_a,
            action_info_b, action_comp, status_b);
        
        // 融合 Phase 1 轨迹 (14DOF)
        auto phase1_traj = mergeTrajSegmentsFromHolder({0, 1}, traj_execute_holder_);
        
        if (phase1_traj.points.empty()) {
            RCLCPP_ERROR(get_logger(), "[executeDualArmPhases] Phase 1 empty trajectory");
            return {result_a, result_b};
        }

        // 发送 14DOF 融合轨迹
        auto exec_result = sendDualArmGoalWithRetry(
            action_info_a, action_info_b, action_comp, phase1_traj);
        
        if (!exec_result.success) {
            RCLCPP_ERROR(get_logger(), "[executeDualArmPhases] Phase 1 failed: %s",
                exec_result.info.c_str());
            return {result_a, result_b};
        }
    }
    
    // ========================================================================
    // Phase 2: 双臂 Gripper 关闭
    // ========================================================================
    {
        auto status_a = createExecuteStatus(ExecutionPhase::PHASE_2_GRIPPER_CLOSE,
            plan_info_a.object_info, "INFO: Execute Phase 2 - Gripper Close");
        auto status_b = createExecuteStatus(ExecutionPhase::PHASE_2_GRIPPER_CLOSE,
            plan_info_b.object_info, "INFO: Execute Phase 2 - Gripper Close");
        sendExecutionMotionFeedback(goal_handle, action_info_a, action_comp, status_a,
            action_info_b, action_comp, status_b);
        
        // 双臂 Gripper 关闭 (data=false)
        callGripperService("LEFT", false);
        callGripperService("RIGHT", false);
    }
    
    // ========================================================================
    // Phase 3: 双臂 Grasp 离开 + Place 接近 (traj[2] + traj[3] + traj[4])
    // ========================================================================
    {
        auto status_a = createExecuteStatus(ExecutionPhase::PHASE_3_RETREAT_AND_APPROACH,
            plan_info_a.object_info, "INFO: Execute Phase 3 - Retreat + Approach");
        auto status_b = createExecuteStatus(ExecutionPhase::PHASE_3_RETREAT_AND_APPROACH,
            plan_info_b.object_info, "INFO: Execute Phase 3 - Retreat + Approach");
        sendExecutionMotionFeedback(goal_handle, action_info_a, action_comp, status_a,
            action_info_b, action_comp, status_b);
        
        // 融合 Phase 3 轨迹 (14DOF)
        auto phase3_traj = mergeTrajSegmentsFromHolder({2, 3, 4}, traj_execute_holder_);
        
        if (phase3_traj.points.empty()) {
            RCLCPP_ERROR(get_logger(), "[executeDualArmPhases] Phase 3 empty trajectory");
            return {result_a, result_b};
        }

        // 发送 14DOF 融合轨迹
        auto exec_result = sendDualArmGoalWithRetry(
            action_info_a, action_info_b, action_comp, phase3_traj);
        
        if (!exec_result.success) {
            RCLCPP_ERROR(get_logger(), "[executeDualArmPhases] Phase 3 failed: %s",
                exec_result.info.c_str());
            return {result_a, result_b};
        }
    }
    
    // ========================================================================
    // Phase 4: 双臂 Gripper 打开
    // ========================================================================
    {
        auto status_a = createExecuteStatus(ExecutionPhase::PHASE_4_GRIPPER_OPEN,
            plan_info_a.object_info, "INFO: Execute Phase 4 - Gripper Open");
        auto status_b = createExecuteStatus(ExecutionPhase::PHASE_4_GRIPPER_OPEN,
            plan_info_b.object_info, "INFO: Execute Phase 4 - Gripper Open");
        sendExecutionMotionFeedback(goal_handle, action_info_a, action_comp, status_a,
            action_info_b, action_comp, status_b);
        
        // 双臂 Gripper 打开 (data=true)
        callGripperService("LEFT", true);
        callGripperService("RIGHT", true);
    }
    
    // ========================================================================
    // Phase 5: 双臂 Place 离开 (traj[5])
    // ========================================================================
    {
        auto status_a = createExecuteStatus(ExecutionPhase::PHASE_5_PLACE_RETREAT,
            plan_info_a.object_info, "INFO: Execute Phase 5 - Place Retreat");
        auto status_b = createExecuteStatus(ExecutionPhase::PHASE_5_PLACE_RETREAT,
            plan_info_b.object_info, "INFO: Execute Phase 5 - Place Retreat");
        sendExecutionMotionFeedback(goal_handle, action_info_a, action_comp, status_a,
            action_info_b, action_comp, status_b);
        
        // Phase 5 轨迹 (14DOF 单段)
        auto phase5_traj = traj_execute_holder_[5].data;
        
        if (phase5_traj.points.empty()) {
            RCLCPP_ERROR(get_logger(), "[executeDualArmPhases] Phase 5 empty trajectory");
            return {result_a, result_b};
        }

        // 发送 14DOF 融合轨迹
        auto exec_result = sendDualArmGoalWithRetry(
            action_info_a, action_info_b, action_comp, phase5_traj);
        
        if (!exec_result.success) {
            RCLCPP_ERROR(get_logger(), "[executeDualArmPhases] Phase 5 failed: %s",
                exec_result.info.c_str());
            return {result_a, result_b};
        }
    }
    
    // 完成
    RCLCPP_INFO(get_logger(), "[executeDualArmPhases] DUAL arm 14DOF execution completed successfully");
    result_a.success = true;
    result_b.success = true;
    
    // 清理轨迹 (multiArmExecTrajHolder 中的轨迹)
    // 使用 stage_id 清理该阶段所有轨迹
    clearExecHolderStage(stage_id);
    
    return {result_a, result_b};
}

g1_interfaces::msg::ExecuteStatus G1MotionExecutor::sendTrajWithRetry(
    const std::string& arm,
    const g1_interfaces::msg::ActionInfo& action_info,
    const g1_interfaces::msg::ActionComp& action_comp,
    const g1_interfaces::msg::TrajData& traj_data)
{
    g1_interfaces::msg::ExecuteStatus result;
    result.success = false;
    
    for (int retry = 0; retry <= cfg_max_retry_count_; ++retry) {
        if (retry > 0) {
            RCLCPP_WARN(get_logger(), "[sendTrajWithRetry] Retry %d/%d for %s arm",
                retry, cfg_max_retry_count_, arm.c_str());
        }
        
        // 发送轨迹
        if (arm == "LEFT") {
            result = sendLeftArmGoal(action_info, action_comp, traj_data);
        } else {
            result = sendRightArmGoal(action_info, action_comp, traj_data);
        }
        
        // 检查结果 (文档 5. 错误处理流程)
        if (result.success) {
            return result;
        }
        
        // 检查是否可重试
        if (result.retryable == "retryable") {
            RCLCPP_WARN(get_logger(), "[sendTrajWithRetry] Retryable error, will retry");
            continue;
        } else if (result.retryable == "cannot retry") {
            RCLCPP_ERROR(get_logger(), "[sendTrajWithRetry] Cannot retry, aborting");
            return result;
        } else {
            // "none" 或其他
            return result;
        }
    }
    
    RCLCPP_ERROR(get_logger(), "[sendTrajWithRetry] Max retries exceeded");
    return result;
}

// ============================================================================
// V3.2: 轨迹跳变检测和平滑处理
// ============================================================================
g1_interfaces::msg::TrajData G1MotionExecutor::smoothTrajectoryJumps(
    const g1_interfaces::msg::TrajData& traj)
{
    if (traj.points.size() < 2) {
        return traj;
    }
    
    g1_interfaces::msg::TrajData smoothed = traj;
    
    // V3.3: 跳变检测阈值 - 适配 HC 模式低速跟踪
    // 降低阈值以检测更小的跳变，确保轨迹平滑
    const double JUMP_THRESHOLD = cfg_jump_threshold_;
    const double MAX_VELOCITY = cfg_max_velocity_;
    const int MIN_INTERP_POINTS = cfg_min_interp_points_;
    
    bool has_jumps = false;
    std::vector<size_t> jump_indices;
    
    // 检测跳变
    for (size_t i = 1; i < traj.points.size(); ++i) {
        const auto& prev_pt = traj.points[i-1];
        const auto& curr_pt = traj.points[i];
        
        double prev_t = prev_pt.time_from_start.sec + prev_pt.time_from_start.nanosec * 1e-9;
        double curr_t = curr_pt.time_from_start.sec + curr_pt.time_from_start.nanosec * 1e-9;
        double dt = curr_t - prev_t;
        
        if (dt < 1e-6) dt = 0.01;  // 避免除零
        
        for (size_t j = 0; j < prev_pt.positions.size() && j < curr_pt.positions.size(); ++j) {
            double diff = std::abs(curr_pt.positions[j] - prev_pt.positions[j]);
            double velocity = diff / dt;
            
            if (diff > JUMP_THRESHOLD || velocity > MAX_VELOCITY) {
                has_jumps = true;
                jump_indices.push_back(i);
                RCLCPP_WARN(get_logger(), 
                    "[smoothTrajectoryJumps] Detected jump at point %zu, joint %zu: "
                    "diff=%.4f rad (%.2f°), velocity=%.2f rad/s",
                    i, j, diff, diff * 180.0 / M_PI, velocity);
                break;  // 一个点只记录一次
            }
        }
    }
    
    if (!has_jumps) {
        RCLCPP_INFO(get_logger(), "[smoothTrajectoryJumps] No jumps detected, trajectory OK");
        return traj;
    }
    
    // 对每个跳变点进行插值平滑
    RCLCPP_INFO(get_logger(), "[smoothTrajectoryJumps] Smoothing %zu jump points", jump_indices.size());
    
    std::vector<g1_interfaces::msg::TrajPoint> new_points;
    
    for (size_t i = 0; i < traj.points.size(); ++i) {
        // 检查是否是跳变点
        bool is_jump = std::find(jump_indices.begin(), jump_indices.end(), i) != jump_indices.end();
        
        if (is_jump && i > 0) {
            const auto& prev_pt = traj.points[i-1];
            const auto& curr_pt = traj.points[i];
            
            double prev_t = prev_pt.time_from_start.sec + prev_pt.time_from_start.nanosec * 1e-9;
            double curr_t = curr_pt.time_from_start.sec + curr_pt.time_from_start.nanosec * 1e-9;
            double dt = curr_t - prev_t;
            
            // 计算需要的插值点数
            double max_diff = 0.0;
            for (size_t j = 0; j < prev_pt.positions.size() && j < curr_pt.positions.size(); ++j) {
                double diff = std::abs(curr_pt.positions[j] - prev_pt.positions[j]);
                max_diff = std::max(max_diff, diff);
            }
            
            // 根据跳变大小计算插值点数，确保速度不超过限制
            int num_interp = std::max(MIN_INTERP_POINTS, 
                                      static_cast<int>(std::ceil(max_diff / (MAX_VELOCITY * 0.02))));  // 0.02s 控制周期
            
            RCLCPP_INFO(get_logger(), 
                "[smoothTrajectoryJumps] Inserting %d interpolation points at index %zu (max_diff=%.4f rad)",
                num_interp, i, max_diff);
            
            // 插入中间点
            for (int k = 1; k <= num_interp; ++k) {
                double alpha = static_cast<double>(k) / (num_interp + 1);
                double interp_t = prev_t + alpha * dt;
                
                g1_interfaces::msg::TrajPoint interp_pt;
                interp_pt.time_from_start.sec = static_cast<int32_t>(interp_t);
                interp_pt.time_from_start.nanosec = static_cast<uint32_t>((interp_t - interp_pt.time_from_start.sec) * 1e9);
                
                // 线性插值位置
                for (size_t j = 0; j < prev_pt.positions.size() && j < curr_pt.positions.size(); ++j) {
                    double pos = prev_pt.positions[j] * (1.0 - alpha) + curr_pt.positions[j] * alpha;
                    interp_pt.positions.push_back(pos);
                }
                
                // 线性插值速度（如果有）
                if (!prev_pt.velocities.empty() && !curr_pt.velocities.empty()) {
                    for (size_t j = 0; j < prev_pt.velocities.size() && j < curr_pt.velocities.size(); ++j) {
                        double vel = prev_pt.velocities[j] * (1.0 - alpha) + curr_pt.velocities[j] * alpha;
                        interp_pt.velocities.push_back(vel);
                    }
                }
                
                new_points.push_back(interp_pt);
            }
        }
        
        // 添加当前点
        new_points.push_back(traj.points[i]);
    }
    
    // 重新调整时间戳，保证轨迹时间单调递增
    if (new_points.size() > traj.points.size()) {
        // 获取原始总时长
        double total_duration = 0.0;
        if (!traj.points.empty()) {
            const auto& last = traj.points.back();
            total_duration = last.time_from_start.sec + last.time_from_start.nanosec * 1e-9;
        }
        
        // 按照插值点数量增加总时长
        double time_scale = static_cast<double>(new_points.size()) / traj.points.size();
        double new_duration = total_duration * time_scale;
        
        // 重新分配时间
        for (size_t i = 0; i < new_points.size(); ++i) {
            double new_t = (static_cast<double>(i) / (new_points.size() - 1)) * new_duration;
            new_points[i].time_from_start.sec = static_cast<int32_t>(new_t);
            new_points[i].time_from_start.nanosec = static_cast<uint32_t>((new_t - new_points[i].time_from_start.sec) * 1e9);
        }
        
        RCLCPP_INFO(get_logger(), 
            "[smoothTrajectoryJumps] Trajectory smoothed: %zu → %zu points, duration %.3f → %.3f s",
            traj.points.size(), new_points.size(), total_duration, new_duration);
    }
    
    smoothed.points = new_points;
    return smoothed;
}

g1_interfaces::msg::TrajData G1MotionExecutor::mergeTrajSegments(
    const std::vector<size_t>& segment_indices)
{
    return mergeTrajSegmentsFromHolder(segment_indices, traj_execute_holder_);
}

g1_interfaces::msg::TrajData G1MotionExecutor::mergeTrajSegmentsFromHolder(
    const std::vector<size_t>& segment_indices,
    const std::vector<TrajHolderEntry>& holder)
{
    g1_interfaces::msg::TrajData merged;
    
    // 融合轨迹段 - 将多个 holder[indices] 中的 points 合并
    // 注意：需要调整 time_from_start 使得轨迹时间连续
    
    double time_offset = 0.0;
    
    for (size_t idx : segment_indices) {
        if (idx < holder.size()) {
            const auto& seg = holder[idx];
            if (merged.joint_names.empty()) {
                merged.joint_names = seg.data.joint_names;
                merged.q_traj_start = seg.data.q_traj_start;
            }
            
            for (const auto& pt : seg.data.points) {
                auto new_pt = pt;
                // 调整时间戳
                double pt_time = pt.time_from_start.sec + pt.time_from_start.nanosec * 1e-9;
                double new_time = time_offset + pt_time;
                new_pt.time_from_start.sec = static_cast<int32_t>(new_time);
                new_pt.time_from_start.nanosec = static_cast<uint32_t>((new_time - new_pt.time_from_start.sec) * 1e9);
                merged.points.push_back(new_pt);
            }
            
            // 更新时间偏移
            if (!seg.data.points.empty()) {
                const auto& last_pt = seg.data.points.back();
                time_offset += last_pt.time_from_start.sec + last_pt.time_from_start.nanosec * 1e-9;
            }
            
            // 更新终点
            merged.q_traj_end = seg.data.q_traj_end;
        }
    }
    
    // V3.2: 跳变检测和平滑处理
    merged = smoothTrajectoryJumps(merged);
    
    // V3.3: 添加末端 Hold 点 - 让机器人有时间稳定到目标位置
    // 工程标准做法：在轨迹末尾添加一个静止点（速度=0），持续 hold_time
    const double HOLD_TIME = cfg_hold_time_;
    if (!merged.points.empty()) {
        const auto& last_pt = merged.points.back();
        double last_time = last_pt.time_from_start.sec + last_pt.time_from_start.nanosec * 1e-9;
        double hold_time = last_time + HOLD_TIME;
        
        g1_interfaces::msg::TrajPoint hold_pt;
        hold_pt.time_from_start.sec = static_cast<int32_t>(hold_time);
        hold_pt.time_from_start.nanosec = static_cast<uint32_t>((hold_time - hold_pt.time_from_start.sec) * 1e9);
        hold_pt.positions = last_pt.positions;  // 保持末端位置
        // 速度设为 0
        hold_pt.velocities.resize(last_pt.positions.size(), 0.0);
        
        merged.points.push_back(hold_pt);
        RCLCPP_DEBUG(get_logger(), "[mergeTrajSegments] Added hold point at t=%.3f s", hold_time);
    }
    
    return merged;
}

g1_interfaces::msg::ExecuteStatus
G1MotionExecutor::sendDualArmGoalWithRetry(
    const g1_interfaces::msg::ActionInfo& action_info_a,
    const g1_interfaces::msg::ActionInfo& action_info_b,
    const g1_interfaces::msg::ActionComp& action_comp,
    const g1_interfaces::msg::TrajData& traj_data)
{
    g1_interfaces::msg::ExecuteStatus result;
    result.success = false;
    
    for (int retry = 0; retry <= cfg_max_retry_count_; ++retry) {
        if (retry > 0) {
            RCLCPP_WARN(get_logger(), "[sendDualArmGoalWithRetry] Retry %d/%d",
                retry, cfg_max_retry_count_);
        }
        
        // V2.4: 发送 14DOF 融合轨迹
        result = sendDualArmGoal(action_info_a, action_info_b, action_comp, traj_data);
        
        // 检查结果
        if (result.success) {
            return result;
        }
        
        // 检查是否可重试
        if (result.retryable == "retryable") {
            RCLCPP_WARN(get_logger(), "[sendDualArmGoalWithRetry] Retryable error, will retry");
            continue;
        }
        
        // 不可重试
        RCLCPP_ERROR(get_logger(), "[sendDualArmGoalWithRetry] Cannot retry, aborting");
        return result;
    }
    
    RCLCPP_ERROR(get_logger(), "[sendDualArmGoalWithRetry] Max retries exceeded");
    return result;
}

// ============================================================================
// Action Client Helpers
// ============================================================================

g1_interfaces::msg::ExecuteStatus G1MotionExecutor::sendLeftArmGoal(
    const g1_interfaces::msg::ActionInfo& action_info,
    const g1_interfaces::msg::ActionComp& action_comp,
    const g1_interfaces::msg::TrajData& traj_data)
{
    g1_interfaces::msg::ExecuteStatus result;
    result.success = false;
    
    if (!left_arm_client_->wait_for_action_server(std::chrono::seconds(cfg_action_server_wait_timeout_))) {
        RCLCPP_ERROR(get_logger(), "LeftArm action server not available");
        result.info = "Action server not available";
        result.retryable = "cannot retry";
        return result;
    }
    
    auto goal = LeftArmAction::Goal();
    goal.header.stamp = now();
    goal.action_info = action_info;
    goal.action_comp = action_comp;
    goal.traj_data = traj_data;
    
    RCLCPP_INFO(get_logger(), "Sending LeftArm goal...");
    
    auto future = left_arm_client_->async_send_goal(goal);
    
    if (future.wait_for(std::chrono::seconds(cfg_action_goal_send_timeout_)) == std::future_status::timeout) {
        RCLCPP_ERROR(get_logger(), "LeftArm goal timed out");
        result.info = "Goal timed out";
        result.retryable = "retryable";
        return result;
    }
    
    auto goal_handle = future.get();
    if (!goal_handle) {
        RCLCPP_ERROR(get_logger(), "LeftArm goal rejected");
        result.info = "Goal rejected";
        result.retryable = "cannot retry";
        return result;
    }
    
    // 等待结果
    auto result_future = left_arm_client_->async_get_result(goal_handle);
    if (result_future.wait_for(std::chrono::seconds(cfg_action_result_wait_timeout_)) == std::future_status::timeout) {
        RCLCPP_ERROR(get_logger(), "LeftArm result timed out");
        result.info = "Result timed out";
        result.retryable = "retryable";
        return result;
    }
    
    auto wrapped_result = result_future.get();
    result = wrapped_result.result->execute_status;
    
    RCLCPP_INFO(get_logger(), "LeftArm completed: success=%d", result.success);
    
    return result;
}

g1_interfaces::msg::ExecuteStatus G1MotionExecutor::sendRightArmGoal(
    const g1_interfaces::msg::ActionInfo& action_info,
    const g1_interfaces::msg::ActionComp& action_comp,
    const g1_interfaces::msg::TrajData& traj_data)
{
    g1_interfaces::msg::ExecuteStatus result;
    result.success = false;
    
    if (!right_arm_client_->wait_for_action_server(std::chrono::seconds(cfg_action_server_wait_timeout_))) {
        RCLCPP_ERROR(get_logger(), "RightArm action server not available");
        result.info = "Action server not available";
        result.retryable = "cannot retry";
        return result;
    }
    
    auto goal = RightArmAction::Goal();
    goal.header.stamp = now();
    goal.action_info = action_info;
    goal.action_comp = action_comp;
    goal.traj_data = traj_data;
    
    RCLCPP_INFO(get_logger(), "Sending RightArm goal...");
    
    auto future = right_arm_client_->async_send_goal(goal);
    
    if (future.wait_for(std::chrono::seconds(cfg_action_goal_send_timeout_)) == std::future_status::timeout) {
        RCLCPP_ERROR(get_logger(), "RightArm goal timed out");
        result.info = "Goal timed out";
        result.retryable = "retryable";
        return result;
    }
    
    auto goal_handle = future.get();
    if (!goal_handle) {
        RCLCPP_ERROR(get_logger(), "RightArm goal rejected");
        result.info = "Goal rejected";
        result.retryable = "cannot retry";
        return result;
    }
    
    auto result_future = right_arm_client_->async_get_result(goal_handle);
    if (result_future.wait_for(std::chrono::seconds(cfg_action_result_wait_timeout_)) == std::future_status::timeout) {
        RCLCPP_ERROR(get_logger(), "RightArm result timed out");
        result.info = "Result timed out";
        result.retryable = "retryable";
        return result;
    }
    
    auto wrapped_result = result_future.get();
    result = wrapped_result.result->execute_status;
    
    RCLCPP_INFO(get_logger(), "RightArm completed: success=%d", result.success);
    
    return result;
}

g1_interfaces::msg::ExecuteStatus
G1MotionExecutor::sendDualArmGoal(
    const g1_interfaces::msg::ActionInfo& action_info_a,
    const g1_interfaces::msg::ActionInfo& action_info_b,
    const g1_interfaces::msg::ActionComp& action_comp,
    const g1_interfaces::msg::TrajData& traj_data)
{
    g1_interfaces::msg::ExecuteStatus result;
    result.success = false;
    
    if (!dual_arm_client_->wait_for_action_server(std::chrono::seconds(cfg_action_server_wait_timeout_))) {
        RCLCPP_ERROR(get_logger(), "DualArm action server not available");
        result.info = "Action server not available";
        result.retryable = "cannot retry";
        return result;
    }
    
    // V2.4: 使用新的 DualArm.action 格式 (单个 14DOF traj_data)
    auto goal = DualArmAction::Goal();
    goal.header.stamp = now();
    goal.action_info_a = action_info_a;
    goal.action_info_b = action_info_b;
    goal.action_comp = action_comp;
    goal.traj_data = traj_data;
    
    RCLCPP_INFO(get_logger(), "Sending DualArm goal (14DOF, %zu points)...",
        traj_data.points.size());
    
    auto future = dual_arm_client_->async_send_goal(goal);
    
    if (future.wait_for(std::chrono::seconds(cfg_action_goal_send_timeout_)) == std::future_status::timeout) {
        RCLCPP_ERROR(get_logger(), "DualArm goal timed out");
        result.info = "Goal timed out";
        result.retryable = "retryable";
        return result;
    }
    
    auto goal_handle = future.get();
    if (!goal_handle) {
        RCLCPP_ERROR(get_logger(), "DualArm goal rejected");
        result.info = "Goal rejected";
        result.retryable = "cannot retry";
        return result;
    }
    
    auto result_future = dual_arm_client_->async_get_result(goal_handle);
    if (result_future.wait_for(std::chrono::seconds(cfg_action_result_wait_timeout_)) == std::future_status::timeout) {
        RCLCPP_ERROR(get_logger(), "DualArm result timed out");
        result.info = "Result timed out";
        result.retryable = "retryable";
        return result;
    }
    
    auto wrapped_result = result_future.get();
    result = wrapped_result.result->execute_status;
    
    RCLCPP_INFO(get_logger(), "DualArm completed: success=%d", result.success);
    
    return result;
}

bool G1MotionExecutor::callGripperService(const std::string& arm, bool open) {
    // TODO: 未来支持独立左右 Gripper 服务时，根据 arm 选择不同的 service client
    // 例如: /left_gripper/set 和 /right_gripper/set
    // 目前使用统一的 /set_gripper 服务
    
    if (!gripper_service_client_->wait_for_service(std::chrono::seconds(cfg_action_server_wait_timeout_))) {
        RCLCPP_WARN(get_logger(), "/set_gripper not available, skipping");
        return true;
    }
    
    auto request = std::make_shared<SetBool::Request>();
    request->data = open;
    
    RCLCPP_INFO(get_logger(), "Calling /set_gripper for %s arm: %s", 
        arm.c_str(), open ? "OPEN" : "CLOSE");
    
    auto future = gripper_service_client_->async_send_request(request);
    
    if (future.wait_for(std::chrono::seconds(cfg_gripper_service_timeout_)) == std::future_status::timeout) {
        RCLCPP_ERROR(get_logger(), "/set_gripper timed out for %s arm", arm.c_str());
        return false;
    }
    
    auto response = future.get();
    RCLCPP_INFO(get_logger(), "Gripper %s %s: %s", 
        arm.c_str(), open ? "OPEN" : "CLOSE", response->message.c_str());
    
    return response->success;
}

// ============================================================================
// Utility Functions
// ============================================================================

bool G1MotionExecutor::isValidPlanInfo(const g1_interfaces::msg::PlanOneInfo& info) {
    return info.traj_id != 0 && info.object_info.object_id != 0;
}

bool G1MotionExecutor::waitForJointStates(const std::string& arm, int timeout_sec) {
    // 等待 joint_states 数据
    auto start_time = std::chrono::steady_clock::now();
    auto timeout = std::chrono::seconds(timeout_sec);
    
    while (rclcpp::ok()) {
        {
            std::lock_guard<std::mutex> lock(joint_state_mutex_);
            bool has_joints = false;
            if (arm == "LEFT") {
                has_joints = !q_current_left_.empty() && q_current_left_.size() >= 7;
            } else if (arm == "RIGHT") {
                has_joints = !q_current_right_.empty() && q_current_right_.size() >= 7;
            } else {
                // DUAL: 需要两边都有数据
                has_joints = !q_current_left_.empty() && q_current_left_.size() >= 7 &&
                            !q_current_right_.empty() && q_current_right_.size() >= 7;
            }
            
            if (has_joints) {
                return true;
            }
        }
        
        auto elapsed = std::chrono::steady_clock::now() - start_time;
        if (elapsed >= timeout) {
            RCLCPP_ERROR(get_logger(), 
                "[waitForJointStates] TIMEOUT (%d sec): No joint_states received for %s arm! "
                "Please ensure robot or simulation is publishing to /joint_states topic.",
                timeout_sec, arm.c_str());
            return false;
        }
        
        // 每秒打印等待信息
        static auto last_warn_time = std::chrono::steady_clock::now();
        if (std::chrono::steady_clock::now() - last_warn_time >= std::chrono::seconds(3)) {
            RCLCPP_WARN(get_logger(), 
                "[waitForJointStates] Waiting for joint_states for %s arm... "
                "(%.1f/%d sec)", arm.c_str(), 
                std::chrono::duration<double>(elapsed).count(), timeout_sec);
            last_warn_time = std::chrono::steady_clock::now();
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    return false;
}

std::vector<double> G1MotionExecutor::getCurrentJoints(const std::string& arm) {
    std::lock_guard<std::mutex> lock(joint_state_mutex_);
    
    std::vector<double> q_current;
    if (arm == "LEFT") {
        q_current = q_current_left_;
    } else {
        q_current = q_current_right_;
    }
    
    // 检查数据有效性 (不再使用默认值!)
    if (q_current.empty() || q_current.size() < 7) {
        RCLCPP_ERROR(get_logger(), 
            "[getCurrentJoints] CRITICAL: No valid joint states for %s arm! "
            "Call waitForJointStates() before planning.", arm.c_str());
        return {};  // 返回空向量，调用者需检查
    }
    
    // 打印当前关节角度 (帮助调试)
    RCLCPP_INFO(get_logger(), 
        "[getCurrentJoints] %s arm q_current: [%.3f, %.3f, %.3f, %.3f, %.3f, %.3f, %.3f]",
        arm.c_str(),
        q_current[0], q_current[1], q_current[2], q_current[3],
        q_current[4], q_current[5], q_current[6]);
    
    return q_current;
}

// ============================================================================
// PLACE 规划起点验证 (V2.5)
// ============================================================================

double G1MotionExecutor::computeJointMaxDiff(
    const std::vector<double>& q1, 
    const std::vector<double>& q2)
{
    if (q1.size() != q2.size() || q1.empty()) {
        return std::numeric_limits<double>::infinity();
    }
    
    double max_diff = 0.0;
    for (size_t i = 0; i < q1.size(); ++i) {
        double diff = std::abs(q1[i] - q2[i]);
        if (diff > max_diff) {
            max_diff = diff;
        }
    }
    return max_diff;
}

std::optional<std::vector<double>> G1MotionExecutor::getGraspExpectedQFinal(
    int32_t object_id,
    const std::string& arm)
{
    // 首先尝试从 oneArmExecTrajHolder 获取 (EVALUATE 阶段刚生成的)
    // 查找 GRASP_LINEAR (segment_type=2 即 SEG2: target → offset)
    // SEG2 的 q_traj_end = q_offset (GRASP 结束位置)
    
    auto& exec_holder = holder_manager_->oneArmExecTrajHolder();
    const auto& all_exec = exec_holder.getAllEntries();
    
    for (const auto& [traj_id, entry] : all_exec) {
        if (entry.getObjectId() != object_id) continue;
        
        // 检查 arm 匹配
        std::string entry_arm = entry.info.action_comp.arm;
        std::transform(entry_arm.begin(), entry_arm.end(), entry_arm.begin(), ::toupper);
        std::string arm_upper = arm;
        std::transform(arm_upper.begin(), arm_upper.end(), arm_upper.begin(), ::toupper);
        if (entry_arm != arm_upper) continue;
        
        // 检查是否是 GRASP_LINEAR 类型且 segment_type=2 (SEG2: target → offset)
        std::string action_type = entry.getActionType();
        std::transform(action_type.begin(), action_type.end(), action_type.begin(), ::toupper);
        
        bool is_grasp_linear = (action_type.find("GRASP") != std::string::npos && 
                                action_type.find("LINEAR") != std::string::npos);
        bool is_seg2 = (entry.comp.traj_segment.segment_type == 2);
        
        if (is_grasp_linear && is_seg2) {
            // q_traj_end 就是 GRASP 完成后应该到达的位置 (q_offset)
            if (!entry.data.q_traj_end.empty()) {
                RCLCPP_INFO(get_logger(), 
                    "[getGraspExpectedQFinal] Found GRASP_LINEAR SEG2 for object %d in execHolder",
                    object_id);
                return std::vector<double>(entry.data.q_traj_end.begin(), 
                                           entry.data.q_traj_end.end());
            }
        }
    }
    
    // 如果 execHolder 中没找到，尝试从 linearTrajHolder 获取 (INIT 阶段生成的)
    constexpr int32_t INIT_STAGE_ID = 1;
    auto all_linear = holder_manager_->linearTrajHolder().getByStage(INIT_STAGE_ID);
    
    for (const auto& entry : all_linear) {
        if (entry.getObjectId() != object_id) continue;
        
        // 检查 arm 匹配
        std::string entry_arm = entry.info.action_comp.arm;
        std::transform(entry_arm.begin(), entry_arm.end(), entry_arm.begin(), ::toupper);
        std::string arm_upper = arm;
        std::transform(arm_upper.begin(), arm_upper.end(), arm_upper.begin(), ::toupper);
        if (entry_arm != arm_upper) continue;
        
        // 检查是否是 GRASP 类型且 segment_type=2 (SEG2: target → offset)
        std::string action_type = entry.getActionType();
        std::transform(action_type.begin(), action_type.end(), action_type.begin(), ::toupper);
        
        bool is_grasp = (action_type.find("GRASP") != std::string::npos);
        bool is_seg2 = (entry.comp.traj_segment.segment_type == 2);
        
        if (is_grasp && is_seg2) {
            // q_traj_end 就是 GRASP 完成后应该到达的位置 (q_offset)
            if (!entry.data.q_traj_end.empty()) {
                RCLCPP_INFO(get_logger(), 
                    "[getGraspExpectedQFinal] Found GRASP_LINEAR SEG2 for object %d in linearTrajHolder",
                    object_id);
                return std::vector<double>(entry.data.q_traj_end.begin(), 
                                           entry.data.q_traj_end.end());
            }
        }
    }
    
    RCLCPP_WARN(get_logger(), 
        "[getGraspExpectedQFinal] Could not find GRASP_LINEAR SEG2 for object %d, arm=%s",
        object_id, arm.c_str());
    return std::nullopt;
}

G1MotionExecutor::PlaceStartValidation G1MotionExecutor::validatePlaceStart(
    const std::vector<double>& q_current,
    const std::vector<double>& q_expected,
    int32_t object_id)
{
    PlaceStartValidation result;
    
    // 计算最大差异 (弧度)
    double max_diff_rad = computeJointMaxDiff(q_current, q_expected);
    double max_diff_deg = max_diff_rad * 180.0 / M_PI;
    
    // 阈值定义 (弧度) — 从 YAML 配置加载 (单位: 度 → 弧度)
    const double THRESH_EXACT = cfg_place_thresh_exact_deg_ * M_PI / 180.0;
    const double THRESH_TOLERABLE = cfg_place_thresh_tolerable_deg_ * M_PI / 180.0;
    
    if (max_diff_rad < THRESH_EXACT) {
        // 差异 < 0.5°: 执行精确，使用当前实际位置
        result.valid = true;
        result.q_for_place = q_current;
        result.reason = "EXACT";
        RCLCPP_INFO(get_logger(), 
            "[validatePlaceStart] object %d: max_diff=%.2f° < 0.5° → using q_current (EXACT)",
            object_id, max_diff_deg);
    } 
    else if (max_diff_rad < THRESH_TOLERABLE) {
        // 差异 0.5°~3°: 轻微偏差，使用规划预期位置
        result.valid = true;
        result.q_for_place = q_expected;
        result.reason = "USE_EXPECTED";
        RCLCPP_WARN(get_logger(), 
            "[validatePlaceStart] object %d: max_diff=%.2f° (0.5°~3°) → using q_expected (slight deviation)",
            object_id, max_diff_deg);
    } 
    else {
        // 差异 > 3°: 差异过大，放弃此次规划
        result.valid = false;
        result.q_for_place.clear();
        result.reason = "SKIP";
        RCLCPP_ERROR(get_logger(), 
            "[validatePlaceStart] object %d: max_diff=%.2f° > 3° → SKIPPING PLACE planning (deviation too large)",
            object_id, max_diff_deg);
        RCLCPP_ERROR(get_logger(), 
            "  q_current:  [%.3f, %.3f, %.3f, %.3f, %.3f, %.3f, %.3f]",
            q_current[0], q_current[1], q_current[2], q_current[3],
            q_current[4], q_current[5], q_current[6]);
        RCLCPP_ERROR(get_logger(), 
            "  q_expected: [%.3f, %.3f, %.3f, %.3f, %.3f, %.3f, %.3f]",
            q_expected[0], q_expected[1], q_expected[2], q_expected[3],
            q_expected[4], q_expected[5], q_expected[6]);
    }
    
    return result;
}

std::string G1MotionExecutor::stateToString(ExecutorState state) {
    switch (state) {
        case ExecutorState::IDLE: return "IDLE";
        case ExecutorState::IK_SOLVING: return "IK_SOLVING";
        case ExecutorState::INIT_PLANNING: return "INIT_PLANNING";
        case ExecutorState::EVAL_PLANNING: return "EVAL_PLANNING";
        case ExecutorState::EXECUTING: return "EXECUTING";
        case ExecutorState::FINISHED: return "FINISHED";
        case ExecutorState::ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

void G1MotionExecutor::setState(ExecutorState state) {
    state_ = state;
    
    std_msgs::msg::String msg;
    msg.data = stateToString(state);
    pub_executor_status_->publish(msg);
}

void G1MotionExecutor::ensureStage(int32_t stage_id) {
    if (stage_id <= 0) {
        return;
    }
    if (last_stage_id_ != -1 && stage_id != last_stage_id_) {
        clearExecHolderStage(last_stage_id_);
        traj_execute_holder_.clear();
    }
    last_stage_id_ = stage_id;
}

void G1MotionExecutor::sendPlanMotionFeedback(
    const std::shared_ptr<GoalHandlePlanMotion> goal_handle,
    const g1_interfaces::msg::ActionInfo& action_info,
    const g1_interfaces::msg::ActionComp& action_comp,
    const g1_interfaces::msg::PlanStatus& plan_status)
{
    if (!goal_handle) return;
    
    auto feedback = std::make_shared<PlanMotionAction::Feedback>();
    feedback->header.stamp = now();
    feedback->action_info = action_info;
    feedback->action_comp = action_comp;
    feedback->plan_status = plan_status;
    
    goal_handle->publish_feedback(feedback);
}

void G1MotionExecutor::sendExecutionMotionFeedback(
    const std::shared_ptr<GoalHandleExecutionMotion> goal_handle,
    const g1_interfaces::msg::ActionInfo& action_info_a,
    const g1_interfaces::msg::ActionComp& action_comp_a,
    const g1_interfaces::msg::ExecuteStatus& status_a,
    const g1_interfaces::msg::ActionInfo& action_info_b,
    const g1_interfaces::msg::ActionComp& action_comp_b,
    const g1_interfaces::msg::ExecuteStatus& status_b)
{
    if (!goal_handle) return;
    
    auto feedback = std::make_shared<ExecutionMotionAction::Feedback>();
    feedback->header_a.stamp = now();
    feedback->action_info_a = action_info_a;
    feedback->action_comp_a = action_comp_a;
    feedback->execute_status_a = status_a;
    
    feedback->header_b.stamp = now();
    feedback->action_info_b = action_info_b;
    feedback->action_comp_b = action_comp_b;
    feedback->execute_status_b = status_b;
    
    goal_handle->publish_feedback(feedback);
}

std::string G1MotionExecutor::phaseToString(ExecutionPhase phase) {
    switch (phase) {
        case ExecutionPhase::PHASE_IDLE: return "IDLE";
        case ExecutionPhase::PHASE_1_GRASP_APPROACH: return "PHASE_1_GRASP_APPROACH";
        case ExecutionPhase::PHASE_2_GRIPPER_CLOSE: return "PHASE_2_GRIPPER_CLOSE";
        case ExecutionPhase::PHASE_3_RETREAT_AND_APPROACH: return "PHASE_3_RETREAT_AND_APPROACH";
        case ExecutionPhase::PHASE_4_GRIPPER_OPEN: return "PHASE_4_GRIPPER_OPEN";
        case ExecutionPhase::PHASE_5_PLACE_RETREAT: return "PHASE_5_PLACE_RETREAT";
        case ExecutionPhase::PHASE_COMPLETE: return "PHASE_COMPLETE";
        default: return "UNKNOWN";
    }
}

g1_interfaces::msg::ExecuteStatus G1MotionExecutor::createExecuteStatus(
    ExecutionPhase phase,
    const g1_interfaces::msg::ObjectInfo& object_info,
    const std::string& info,
    bool success)
{
    g1_interfaces::msg::ExecuteStatus status;
    status.current_phase = static_cast<uint8_t>(phase);
    status.object_info = object_info;
    status.info = info;
    status.success = success;
    status.time_use = 0.0f;
    status.retryable = success ? "none" : "retryable";
    return status;
}

g1_interfaces::msg::TrajData G1MotionExecutor::getTrajDataFromHolder(uint32_t traj_id)
{
    // 使用辅助方法从 oneArmExecTrajHolder 或 multiArmExecTrajHolder 获取轨迹
    auto entry = findExecTrajByTrajId(traj_id);
    
    if (entry) {
        return entry->data;
    }
    
    RCLCPP_WARN(get_logger(), "Trajectory %d not found in holder", traj_id);
    return g1_interfaces::msg::TrajData();
}

// ============================================================================
// Debug & CSV Export Functions (文档 2.9)
// ============================================================================

void G1MotionExecutor::publishDebugInit(
    const g1_interfaces::msg::ActionInfo& action_info,
    const g1_interfaces::msg::ActionComp& action_comp,
    const std::vector<g1_interfaces::msg::ObjectIKSorted>& ik_sorted,
    const std::vector<g1_interfaces::msg::PlanMsg>& plan_msgs)
{
    if (!debug_init_pub_) return;
    
    std::stringstream ss;
    ss << "{";
    ss << "\"timestamp\":\"" << getTimestamp() << "\",";
    ss << "\"stage\":\"INIT\",";
    ss << "\"scene_id\":" << action_info.scene_id << ",";
    ss << "\"stage_id\":" << action_info.stage_id << ",";
    ss << "\"arm\":\"" << escapeJson(action_comp.arm) << "\",";
    ss << "\"type\":\"" << escapeJson(action_comp.type) << "\",";
    ss << "\"ik_sorted_count\":" << ik_sorted.size() << ",";
    ss << "\"plan_msgs_count\":" << plan_msgs.size() << ",";
    ss << "\"ik_results\":[";
    
    for (size_t i = 0; i < ik_sorted.size() && i < 10; ++i) {
        if (i > 0) ss << ",";
        const auto& ik = ik_sorted[i];
        ss << "{";
        ss << "\"object_id\":" << ik.object_info.object_id << ",";
        ss << "\"arm\":\"" << escapeJson(ik.action_comp.arm) << "\",";
        ss << "\"ik_success\":" << (ik.ik_success ? "true" : "false") << ",";
        ss << "\"sort_cost\":" << std::fixed << std::setprecision(4) << ik.sort_cost << ",";
        ss << "\"grasp_target_variant\":\"" << escapeJson(ik.grasp_target_variant) << "\",";
        ss << "\"grasp_total_cost\":" << std::fixed << std::setprecision(4) << ik.grasp_total_cost << ",";
        ss << "\"place_target_variant\":\"" << escapeJson(ik.place_target_variant) << "\",";
        ss << "\"place_total_cost\":" << std::fixed << std::setprecision(4) << ik.place_total_cost;
        ss << "}";
    }
    ss << "]}";
    
    std_msgs::msg::String msg;
    msg.data = ss.str();
    debug_init_pub_->publish(msg);
}

void G1MotionExecutor::publishDebugEvaluate(
    const g1_interfaces::msg::ActionInfo& action_info,
    const g1_interfaces::msg::ActionComp& action_comp,
    const std::vector<g1_interfaces::msg::PlanMsg>& plan_msgs,
    const std::vector<g1_interfaces::msg::PlanOneInfo>& plan_infos)
{
    if (!debug_eval_pub_) return;
    
    std::stringstream ss;
    ss << "{";
    ss << "\"timestamp\":\"" << getTimestamp() << "\",";
    ss << "\"stage\":\"EVALUATE\",";
    ss << "\"scene_id\":" << action_info.scene_id << ",";
    ss << "\"stage_id\":" << action_info.stage_id << ",";
    ss << "\"arm\":\"" << escapeJson(action_comp.arm) << "\",";
    ss << "\"type\":\"" << escapeJson(action_comp.type) << "\",";
    ss << "\"plan_msgs_count\":" << plan_msgs.size() << ",";
    ss << "\"plan_infos_count\":" << plan_infos.size() << ",";
    ss << "\"plan_infos\":[";
    
    for (size_t i = 0; i < plan_infos.size() && i < 10; ++i) {
        if (i > 0) ss << ",";
        const auto& info = plan_infos[i];
        ss << "{";
        ss << "\"object_id\":" << info.object_info.object_id << ",";
        ss << "\"traj_id\":" << info.traj_id << ",";
        ss << "\"traj_planner\":\"" << escapeJson(info.traj_planner) << "\",";
        ss << "\"plan_time\":" << std::fixed << std::setprecision(4) << info.plan_time << ",";
        ss << "\"traj_distance\":" << std::fixed << std::setprecision(4) << info.traj_distance << ",";
        ss << "\"traj_duration\":" << std::fixed << std::setprecision(4) << info.traj_duration << ",";
        ss << "\"num_points\":" << info.num_points;
        ss << "}";
    }
    ss << "]}";
    
    std_msgs::msg::String msg;
    msg.data = ss.str();
    debug_eval_pub_->publish(msg);
}

void G1MotionExecutor::publishDebugExecution(
    const std::string& arm,
    const g1_interfaces::msg::PlanOneInfo& plan_info,
    ExecutionPhase phase,
    bool success,
    const std::string& message)
{
    if (!debug_exec_pub_) return;
    
    std::stringstream ss;
    ss << "{";
    ss << "\"timestamp\":\"" << getTimestamp() << "\",";
    ss << "\"arm\":\"" << escapeJson(arm) << "\",";
    ss << "\"object_id\":" << plan_info.object_info.object_id << ",";
    ss << "\"traj_id\":" << plan_info.traj_id << ",";
    ss << "\"phase\":\"" << phaseToString(phase) << "\",";
    ss << "\"phase_num\":" << static_cast<int>(phase) << ",";
    ss << "\"success\":" << (success ? "true" : "false") << ",";
    ss << "\"message\":\"" << escapeJson(message) << "\"";
    ss << "}";
    
    std_msgs::msg::String msg;
    msg.data = ss.str();
    debug_exec_pub_->publish(msg);
}

void G1MotionExecutor::exportIKInfoCSV(
    const std::vector<g1_interfaces::msg::ObjectIKSorted>& ik_sorted)
{
    if (ik_sorted.empty()) return;
    
    std::string filename = output_dir_ + "/init_ik_selected_" + getTimestamp() + ".csv";
    std::ofstream file(filename);
    
    if (!file.is_open()) {
        RCLCPP_WARN(get_logger(), "Failed to open CSV file: %s", filename.c_str());
        return;
    }
    
    // V4.1: 按 object_id 合并 GRASP 和 PLACE 行为一行
    // all_ik_sorted = grasp_result.object_ik_sorted + place_result.object_ik_sorted
    // 同一个 object_id 会出现两次 (一次 GRASP, 一次 PLACE)
    struct MergedRow {
        g1_interfaces::msg::ObjectIKSorted grasp;
        g1_interfaces::msg::ObjectIKSorted place;
        bool has_grasp = false;
        bool has_place = false;
    };
    std::map<int32_t, MergedRow> merged_map;
    
    for (const auto& ik : ik_sorted) {
        int32_t obj_id = ik.object_info.object_id;
        std::string type = ik.action_comp.type;
        std::transform(type.begin(), type.end(), type.begin(), ::toupper);
        
        if (type == "GRASP") {
            merged_map[obj_id].grasp = ik;
            merged_map[obj_id].has_grasp = true;
        } else if (type == "PLACE") {
            merged_map[obj_id].place = ik;
            merged_map[obj_id].has_place = true;
        } else {
            // BOTH or unknown — 单行直接输出 (已包含 grasp+place 字段)
            merged_map[obj_id].grasp = ik;
            merged_map[obj_id].has_grasp = true;
        }
    }
    
    // Helper: format joints
    auto formatJoints = [](const std::vector<double>& joints) -> std::string {
        if (joints.empty()) return "[]";
        std::ostringstream oss;
        oss << "[";
        for (size_t i = 0; i < joints.size(); ++i) {
            if (i > 0) oss << ";";
            oss << std::fixed << std::setprecision(4) << joints[i];
        }
        oss << "]";
        return oss.str();
    };
    
    // 写入表头 (V4.1: 每个 object 一行，同时包含 grasp + place)
    file << "timestamp,object_id,object_name,arm,ik_solve_mode,"
         << "grasp_ik_success,grasp_target_variant,grasp_total_cost,"
         << "grasp_cost_displ,grasp_cost_limit,grasp_cost_manip,grasp_cost_flip,"
         << "q_grasp_target,q_grasp_offset,"
         << "place_ik_success,place_target_variant,place_total_cost,"
         << "place_cost_displ,place_cost_limit,place_cost_manip,place_cost_flip,"
         << "q_place_target,q_place_offset,"
         << "sort_cost\n";
    
    // 写入合并数据
    for (const auto& [obj_id, row] : merged_map) {
        // 选取代表行获取公共信息
        const auto& rep = row.has_grasp ? row.grasp : row.place;
        
        file << getTimestamp() << ","
             << obj_id << ","
             << "\"" << rep.object_info.object_class.name << "\","
             << "\"" << rep.action_comp.arm << "\","
             << "\"" << ik_solve_mode_ << "\",";
        
        // GRASP 部分
        if (row.has_grasp) {
            const auto& g = row.grasp;
            file << (g.ik_success ? "true" : "false") << ","
                 << "\"" << g.grasp_target_variant << "\","
                 << std::fixed << std::setprecision(6) << g.grasp_total_cost << ","
                 << std::fixed << std::setprecision(4) << g.ik_grasp_target_comp.cost_displ << ","
                 << std::fixed << std::setprecision(4) << g.ik_grasp_target_comp.cost_limit << ","
                 << std::fixed << std::setprecision(4) << g.ik_grasp_target_comp.cost_manip << ","
                 << std::fixed << std::setprecision(4) << g.ik_grasp_target_comp.cost_flip << ","
                 << "\"" << formatJoints(std::vector<double>(g.q_grasp_target.begin(), g.q_grasp_target.end())) << "\","
                 << "\"" << formatJoints(std::vector<double>(g.q_grasp_offset.begin(), g.q_grasp_offset.end())) << "\",";
        } else {
            file << "false,\"\",0.0,0.0,0.0,0.0,0.0,\"[]\",\"[]\",";
        }
        
        // PLACE 部分
        if (row.has_place) {
            const auto& p = row.place;
            file << (p.ik_success ? "true" : "false") << ","
                 << "\"" << p.place_target_variant << "\","
                 << std::fixed << std::setprecision(6) << p.place_total_cost << ","
                 << std::fixed << std::setprecision(4) << p.ik_place_target_comp.cost_displ << ","
                 << std::fixed << std::setprecision(4) << p.ik_place_target_comp.cost_limit << ","
                 << std::fixed << std::setprecision(4) << p.ik_place_target_comp.cost_manip << ","
                 << std::fixed << std::setprecision(4) << p.ik_place_target_comp.cost_flip << ","
                 << "\"" << formatJoints(std::vector<double>(p.q_place_target.begin(), p.q_place_target.end())) << "\","
                 << "\"" << formatJoints(std::vector<double>(p.q_place_offset.begin(), p.q_place_offset.end())) << "\",";
        } else {
            file << "false,\"\",0.0,0.0,0.0,0.0,0.0,\"[]\",\"[]\",";
        }
        
        // sort_cost (grasp + place)
        double sort_cost = 0.0;
        if (row.has_grasp) sort_cost += row.grasp.grasp_total_cost;
        if (row.has_place) sort_cost += row.place.place_total_cost;
        file << std::fixed << std::setprecision(6) << sort_cost << "\n";
    }
    
    file.close();
    RCLCPP_INFO(get_logger(), "IK info exported to: %s (%zu objects merged from %zu entries)", 
                filename.c_str(), merged_map.size(), ik_sorted.size());
}

void G1MotionExecutor::exportTrajInfoCSV(
    const std::vector<g1_interfaces::msg::PlanOneInfo>& plan_infos)
{
    if (plan_infos.empty()) return;
    
    std::string filename = output_dir_ + "/evaluate_plan_summary_" + getTimestamp() + ".csv";
    std::ofstream file(filename);
    
    if (!file.is_open()) {
        RCLCPP_WARN(get_logger(), "Failed to open CSV file: %s", filename.c_str());
        return;
    }
    
    // Helper function to format joint vector as string
    auto formatJoints = [](const std::vector<double>& joints) -> std::string {
        if (joints.empty()) return "[]";
        std::ostringstream oss;
        oss << "[";
        for (size_t i = 0; i < joints.size(); ++i) {
            if (i > 0) oss << ";";
            oss << std::fixed << std::setprecision(4) << joints[i];
        }
        oss << "]";
        return oss.str();
    };
    
    // 写入表头 (V4.1: 增加 segment_type)
    file << "timestamp,object_id,object_name,arm,action_type,segment_type,"
         << "traj_id,traj_planner,plan_time,traj_distance,"
         << "traj_duration,max_velocity,avg_velocity,"
         << "max_acceleration,avg_acceleration,num_points,"
         << "q_start,q_end\n";
    
    // 写入数据
    for (const auto& info : plan_infos) {
        // 从 holder 获取 q_start 和 q_end
        std::vector<double> q_start, q_end;
        std::string seg_type_str = "";
        if (info.traj_id > 0) {
            auto entry = holder_manager_->oneArmExecTrajHolder().findByTrajId(info.traj_id);
            if (!entry) {
                entry = holder_manager_->multiArmExecTrajHolder().findByTrajId(info.traj_id);
            }
            if (!entry) {
                entry = holder_manager_->linearTrajHolder().findByTrajId(info.traj_id);
            }
            if (entry) {
                q_start = entry->data.q_traj_start;
                q_end = entry->data.q_traj_end;
                switch (entry->comp.traj_segment.segment_type) {
                    case g1_interfaces::msg::TrajSegment::FREE_SPACE: seg_type_str = "FREE_SPACE"; break;
                    case g1_interfaces::msg::TrajSegment::LINEAR_SEG1: seg_type_str = "LINEAR_SEG1"; break;
                    case g1_interfaces::msg::TrajSegment::LINEAR_SEG2: seg_type_str = "LINEAR_SEG2"; break;
                    default: seg_type_str = "UNKNOWN"; break;
                }
            }
        }
        
        file << getTimestamp() << ","
             << info.object_info.object_id << ","
             << "\"" << info.object_info.object_class.name << "\","
             << "\"" << info.action_comp.arm << "\","
             << "\"" << info.action_comp.type << "\","
             << "\"" << seg_type_str << "\","
             << info.traj_id << ","
             << "\"" << info.traj_planner << "\","
             << std::fixed << std::setprecision(6) << info.plan_time << ","
             << std::fixed << std::setprecision(6) << info.traj_distance << ","
             << std::fixed << std::setprecision(6) << info.traj_duration << ","
             << std::fixed << std::setprecision(6) << info.max_velocity << ","
             << std::fixed << std::setprecision(6) << info.avg_velocity << ","
             << std::fixed << std::setprecision(6) << info.max_acceleration << ","
             << std::fixed << std::setprecision(6) << info.avg_acceleration << ","
             << info.num_points << ","
             << "\"" << formatJoints(q_start) << "\","
             << "\"" << formatJoints(q_end) << "\"\n";
    }
    
    file.close();
    RCLCPP_INFO(get_logger(), "Trajectory info exported to: %s", filename.c_str());
}

void G1MotionExecutor::exportInitHolderCSV(const std::string& prefix)
{
    // Helper to format joints as semicolon-separated string
    auto formatJoints = [](const std::vector<double>& joints) -> std::string {
        if (joints.empty()) return "[]";
        std::ostringstream oss;
        oss << "[";
        for (size_t i = 0; i < joints.size(); ++i) {
            if (i > 0) oss << ";";
            oss << std::fixed << std::setprecision(4) << joints[i];
        }
        oss << "]";
        return oss.str();
    };
    
    // 导出 linearTrajHolder 中的轨迹
    std::string traj_filename = output_dir_ + "/" + prefix + "_cartesian_traj_" + getTimestamp() + ".csv";
    std::ofstream traj_file(traj_filename);
    
    if (!traj_file.is_open()) {
        RCLCPP_WARN(get_logger(), "[exportInitHolderCSV] Failed to open: %s", traj_filename.c_str());
        return;
    }
    
    // 表头
    traj_file << "timestamp,traj_id,object_id,object_name,arm,action_type,segment_type,"
              << "segment_name,pose_variant,traj_planner,plan_time,traj_distance,traj_duration,"
              << "num_points,q_start,q_end\n";
    
    auto& linear_holder = holder_manager_->linearTrajHolder();
    RCLCPP_INFO(get_logger(), "[exportInitHolderCSV] linearTrajHolder has %zu entries", 
                linear_holder.size());
    
    for (const auto& [traj_id, entry] : linear_holder.getAllEntries()) {
        std::string seg_type_str;
        switch (entry.comp.traj_segment.segment_type) {
            case g1_interfaces::msg::TrajSegment::FREE_SPACE: seg_type_str = "FREE_SPACE"; break;
            case g1_interfaces::msg::TrajSegment::LINEAR_SEG1: seg_type_str = "LINEAR_SEG1"; break;
            case g1_interfaces::msg::TrajSegment::LINEAR_SEG2: seg_type_str = "LINEAR_SEG2"; break;
            default: seg_type_str = "UNKNOWN(" + std::to_string(entry.comp.traj_segment.segment_type) + ")";
        }
        
        traj_file << getTimestamp() << ","
                  << traj_id << ","
                  << entry.info.object_info.object_id << ","
                  << "\"" << entry.info.object_info.object_class.name << "\","
                  << "\"" << entry.info.action_comp.arm << "\","
                  << "\"" << entry.info.action_comp.type << "\","
                  << "\"" << seg_type_str << "\","
                  << "\"" << entry.comp.segment_name << "\","
                  << "\"" << entry.pose_variant << "\","
                  << "\"" << entry.comp.traj_planner << "\","
                  << std::fixed << std::setprecision(6) << entry.comp.plan_time << ","
                  << std::fixed << std::setprecision(6) << entry.comp.traj_distance << ","
                  << std::fixed << std::setprecision(6) << entry.comp.traj_duration << ","
                  << entry.comp.num_points << ","
                  << "\"" << formatJoints(entry.data.q_traj_start) << "\","
                  << "\"" << formatJoints(entry.data.q_traj_end) << "\"\n";
    }
    
    traj_file.close();
    RCLCPP_INFO(get_logger(), "[exportInitHolderCSV] Exported to: %s", traj_filename.c_str());
}

void G1MotionExecutor::exportEvaluateHolderCSV(const std::string& arm_num, const std::string& prefix)
{
    auto formatJoints = [](const std::vector<double>& joints) -> std::string {
        if (joints.empty()) return "[]";
        std::ostringstream oss;
        oss << "[";
        for (size_t i = 0; i < joints.size(); ++i) {
            if (i > 0) oss << ";";
            oss << std::fixed << std::setprecision(4) << joints[i];
        }
        oss << "]";
        return oss.str();
    };
    
    auto& holder = (arm_num == "multi") 
        ? holder_manager_->multiArmExecTrajHolder() 
        : holder_manager_->oneArmExecTrajHolder();
    
    std::string holder_name = (arm_num == "multi") ? "multiArm" : "oneArm";
    std::string filename = output_dir_ + "/" + prefix + "_traj_holder_" + holder_name + "_" + getTimestamp() + ".csv";
    std::ofstream file(filename);
    
    if (!file.is_open()) {
        RCLCPP_WARN(get_logger(), "[exportEvaluateHolderCSV] Failed to open: %s", filename.c_str());
        return;
    }
    
    // 表头
    file << "timestamp,traj_id,object_id,object_name,arm,action_type,segment_type,"
         << "segment_name,pose_variant,stage_id,traj_planner,plan_time,traj_distance,traj_duration,"
         << "num_points,q_start,q_end\n";
    
    RCLCPP_INFO(get_logger(), "[exportEvaluateHolderCSV] %s has %zu entries", 
                holder_name.c_str(), holder.size());
    
    for (const auto& [traj_id, entry] : holder.getAllEntries()) {
        std::string seg_type_str;
        switch (entry.comp.traj_segment.segment_type) {
            case g1_interfaces::msg::TrajSegment::FREE_SPACE: seg_type_str = "FREE_SPACE"; break;
            case g1_interfaces::msg::TrajSegment::LINEAR_SEG1: seg_type_str = "LINEAR_SEG1"; break;
            case g1_interfaces::msg::TrajSegment::LINEAR_SEG2: seg_type_str = "LINEAR_SEG2"; break;
            default: seg_type_str = "UNKNOWN(" + std::to_string(entry.comp.traj_segment.segment_type) + ")";
        }
        
        file << getTimestamp() << ","
             << traj_id << ","
             << entry.info.object_info.object_id << ","
             << "\"" << entry.info.object_info.object_class.name << "\","
             << "\"" << entry.info.action_comp.arm << "\","
             << "\"" << entry.info.action_comp.type << "\","
             << "\"" << seg_type_str << "\","
             << "\"" << entry.comp.segment_name << "\","
             << "\"" << entry.pose_variant << "\","
             << entry.info.action_info.stage_id << ","
             << "\"" << entry.comp.traj_planner << "\","
             << std::fixed << std::setprecision(6) << entry.comp.plan_time << ","
             << std::fixed << std::setprecision(6) << entry.comp.traj_distance << ","
             << std::fixed << std::setprecision(6) << entry.comp.traj_duration << ","
             << entry.comp.num_points << ","
             << "\"" << formatJoints(entry.data.q_traj_start) << "\","
             << "\"" << formatJoints(entry.data.q_traj_end) << "\"\n";
    }
    
    file.close();
    RCLCPP_INFO(get_logger(), "[exportEvaluateHolderCSV] Exported to: %s", filename.c_str());
}

void G1MotionExecutor::exportFreeSpaceWaypointsCSV(const std::string& arm_num)
{
    auto& holder = (arm_num == "multi") 
        ? holder_manager_->multiArmExecTrajHolder() 
        : holder_manager_->oneArmExecTrajHolder();
    
    // 收集所有 FREE_SPACE 段
    std::vector<std::pair<int32_t, const TrajHolderEntry*>> free_entries;
    for (const auto& [traj_id, entry] : holder.getAllEntries()) {
        if (entry.comp.traj_segment.segment_type == g1_interfaces::msg::TrajSegment::FREE_SPACE) {
            free_entries.emplace_back(traj_id, &entry);
        }
    }
    
    if (free_entries.empty()) {
        RCLCPP_INFO(get_logger(), "[exportFreeSpaceWaypointsCSV] No FREE_SPACE trajectories found");
        return;
    }
    
    std::string filename = output_dir_ + "/evaluate_freespace_waypoints_" + getTimestamp() + ".csv";
    std::ofstream file(filename);
    if (!file.is_open()) {
        RCLCPP_WARN(get_logger(), "[exportFreeSpaceWaypointsCSV] Failed to open: %s", filename.c_str());
        return;
    }
    
    // 获取第一个轨迹的 joint_names 用于表头
    const auto& joint_names = free_entries[0].second->data.joint_names;
    int n_joints = static_cast<int>(joint_names.size());
    if (n_joints == 0) n_joints = 7;  // fallback
    
    // 表头: 元信息 + 轨迹点
    file << "traj_id,object_id,object_name,arm,action_type,traj_planner,"
         << "point_idx,time_from_start";
    for (int j = 0; j < n_joints; ++j) {
        std::string jname = (j < static_cast<int>(joint_names.size())) ? joint_names[j] : ("j" + std::to_string(j));
        file << "," << jname << "_pos";
    }
    for (int j = 0; j < n_joints; ++j) {
        std::string jname = (j < static_cast<int>(joint_names.size())) ? joint_names[j] : ("j" + std::to_string(j));
        file << "," << jname << "_vel";
    }
    for (int j = 0; j < n_joints; ++j) {
        std::string jname = (j < static_cast<int>(joint_names.size())) ? joint_names[j] : ("j" + std::to_string(j));
        file << "," << jname << "_acc";
    }
    file << "\n";
    
    // 数据行: 每个轨迹点一行
    int total_points = 0;
    for (const auto& [traj_id, entry_ptr] : free_entries) {
        const auto& entry = *entry_ptr;
        for (size_t i = 0; i < entry.data.points.size(); ++i) {
            const auto& pt = entry.data.points[i];
            double t = pt.time_from_start.sec + pt.time_from_start.nanosec * 1e-9;
            
            file << traj_id << ","
                 << entry.info.object_info.object_id << ","
                 << "\"" << entry.info.object_info.object_class.name << "\","
                 << "\"" << entry.info.action_comp.arm << "\","
                 << "\"" << entry.info.action_comp.type << "\","
                 << "\"" << entry.comp.traj_planner << "\","
                 << i << ","
                 << std::fixed << std::setprecision(6) << t;
            
            // positions
            for (int j = 0; j < n_joints; ++j) {
                file << ",";
                if (j < static_cast<int>(pt.positions.size()))
                    file << std::fixed << std::setprecision(6) << pt.positions[j];
            }
            // velocities
            for (int j = 0; j < n_joints; ++j) {
                file << ",";
                if (j < static_cast<int>(pt.velocities.size()))
                    file << std::fixed << std::setprecision(6) << pt.velocities[j];
                else
                    file << "0.0";
            }
            // accelerations
            for (int j = 0; j < n_joints; ++j) {
                file << ",";
                if (j < static_cast<int>(pt.accelerations.size()))
                    file << std::fixed << std::setprecision(6) << pt.accelerations[j];
                else
                    file << "0.0";
            }
            file << "\n";
            total_points++;
        }
    }
    
    file.close();
    RCLCPP_INFO(get_logger(), 
        "[exportFreeSpaceWaypointsCSV] Exported %d points from %zu FREE_SPACE trajectories to: %s",
        total_points, free_entries.size(), filename.c_str());
}

void G1MotionExecutor::exportExecuteHolderCSV(const std::string& prefix)
{
    auto formatJoints = [](const std::vector<double>& joints) -> std::string {
        if (joints.empty()) return "[]";
        std::ostringstream oss;
        oss << "[";
        for (size_t i = 0; i < joints.size(); ++i) {
            if (i > 0) oss << ";";
            oss << std::fixed << std::setprecision(4) << joints[i];
        }
        oss << "]";
        return oss.str();
    };
    
    std::string filename = output_dir_ + "/" + prefix + "_traj_segments_" + getTimestamp() + ".csv";
    std::ofstream file(filename);
    
    if (!file.is_open()) {
        RCLCPP_WARN(get_logger(), "[exportExecuteHolderCSV] Failed to open: %s", filename.c_str());
        return;
    }
    
    // 表头 (V4.1: 增加 plan_time, traj_distance)
    file << "timestamp,exec_order,traj_id,object_id,object_name,arm,action_type,segment_type,"
         << "pose_variant,traj_planner,plan_time,traj_distance,traj_duration,num_points,q_start,q_end\n";
    
    RCLCPP_INFO(get_logger(), "[exportExecuteHolderCSV] traj_execute_holder_ has %zu entries", 
                traj_execute_holder_.size());
    
    int exec_order = 0;
    for (const auto& entry : traj_execute_holder_) {
        std::string seg_type_str;
        switch (entry.comp.traj_segment.segment_type) {
            case g1_interfaces::msg::TrajSegment::FREE_SPACE: seg_type_str = "FREE_SPACE"; break;
            case g1_interfaces::msg::TrajSegment::LINEAR_SEG1: seg_type_str = "LINEAR_SEG1"; break;
            case g1_interfaces::msg::TrajSegment::LINEAR_SEG2: seg_type_str = "LINEAR_SEG2"; break;
            default: seg_type_str = "UNKNOWN(" + std::to_string(entry.comp.traj_segment.segment_type) + ")";
        }
        
        // 获取 traj_id
        int32_t traj_id = exec_order;
        
        file << getTimestamp() << ","
             << exec_order++ << ","
             << traj_id << ","
             << entry.info.object_info.object_id << ","
             << "\"" << entry.info.object_info.object_class.name << "\","
             << "\"" << entry.info.action_comp.arm << "\","
             << "\"" << entry.info.action_comp.type << "\","
             << "\"" << seg_type_str << "\","
             << "\"" << entry.pose_variant << "\","
             << "\"" << entry.comp.traj_planner << "\","
             << std::fixed << std::setprecision(6) << entry.comp.plan_time << ","
             << std::fixed << std::setprecision(6) << entry.comp.traj_distance << ","
             << std::fixed << std::setprecision(6) << entry.comp.traj_duration << ","
             << entry.comp.num_points << ","
             << "\"" << formatJoints(entry.data.q_traj_start) << "\","
             << "\"" << formatJoints(entry.data.q_traj_end) << "\"\n";
    }
    
    file.close();
    RCLCPP_INFO(get_logger(), "[exportExecuteHolderCSV] Exported to: %s", filename.c_str());
}

void G1MotionExecutor::debugPrintHolders(const std::string& stage_name)
{
    RCLCPP_INFO(get_logger(), "============================================================");
    RCLCPP_INFO(get_logger(), "[debugPrintHolders] Stage: %s", stage_name.c_str());
    RCLCPP_INFO(get_logger(), "============================================================");
    
    auto printHolder = [this](const std::string& name, const TrajHolder& holder) {
        RCLCPP_INFO(get_logger(), "  %s: %zu entries", name.c_str(), holder.size());
        for (const auto& [traj_id, entry] : holder.getAllEntries()) {
            std::string seg_type_str;
            switch (entry.comp.traj_segment.segment_type) {
                case g1_interfaces::msg::TrajSegment::FREE_SPACE: seg_type_str = "FREE"; break;
                case g1_interfaces::msg::TrajSegment::LINEAR_SEG1: seg_type_str = "SEG1"; break;
                case g1_interfaces::msg::TrajSegment::LINEAR_SEG2: seg_type_str = "SEG2"; break;
                default: seg_type_str = "?"; break;
            }
            double q0_start = entry.data.q_traj_start.empty() ? 0.0 : entry.data.q_traj_start[0];
            double q0_end = entry.data.q_traj_end.empty() ? 0.0 : entry.data.q_traj_end[0];
            RCLCPP_INFO(get_logger(), 
                "    traj_id=%d, obj=%d, type=%s, seg=%s, arm=%s, variant=%s, planner=%s, q0=[%.3f->%.3f]",
                traj_id, entry.info.object_info.object_id,
                entry.info.action_comp.type.c_str(), seg_type_str.c_str(),
                entry.info.action_comp.arm.c_str(),
                entry.pose_variant.c_str(),
                entry.comp.traj_planner.c_str(),
                q0_start, q0_end);
        }
    };
    
    printHolder("linearTrajHolder", holder_manager_->linearTrajHolder());
    printHolder("oneArmExecTrajHolder", holder_manager_->oneArmExecTrajHolder());
    printHolder("multiArmExecTrajHolder", holder_manager_->multiArmExecTrajHolder());
    
    // ikJointsHolder
    auto& ik_holder = holder_manager_->ikJointsHolder();
    RCLCPP_INFO(get_logger(), "  ikJointsHolder: %zu entries (stage=%d)", 
                ik_holder.size(), last_stage_id_);
    if (last_stage_id_ >= 0) {
        auto ik_entries = ik_holder.getSortedByCost(last_stage_id_);
        for (const auto& ike : ik_entries) {
            RCLCPP_INFO(get_logger(),
                "    q_sol_id=%d, obj=%d, arm=%s, type=%s, pose=%s/%s, cost=%.4f",
                ike.q_sol_id, ike.object_info.object_id,
                ike.action_comp.arm.c_str(),
                ike.action_comp.type.c_str(),
                ike.pose_type.c_str(),
                ike.pose_variant.c_str(),
                ike.cost.cost_total);
        }
    }
    
    RCLCPP_INFO(get_logger(), "============================================================");
}

}  // namespace executor
}  // namespace g1_motion

// ============================================================================
// Main
// ============================================================================

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    
    auto node = std::make_shared<g1_motion::executor::G1MotionExecutor>();
    
    if (!node->initialize()) {
        RCLCPP_ERROR(node->get_logger(), "Failed to initialize G1MotionExecutor");
        return 1;
    }
    
    RCLCPP_INFO(node->get_logger(), "G1MotionExecutor running...");
    rclcpp::spin(node);
    
    rclcpp::shutdown();
    return 0;
}
