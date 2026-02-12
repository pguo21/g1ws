// =======================================================================
//                        g1_seq_player_node.cpp
//
// 这是一个功能完整的ROS2节点，它融合了 g1_dual_arm_example 的业务逻辑
// 和 g1_low_level_example 的ROS2架构。
//
// 它的职责:
// 1. 从ROS参数服务器获取.seq文件路径。
// 2. 加载.seq文件中的轨迹数据。
// 3. 订阅 /lowstate 话题以获取机器人当前状态。
// 4. 通过一个500Hz的定时器，执行“先归零，后跟踪轨迹”的逻辑。
// 5. 将计算出的电机指令打包成 LowCmd 消息，发布到 /lowcmd 话题。
// =======================================================================

// C++ and System
#include <memory>
#include <string>
#include <vector>
#include <cmath>
#include <yaml-cpp/yaml.h>

// ROS2
#include "rclcpp/rclcpp.hpp"
#include "unitree_hg/msg/low_cmd.hpp"
#include "unitree_hg/msg/low_state.hpp"

// 引用自官方示例，用于计算CRC
#include "common/motor_crc_hg.h" 

// 别名，方便使用
using std::placeholders::_1;

// =======================================================================
//              来自 g1_dual_arm_example 的核心定义
// =======================================================================
const int G1_NUM_MOTOR = 29;

enum MotorType { GearboxS = 0, GearboxM = 1, GearboxL = 2 };
std::array<MotorType, G1_NUM_MOTOR> G1MotorType{
    GearboxM, GearboxM, GearboxM, GearboxL, GearboxS, GearboxS, GearboxM, GearboxM, GearboxM, GearboxL, GearboxS, GearboxS,
    GearboxM, GearboxS, GearboxS,
    GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS
};

float GetMotorKp(MotorType type) {
    switch (type) {
        case GearboxS: return 40;
        case GearboxM: return 40;
        case GearboxL: return 100;
        default: return 0;
    }
}

float GetMotorKd(MotorType type) {
    switch (type) {
        case GearboxS: return 1;
        case GearboxM: return 1;
        case GearboxL: return 1;
        default: return 0;
    }
}

// =======================================================================
//                       ROS2 节点类的定义
// =======================================================================

class G1SeqPlayerNode : public rclcpp::Node
{
public:
    G1SeqPlayerNode(const rclcpp::NodeOptions & options) : Node("g1_seq_player_node", options)
    {
        // 1. 从ROS参数服务器获取配置
        this->declare_parameter<std::string>("seq_filepath", "motion.seq");
        this->declare_parameter<double>("init_duration_sec", 3.0);
        
        std::string seq_filepath = this->get_parameter("seq_filepath").as_string();
	duration_ = this->get_parameter("init_duration_sec").as_double();

        // 2. 加载.seq文件 (来自 g1_dual_arm_example 的逻辑)
        if (!loadTrajectoryFromSeq(seq_filepath)) {
            RCLCPP_ERROR(this->get_logger(), "Node initialization failed: Could not load trajectory file.");
            // 让节点失效，阻止其进一步运行
            rclcpp::shutdown();
            return;
        }

        // 3. 创建ROS2的发布者和订阅者 (来自 g1_low_level_example 的架构)
        lowcmd_publisher_ = this->create_publisher<unitree_hg::msg::LowCmd>("/lowcmd", 10);
        lowstate_subscriber_ = this->create_subscription<unitree_hg::msg::LowState>(
            "lowstate", 10, std::bind(&G1SeqPlayerNode::lowStateCallback, this, _1));

        // 4. 创建一个500Hz的定时器来驱动主控制循环
        control_timer_ = this->create_wall_timer(
            std::chrono::milliseconds(2), std::bind(&G1SeqPlayerNode::controlCallback, this));
        
        RCLCPP_INFO(this->get_logger(), "G1 Sequence Player Node has started successfully.");
    }

private:
    // --- 成员函数 ---

    void lowStateCallback(const unitree_hg::msg::LowState::SharedPtr msg)
    {
        // 更新机器人内部状态，特别是电机位置，为归零阶段做准备
        mode_machine_ = msg->mode_machine;
        for (int i = 0; i < G1_NUM_MOTOR; i++) {
            current_motor_states_[i] = msg->motor_state[i];
        }
        
        // 第一次接收到状态时，锁定初始位置
        if (!is_initialized_) {
            for (int i=0; i < G1_NUM_MOTOR; ++i) {
                initial_motor_q_[i] = current_motor_states_[i].q;
            }
            is_initialized_ = true;
            RCLCPP_INFO(this->get_logger(), "Received first low state, initial position locked.");
        }
    }

    void controlCallback()
    {
        // 如果还未收到任何机器人状态，则不执行任何操作
        if (!is_initialized_) {
            RCLCPP_WARN_THROTTLE(this->get_logger(), *this->get_clock(), 5000, "Waiting for first /lowstate message...");
            return;
        }

        // --- 核心控制逻辑 (完全来自 g1_dual_arm_example 的 Control() 函数) ---
        time_ += control_dt_;
        unitree_hg::msg::LowCmd low_cmd_msg;
        low_cmd_msg.mode_machine = mode_machine_;
        low_cmd_msg.mode_pr = 0; // PR Mode

        // 阶段一：用 duration_ 秒的时间，从初始位置平滑过渡到零位
        if (time_ < duration_) {
            double ratio = std::min(std::max(time_ / duration_, 0.0), 1.0);
            for (int i = 0; i < G1_NUM_MOTOR; ++i) {
                low_cmd_msg.motor_cmd[i].q = (1.0 - ratio) * initial_motor_q_[i];
            }
        } 
        // 阶段二：跟踪从.seq文件加载的轨迹
        else {
            size_t frame_index = static_cast<size_t>((time_ - duration_) / control_dt_);
            // 循环播放
            if (frame_index >= frames_data_.size()) {
                RCLCPP_INFO(this->get_logger(), "Trajectory finished. Resetting to the beginning.");
                time_ = duration_; // 直接跳到轨迹播放的开始，也可以设置为0重新归零
                frame_index = 0;
            }

            // 先将所有关节目标设为0
            for(int i=0; i<G1_NUM_MOTOR; ++i) low_cmd_msg.motor_cmd[i].q = 0.0;
            
            // 再根据轨迹数据，只填充手臂关节的目标
            for (size_t i = 0; i < frames_data_[frame_index].size(); ++i) {
                int motor_id = 15 + i; // 手臂关节从ID 15开始
                if (motor_id < G1_NUM_MOTOR) {
                    low_cmd_msg.motor_cmd[motor_id].q = frames_data_[frame_index][i];
                }
            }
        }

        // 为所有电机设置统一的控制参数
        for (int i = 0; i < G1_NUM_MOTOR; ++i) {
            low_cmd_msg.motor_cmd[i].mode = 1; // 1:Enable
            low_cmd_msg.motor_cmd[i].kp = GetMotorKp(G1MotorType[i]);
            low_cmd_msg.motor_cmd[i].kd = GetMotorKd(G1MotorType[i]);
        }

        // 计算CRC并发布 (来自 g1_low_level_example 的架构)
        get_crc(low_cmd_msg);
        lowcmd_publisher_->publish(low_cmd_msg);
    }

    bool loadTrajectoryFromSeq(const std::string& filepath)
    {
        try {
            YAML::Node motion = YAML::LoadFile(filepath);
            auto frames = motion["components"][1]["frames"];
            for (const auto &frame : frames) {
                std::vector<double> frame_data;
                for (const auto &element : frame) {
                    frame_data.push_back(element.as<double>());
                }
                frames_data_.push_back(frame_data);
            }
            RCLCPP_INFO(this->get_logger(), "Successfully loaded %zu frames from '%s'", frames_data_.size(), filepath.c_str());
            return true;
        } catch (const std::exception &e) {
            RCLCPP_ERROR(this->get_logger(), "Failed to load or parse YAML file '%s': %s", filepath.c_str(), e.what());
            return false;
        }
    }

    // --- 成员变量 ---
    rclcpp::Publisher<unitree_hg::msg::LowCmd>::SharedPtr lowcmd_publisher_;
    rclcpp::Subscription<unitree_hg::msg::LowState>::SharedPtr lowstate_subscriber_;
    rclcpp::TimerBase::SharedPtr control_timer_;

    // 逻辑控制变量 (来自 g1_dual_arm_example)
    double time_ = 0.0;
    const double control_dt_ = 0.002; // 500Hz
    double duration_ = 3.0;
    std::vector<std::vector<double>> frames_data_;

    // 状态变量 (来自 g1_low_level_example)
    uint8_t mode_machine_ = 0;
    unitree_hg::msg::MotorState current_motor_states_[G1_NUM_MOTOR];
    double initial_motor_q_[G1_NUM_MOTOR];
    bool is_initialized_ = false;
};

// =======================================================================
//                           主函数入口
// =======================================================================
int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::NodeOptions options;
    options.automatically_declare_parameters_from_overrides(true);
    auto node = std::make_shared<G1SeqPlayerNode>(options);
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
