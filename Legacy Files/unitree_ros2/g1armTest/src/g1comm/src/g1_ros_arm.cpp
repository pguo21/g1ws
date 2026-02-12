
#include "rclcpp/rclcpp.hpp"
#include "unitree_hg/msg/low_cmd.hpp"
#include "unitree_hg/msg/low_state.hpp"
#include "unitree_hg/msg/motor_cmd.hpp"
#include "common/motor_crc_hg.h"

#include <yaml-cpp/yaml.h>
#include <cmath> 
#include <vector>
#include <string>
#include <array>

#include <memory> // C++ 智能指针与线程安全同步机制


#define INFO_IMU 0        // Set 1 to info IMU states
#define INFO_MOTOR 0      // Set 1 to info motor states
#define HIGH_FREQ 1 // Set 1 to subscribe to low states with high frequencies (500Hz)

#include <unitree/robot/b2/motion_switcher/motion_switcher_client.hpp>
using namespace unitree::robot::b2;
using namespace unitree::common;
using namespace unitree::robot;

using std::placeholders::_1;
const int G1_NUM_MOTOR = 29;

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
            state_received_(false),
            release_ok_(false),
            first_state_captured_(false)
        {
            auto topic_name = "lf/lowstate";
            if (HIGH_FREQ){
                topic_name = "lowstate";
            }

            // The suber  callback function is bind to DualArmControllerNode::topic_callback
            lowstate_subscriber_ = this->create_subscription<unitree_hg::msg::LowState>(
                topic_name, 100, std::bind(&DualArmControllerNode::LowStateHandler, this, _1));
            // the lowcmd_publisher_ is set to subscribe "/lowcmd" topic
            lowcmd_publisher_ = this->create_publisher<unitree_hg::msg::LowCmd>("/lowcmd", 100);

            // The timer is set to 500 Hz, and bind to DualArmControllerNode::Control function
            timer_ = this->create_wall_timer(
                std::chrono::milliseconds(timer_dt_), 
                std::bind(&DualArmControllerNode::Control, this));
            
            // 加载G1 行为库
            RCLCPP_INFO(this->get_logger(), "Loading behavior library...");
            loadBehaviorLibrary("motion_test");

            msc.reset(new MotionSwitcherClient());
            msc->SetTimeout(5.0F);
            msc->Init();

            /* 尝试释放高层运动模式 (上限次数) */
            const int MAX_RELEASE_ATTEMPTS = 6; // 6*2s = 12s
            for(int attempt=1; attempt<=MAX_RELEASE_ATTEMPTS; ++attempt){
                int occupied = queryMotionStatus();
                if(occupied==0){
                    RCLCPP_INFO(this->get_logger(), "[Release] Already free before attempt %d", attempt);
                    release_ok_ = true;
                    break;
                }
                RCLCPP_INFO(this->get_logger(), "[Release] Attempt %d: sending ReleaseMode()", attempt);
                int32_t ret = msc->ReleaseMode();
                if(ret!=0){
                    RCLCPP_WARN(this->get_logger(), "[Release] ReleaseMode ret=%d", ret);
                }
                std::this_thread::sleep_for(std::chrono::seconds(2));
            }
            if(!release_ok_){
                // 最后再确认一次
                if(queryMotionStatus()==0){
                    release_ok_ = true;
                } else {
                    RCLCPP_ERROR(this->get_logger(), "[Release] Failed to free motion after max attempts; will NOT send arm motion");
                }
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

            // 低状态接收超时检测 (5 秒)
            lowstate_watchdog_timer_ = this->create_wall_timer(
                std::chrono::seconds(5),
                std::bind(&DualArmControllerNode::LowStateWatchdog, this));
        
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

        rclcpp::TimerBase::SharedPtr timer_;                                             // ROS2 timer
        rclcpp::Publisher<unitree_hg::msg::LowCmd>::SharedPtr lowcmd_publisher_;         // ROS2 Publisher
        rclcpp::Subscription<unitree_hg::msg::LowState>::SharedPtr lowstate_subscriber_; // ROS2 Subscriber
        unitree_hg::msg::LowCmd low_command;                                             // Unitree hg lowcmd message
        unitree_hg::msg::IMUState imu;                                                   // Unitree hg IMU message
        unitree_hg::msg::MotorState motor[G1_NUM_MOTOR];                               // Unitree hg motor state message
        
        // 增加一个标志位，确保我们在收到第一次状态信息后才开始控制
    bool state_received_ = false; 
    bool release_ok_ = false;          // Release 是否成功
    bool first_state_captured_ = false; // 是否已保存初始姿态
    std::array<double,G1_NUM_MOTOR> initial_q_{}; // 初始关节角

        // MotionSwitcher 状态监控
    rclcpp::TimerBase::SharedPtr status_timer_;
    rclcpp::TimerBase::SharedPtr lowstate_watchdog_timer_;
        std::string last_motion_name_;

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

        // 解析机器人状态（回调函数），处理每一帧从 G1 发来的状态数据：电机位置/速度，IMU 姿态/角速度，机器人模式状态 mode_machine_
        void LowStateHandler(const unitree_hg::msg::LowState::SharedPtr msg) {

            state_received_ = true;
            
            // 检查数组长度
            if (msg->motor_state.size() < G1_NUM_MOTOR) {
                RCLCPP_ERROR(this->get_logger(), "motor_state size %zu < G1_NUM_MOTOR %d", 
                            msg->motor_state.size(), G1_NUM_MOTOR);
                return;
            }
            // get motor state
            for (int i = 0; i < G1_NUM_MOTOR; ++i) {
                this->motor[i] = msg->motor_state[i];
            }
            if(!first_state_captured_){
                for(int i=0;i<G1_NUM_MOTOR;++i){
                    initial_q_[i] = motor[i].q;
                }
                first_state_captured_ = true;
                RCLCPP_INFO(this->get_logger(), "Captured initial joint positions (motor[15]=%.3f)", initial_q_[15]);
            }
            /*if (INFO_MOTOR)
            {
                // Info motor states
                // q: angluar (rad)
                // dq: angluar velocity (rad/s)
                // ddq: angluar acceleration (rad/(s^2))
                // tau_est: Estimated external torque
                for (int i = 0; i < G1_NUM_MOTOR; i++)
                {
                    motor[i] = msg->motor_state[i];
                    RCLCPP_INFO(this->get_logger(), "Motor state -- num: %d; q: %f; dq: %f; ddq: %f; tau: %f",
                                i, motor[i].q, motor[i].dq, motor[i].ddq, motor[i].tau_est);
                }
            }*/
            
            // get imu state
            this->imu = msg->imu_state;
            /*if (INFO_IMU)
            {
                // Info IMU states
                // RPY euler angle(ZYX order respected to body frame)
                // Quaternion
                // Gyroscope (raw data)
                // Accelerometer (raw data)
                RCLCPP_INFO(this->get_logger(), "Euler angle -- roll: %f; pitch: %f; yaw: %f", imu.rpy[0], imu.rpy[1], imu.rpy[2]);
                RCLCPP_INFO(this->get_logger(), "Quaternion -- qw: %f; qx: %f; qy: %f; qz: %f",
                            imu.quaternion[0], imu.quaternion[1], imu.quaternion[2], imu.quaternion[3]);
                RCLCPP_INFO(this->get_logger(), "Gyroscope -- wx: %f; wy: %f; wz: %f", imu.gyroscope[0], imu.gyroscope[1], imu.gyroscope[2]);
                RCLCPP_INFO(this->get_logger(), "Accelerometer -- ax: %f; ay: %f; az: %f",
                            imu.accelerometer[0], imu.accelerometer[1], imu.accelerometer[2]);
            }*/

            // update mode machine
            this->mode_machine_ = msg->mode_machine;
            if (INFO_MOTOR) {
                RCLCPP_INFO(this->get_logger(), "Motor 0 q: %f", this->motor[0].q);
            }
            if (INFO_IMU) {
                RCLCPP_INFO(this->get_logger(), "IMU roll: %f", this->imu.rpy[0]);
            }
        }

        void Control(){

            // 如果还没收到状态，就直接退出，不做任何控制
            if (!state_received_){
                return; 
            }
            if(!release_ok_){
                // 未成功释放则不发送有意义控制，保持空
                return;
            }

            low_command.mode_pr = this->mode_;
            low_command.mode_machine = this->mode_machine_;

            time_ += control_dt_; // 增加时间计数
            
            // 所有关节默认禁用
            for(int i=0;i<G1_NUM_MOTOR;++i){
                low_command.motor_cmd[i].mode = 0; // disable others
                low_command.motor_cmd[i].q = 0.0;
                low_command.motor_cmd[i].dq = 0.0;
                low_command.motor_cmd[i].tau = 0.0;
                low_command.motor_cmd[i].kp = 0.0;
                low_command.motor_cmd[i].kd = 0.0;
            }

            // 只测试左肩俯仰 (索引15) 正弦运动
            double amp = 0.3;     // 0.3 rad
            double freq = 0.2;    // 0.2 Hz
            double phase_time = std::max(0.0, time_ - duration_); // 初始化阶段后开始动
            double q_target;
            if(time_ < duration_){
                // 初始化阶段：从当前初始角度平滑到 0
                double ratio = clamp(time_/duration_, 0.0,1.0);
                q_target = (0.0 - motor[15].q)*ratio + motor[15].q; // 渐进到0
            } else {
                q_target = amp * std::sin(2*M_PI*freq*phase_time);
            }
            low_command.motor_cmd[15].mode = 1; // enable
            low_command.motor_cmd[15].q = q_target;
            low_command.motor_cmd[15].dq = 0.0;
            low_command.motor_cmd[15].tau = 0.0;
            low_command.motor_cmd[15].kp = GetMotorKp(G1MotorType[15]);
            low_command.motor_cmd[15].kd = GetMotorKd(G1MotorType[15]);

            // 发送指令：计算CRC校验码
            get_crc(low_command); 

            // 通过ROS2发布者发布指令
            lowcmd_publisher_->publish(low_command);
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

        void LowStateWatchdog(){
            if(!state_received_){
                RCLCPP_ERROR(this->get_logger(), "[Watchdog] No lowstate received in 5s, check network interface & source env & eno1 correctness");
            }
            // 只触发一次后关闭 watchdog 定时器
            if(lowstate_watchdog_timer_){
                lowstate_watchdog_timer_->cancel();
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
