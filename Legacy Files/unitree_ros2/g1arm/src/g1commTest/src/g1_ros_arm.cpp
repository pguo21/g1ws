
#include "rclcpp/rclcpp.hpp"
#include <yaml-cpp/yaml.h>
#include <cmath> 
#include <vector>
#include <string>
#include <array>
#include <memory>
#include <thread>

// 添加DDS通道头文件
#include <unitree/robot/channel/channel_publisher.hpp>
#include <unitree/robot/channel/channel_subscriber.hpp>

// 添加IDL消息类型
#include <unitree/idl/hg/LowCmd_.hpp>
#include <unitree/idl/hg/LowState_.hpp>

#include "common/motor_crc_hg.h"

#define INFO_IMU 0        // Set 1 to info IMU states
#define INFO_MOTOR 0      // Set 1 to info motor states
#define HIGH_FREQ 1 // Set 1 to subscribe to low states with high frequencies (500Hz)

#include <unitree/robot/b2/motion_switcher/motion_switcher_client.hpp>
using namespace unitree::robot::b2;
using namespace unitree::common;
using namespace unitree::robot;

using std::placeholders::_1;
const int G1_NUM_MOTOR = 29;

// 定义DDS通道名称（与官方保持一致）
static const std::string HG_CMD_TOPIC = "rt/lowcmd";
static const std::string HG_STATE_TOPIC = "rt/lowstate";

enum MotorType { GearboxS = 0, GearboxM = 1, GearboxL = 2 };

std::array<MotorType, G1_NUM_MOTOR> G1MotorType{
    // legs
    GearboxM, GearboxM, GearboxM, GearboxL, GearboxS, GearboxS,
    GearboxM, GearboxM, GearboxM, GearboxL, GearboxS, GearboxS,
    // waist
    GearboxM, GearboxS, GearboxS,
    // arms
    GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS,
    GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS
};
enum PRorAB { PR = 0, AB = 1 };

enum G1JointIndex {
  /*LeftHipPitch = 0,
  LeftHipRoll = 1,
  LeftHipYaw = 2,
  LeftKnee = 3,
  LeftAnklePitch = 4,
  LeftAnkleB = 4,
  LeftAnkleRoll = 5,
  LeftAnkleA = 5,
  RightHipPitch = 6,
  RightHipRoll = 7,
  RightHipYaw = 8,
  RightKnee = 9,
  RightAnklePitch = 10,
  RightAnkleB = 10,
  RightAnkleRoll = 11,
  RightAnkleA = 11,
  WaistYaw = 12,
  WaistRoll = 13,        // NOTE INVALID for g1 23dof/29dof with waist locked
  WaistA = 13,           // NOTE INVALID for g1 23dof/29dof with waist locked
  WaistPitch = 14,       // NOTE INVALID for g1 23dof/29dof with waist locked
  WaistB = 14,           // NOTE INVALID for g1 23dof/29dof with waist locked
  */
  LeftShoulderPitch = 15,
  LeftShoulderRoll = 16,
  LeftShoulderYaw = 17,
  LeftElbow = 18,
  LeftWristRoll = 19,
  LeftWristPitch = 20,   // NOTE INVALID for g1 23dof
  LeftWristYaw = 21,     // NOTE INVALID for g1 23dof
  RightShoulderPitch = 22,
  RightShoulderRoll = 23,
  RightShoulderYaw = 24,
  RightElbow = 25,
  RightWristRoll = 26,
  RightWristPitch = 27,  // NOTE INVALID for g1 23dof
  RightWristYaw = 28     // NOTE INVALID for g1 23dof
};

//控制增益查询函数, 给不同尺寸减速器的关节电机分配合适的控制参数
// 速度增益，控制响应中的阻尼
float GetMotorKp(MotorType type) {
  switch (type) {
    // 阻抗小
    case GearboxS:
      return 40;
    case GearboxM:
      return 40;
    
    // 阻抗大、Kp高
    case GearboxL:
      return 100;
    default:
      return 0;
  }
}

// 位置刚度
float GetMotorKd(MotorType type) {
  switch (type) {
    case GearboxS:
      return 1;
    case GearboxM:
      return 1;
    case GearboxL:
      return 1;
    default:
      return 0;
  }
}

class DualArmControllerNode : public rclcpp::Node{
    public:
        DualArmControllerNode() : 
            Node("dual_arm_controller_node"),
            time_(0.0),
            control_dt_(0.002), // 500Hz
            timer_dt_(static_cast<int>(control_dt_ * 1000)), // 转换为毫秒
            duration_(3.0), // 初始化阶段持续3秒
            mode_(PR),
            mode_machine_(0),
            state_received_(false)
        {
            // 初始化DDS通道 - 关键变化
            InitChannel();
            
            // 加载G1 行为库
            RCLCPP_INFO(this->get_logger(), "Loading behavior library...");
            loadBehaviorLibrary("motion_test");

            // The timer is set to 500 Hz, and bind to DualArmControllerNode::Control function
            timer_ = this->create_wall_timer(
                std::chrono::milliseconds(timer_dt_), 
                std::bind(&DualArmControllerNode::Control, this));
            RCLCPP_INFO(this->get_logger(), "Loading behavior library...");
            loadBehaviorLibrary("motion_test");

            msc.reset(new MotionSwitcherClient());
            msc->SetTimeout(5.0F);
            msc->Init();

            /*Shut down  motion control-related service*/
            while(queryMotionStatus())
            {
                std::cout << "Try to deactivate the motion control-related service." << std::endl;
                int32_t ret = msc->ReleaseMode(); 
                if (ret == 0) {
                    std::cout << "ReleaseMode succeeded." << std::endl;
                } else {
                    std::cout << "ReleaseMode failed. Error code: " << ret << std::endl;
                }
                sleep(5);
            }

            // 初次确认一次（跳出循环意味着 motion 已为空）
            {
                std::string f,m;
                int32_t r = msc->CheckMode(f,m);
                if(r==0){
                    if(m.empty())
                        RCLCPP_INFO(this->get_logger(), "[MotionSwitcher] RELEASED after init (form=%s)", f.c_str());
                    else
                        RCLCPP_WARN(this->get_logger(), "[MotionSwitcher] STILL OCCUPIED form=%s motion=%s (unexpected)", f.c_str(), m.c_str());
                }else{
                    RCLCPP_WARN(this->get_logger(), "[MotionSwitcher] CheckMode failed ret=%d", r);
                }
            }

            // 周期状态监测：每秒查询一次，只有状态变化才打印
            last_motion_name_ = "__INIT__"; // 强制首次打印
            status_timer_ = this->create_wall_timer(
                std::chrono::seconds(1),
                std::bind(&DualArmControllerNode::MotionStatusMonitor, this));
        
        }
        
        ~DualArmControllerNode(){
            // 安全退出：确保解除资源
            if(lowcmd_publisher_){
                lowcmd_publisher_.reset();
            }
            if(lowstate_subscriber_){
                lowstate_subscriber_.reset();
            }
        }

    private:
        double time_;
        double control_dt_ ; 
        int timer_dt_;
        double duration_;    // 某个阶段的持续时间  [3 s]
        PRorAB mode_;        // 控制模式（姿态控制 PR or 顺应控制 AB）
        uint8_t mode_machine_;  // 机器人系统状态标志（如动作使能等）
        
        std::shared_ptr<MotionSwitcherClient> msc;

        //存储多关节在多个时间点上的轨迹点，一帧数据29个关节，外层容器表示多帧
        std::vector<std::vector<double>> frames_data_; 

        // DDS通道替代ROS2发布者/订阅者 - 关键变化
        ChannelPublisherPtr<LowCmd_> lowcmd_publisher_;  
        ChannelSubscriberPtr<LowState_> lowstate_subscriber_;
        
        // 保留ROS2定时器用于周期控制
        rclcpp::TimerBase::SharedPtr timer_;
        rclcpp::TimerBase::SharedPtr status_timer_;
        
        // 状态存储变量
        bool state_received_;
        std::string last_motion_name_;
        
        // DDS消息类型 - 关键变化
        LowCmd_ dds_low_cmd;
        LowState_ dds_low_state;
        
        // 存储解析后的状态，与原代码兼容
        float motor_q[G1_NUM_MOTOR];
        float motor_dq[G1_NUM_MOTOR];
        float imu_rpy[3];
        
        // 增加一个标志位，确保我们在收到第一次状态信息后才开始控制
        bool state_received_ = false; 

        // MotionSwitcher 状态监控
        rclcpp::TimerBase::SharedPtr status_timer_;
        std::string last_motion_name_;

        // 初始化DDS通道 - 新增方法
        void InitChannel(){
            // 创建DDS发布者，发布到"rt/lowcmd" - 关键变化
            lowcmd_publisher_.reset(new ChannelPublisher<LowCmd_>(HG_CMD_TOPIC));
            
            // 创建DDS订阅者，订阅"rt/lowstate" - 关键变化
            lowstate_subscriber_.reset(new ChannelSubscriber<LowState_>(
                HG_STATE_TOPIC,
                [this](const LowState_& state) {
                    this->LowStateHandler(state);
                }
            ));
            
            // 初始化DDS消息
            dds_low_cmd.mode_pr() = PR;
            dds_low_cmd.mode_machine() = 0;
            
            for (int i = 0; i < G1_NUM_MOTOR; i++) {
                dds_low_cmd.motor_cmd()[i].mode() = 0;
                dds_low_cmd.motor_cmd()[i].q() = 0;
                dds_low_cmd.motor_cmd()[i].dq() = 0;
                dds_low_cmd.motor_cmd()[i].tau() = 0;
                dds_low_cmd.motor_cmd()[i].kp() = 0;
                dds_low_cmd.motor_cmd()[i].kd() = 0;
                
                // 初始化状态变量
                motor_q[i] = 0.0f;
                motor_dq[i] = 0.0f;
            }
            
            for (int i = 0; i < 3; i++) {
                imu_rpy[i] = 0.0f;
            }
            
            RCLCPP_INFO(this->get_logger(), "DDS channels initialized");
        }

        // 加载文件：BLIB_DIR + behavior_name + ".seq"
        void loadBehaviorLibrary(std::string behavior_name) {
            try {
                std::string resource_dir = BLIB_DIR;   
                std::string file_path = resource_dir + behavior_name + ".seq";
                std::cout << "Loading file: " << file_path << std::endl;
                
                YAML::Node motion = YAML::LoadFile(file_path);  // YAML树结构
                
                if (!motion["components"] || motion["components"].size() < 2) {
                    std::cerr << "Error: Invalid YAML structure - components missing or insufficient" << std::endl;
                    return;
                }
                
                std::string content = motion["components"][1]["content"].as<std::string>(); // 打印出这个行为的描述内容
                int num_parts = motion["components"][1]["num_parts"].as<int>();             // 打印关节数量, 通常29个DOF
                std::cout << "BehaviorName: " << behavior_name + ".seq\n";
                std::cout << content << " with " << num_parts << "\n";
                auto frames = motion["components"][1]["frames"];                            // frames：二维数组，每一项是一个关节空间下的关键帧姿态

                // 外层遍历所有帧，内层读取每一帧中的每个关节角度，存frames_data_，作为后续插值控制的输入
                // frames_data_[i][j] == 第 i 帧中第 j 个关节的角度值
                for (const auto &frame : frames) {
                    std::vector<double> frame_data;
                    for (const auto &element : frame) {
                        frame_data.push_back(element.as<double>());
                    }
                    frames_data_.push_back(frame_data);
                }
                
                if (frames_data_.empty()) {
                    std::cerr << "Error: No frames loaded from YAML file" << std::endl;
                    return;
                }
                
                std::cout << frames_data_.size() << " knots with " << frames_data_[0].size()
                << " DOF\n";
                
            } catch (const std::exception& e) {
                std::cerr << "Error loading behavior library: " << e.what() << std::endl;
            }
        }

        void ReportRPY() {
            if (!state_received_)
            {
            // 如果还没有收到数据，可以直接返回，不执行任何操作
                return;
            }
            RCLCPP_INFO(this->get_logger(), "RPY: [roll: %.3f, pitch: %.3f, yaw: %.3f]",
                    this->imu.rpy[0], 
                    this->imu.rpy[1], 
                    this->imu.rpy[2]);
        }

        // DDS状态处理 - 改为接收DDS消息
        void LowStateHandler(const LowState_& state) {
            state_received_ = true;
            
            // 更新模式
            mode_machine_ = state.mode_machine();
            
            // 更新电机状态
            for (int i = 0; i < G1_NUM_MOTOR; ++i) {
                if (i < state.motor_state().size()) {
                    motor_q[i] = state.motor_state()[i].q();
                    motor_dq[i] = state.motor_state()[i].dq();
                }
            }
            
            // 更新IMU状态
            if (state.imu_state().rpy().size() >= 3) {
                for (int i = 0; i < 3; ++i) {
                    imu_rpy[i] = state.imu_state().rpy()[i];
                }
            }
            
            if (INFO_MOTOR) {
                RCLCPP_INFO(this->get_logger(), "Motor 0 q: %f", motor_q[0]);
            }
            if (INFO_IMU) {
                RCLCPP_INFO(this->get_logger(), "IMU roll: %f", imu_rpy[0]);
            }
        }

        void Control(){
            // 如果还没收到状态，就直接退出，不做任何控制
            if (!state_received_){
                return; 
            }

            // 更新DDS消息的系统状态
            dds_low_cmd.mode_pr() = this->mode_;
            dds_low_cmd.mode_machine() = this->mode_machine_;

            time_ += control_dt_; // 增加时间计数
            
            if (time_ < duration_){
                // 阶段1: 初始化，机器人归零
                for (int i = 0; i < G1_NUM_MOTOR; ++i) {
                    double ratio = clamp(time_ / duration_, 0.0, 1.0);
                    double q_des = 0.0;
                    
                    // 直接将结果写入DDS命令消息
                    dds_low_cmd.motor_cmd()[i].mode() = 1;  // 1:Enable, 0:Disable
                    dds_low_cmd.motor_cmd()[i].tau() = 0.0;
                    // 从motor_q获取当前位置，进行插值
                    dds_low_cmd.motor_cmd()[i].q() = (q_des - motor_q[i]) * ratio + motor_q[i];
                    dds_low_cmd.motor_cmd()[i].dq() = 0.0;
                    dds_low_cmd.motor_cmd()[i].kp() = GetMotorKp(G1MotorType[i]);
                    dds_low_cmd.motor_cmd()[i].kd() = GetMotorKd(G1MotorType[i]);
                }
            } else {
                // 阶段2: 跟踪离线轨迹
                size_t frame_index = static_cast<size_t>((time_ - duration_) / control_dt_);
                if (frame_index >= frames_data_.size()) {
                    // 轨迹播放完毕，重置时间，实现循环
                    time_ = 0.0;
                    // 使用 frame_index = 0 保证在重置的这一帧仍有有效指令
                    frame_index = 0; 
                }

                if (frame_index % 100 == 0) {
                    RCLCPP_INFO(this->get_logger(), "Frame Index: %zu", frame_index);
                }
                
                // 默认情况下，所有电机保持不动（可以设为当前位置或0）
                for (int i = 0; i < G1_NUM_MOTOR; ++i) {
                    dds_low_cmd.motor_cmd()[i].mode() = 1;
                    dds_low_cmd.motor_cmd()[i].q() = 0.0; // 非手臂关节保持0位
                    dds_low_cmd.motor_cmd()[i].dq() = 0.0;
                    dds_low_cmd.motor_cmd()[i].tau() = 0.0;
                    dds_low_cmd.motor_cmd()[i].kp() = GetMotorKp(G1MotorType[i]);
                    dds_low_cmd.motor_cmd()[i].kd() = GetMotorKd(G1MotorType[i]);
                }
                }
                
                // 默认情况下，所有电机保持不动（可以设为当前位置或0）
                for (int i = 0; i < G1_NUM_MOTOR; ++i) {
                    low_command.motor_cmd[i].mode = 1;
                    low_command.motor_cmd[i].q = 0.0; // 非手臂关节保持0位
                    low_command.motor_cmd[i].dq = 0.0;
                    low_command.motor_cmd[i].tau = 0.0;
                    low_command.motor_cmd[i].kp = GetMotorKp(G1MotorType[i]);
                    low_command.motor_cmd[i].kd = GetMotorKd(G1MotorType[i]);
                }
                
                // 只更新手臂关节的目标
                for (int i = 15; i < G1_NUM_MOTOR; ++i) {
                    size_t index_in_frame = i - 15; // 轨迹文件中的索引从0开始
                    if (frame_index < frames_data_.size() && index_in_frame < frames_data_[frame_index].size()) {
                        dds_low_cmd.motor_cmd()[i].q() = frames_data_[frame_index][index_in_frame];
                    } else if (frame_index < frames_data_.size()) {
                        RCLCPP_ERROR(this->get_logger(), "index_in_frame %zu out of range %zu", index_in_frame, frames_data_[frame_index].size());
                    }
                }
            }

            // 计算CRC校验码
            unitree::common::get_crc(dds_low_cmd);
            
            // 通过DDS通道发布指令 - 关键变化
            lowcmd_publisher_->Write(dds_low_cmd);
        }

        double clamp(double value, double low, double high) 
        {
        if (value < low) return low;
        if (value > high) return high;
        return value;
        }
        
        std::string queryServiceName(std::string form,std::string name)
        {
            if(form == "0")
            {
                if(name == "normal" ) return "sport_mode"; 
                if(name == "ai" ) return "ai_sport"; 
                if(name == "advanced" ) return "advanced_sport"; 
            }
            else
            {
                if(name == "ai-w" ) return "wheeled_sport(go2W)"; 
                if(name == "normal-w" ) return "wheeled_sport(b2W)";
            }
            return "";
        }

        int queryMotionStatus()
        {
            std::string robotForm,motionName;
            int motionStatus;
            int32_t ret = msc->CheckMode(robotForm,motionName);
            if (ret == 0) {
                std::cout << "CheckMode succeeded." << std::endl;
            } else {
                std::cout << "CheckMode failed. Error code: " << ret << std::endl;
            }
            if(motionName.empty())
            {
                std::cout << "The motion control-related service is deactivated." << std::endl;
                motionStatus = 0;
            }
            else
            {
                std::string serviceName = queryServiceName(robotForm,motionName);
                std::cout << "Service: "<< serviceName<< " is activate" << std::endl;
                motionStatus = 1;
            }
            return motionStatus;
        }

        void MotionStatusMonitor(){
            if(!msc) return;
            std::string f,m; 
            int32_t r = msc->CheckMode(f,m);
            if(r!=0){
                if(last_motion_name_ != "__ERR__"){
                    RCLCPP_WARN(this->get_logger(), "[MotionSwitcher] CheckMode error ret=%d", r);
                    last_motion_name_ = "__ERR__";
                }
                return;
            }
            // 统一表示空闲为 <FREE>
            std::string cur = m.empty() ? std::string("<FREE>") : m;
            if(cur != last_motion_name_){
                if(m.empty())
                    RCLCPP_INFO(this->get_logger(), "[MotionSwitcher] Status change -> RELEASED (form=%s)", f.c_str());
                else
                    RCLCPP_INFO(this->get_logger(), "[MotionSwitcher] Status change -> OCCUPIED form=%s motion=%s", f.c_str(), m.c_str());
                last_motion_name_ = cur;
            }
        }

};


int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<DualArmControllerNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
