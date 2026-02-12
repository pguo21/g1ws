/********************************************************************************/
/*********************** 功能区1：头文件引入 ***************************************/
/********************************************************************************/
#include <yaml-cpp/yaml.h> // 用于读取YAML配置文件，可能未在此文件中实际使用
#include <cmath> 

// C++ 智能指针与线程安全同步机制
#include <memory>
#include <mutex>
#include <shared_mutex>

// DDS
#include <unitree/robot/channel/channel_publisher.hpp>
#include <unitree/robot/channel/channel_subscriber.hpp>

// IDL
#include <unitree/idl/hg/LowCmd_.hpp>    // 下发低级控制指令
#include <unitree/idl/hg/LowState_.hpp>  // 电机反馈
#include <unitree/robot/b2/motion_switcher/motion_switcher_client.hpp> // Unitree 提供的运动控制切换接口

using namespace unitree::robot::b2;

// 宏定义和常量：定义控制指令与状态反馈的 DDS 话题名称， 将通过这些 topic 与 G1 通信
static const std::string HG_CMD_TOPIC = "rt/lowcmd";
static const std::string HG_STATE_TOPIC = "rt/lowstate";  
using namespace unitree::common;
using namespace unitree::robot;
const int G1_NUM_MOTOR = 29;
/********************************************************************************/


/********************************************************************************/
// 一个通用线程安全数据缓冲类，使用 共享读锁 / 独占写锁（shared_mutex）防止数据冲突
/********************************************************************************/
template <typename T>
class DataBuffer {
 public:
  void SetData(const T &newData) {
    std::unique_lock<std::shared_mutex> lock(mutex);
    data = std::make_shared<T>(newData);
  }

  std::shared_ptr<const T> GetData() {
    std::shared_lock<std::shared_mutex> lock(mutex);
    return data ? data : nullptr;
  }

  void Clear() {
    std::unique_lock<std::shared_mutex> lock(mutex);
    data = nullptr;
  }

 private:
  std::shared_ptr<T> data;
  std::shared_mutex mutex;
};
/********************************************************************************/


/********************************************************************************/
// 一些关于机器人本体状态的数据结构
/********************************************************************************/
// IMU状态
struct ImuState {
  std::array<float, 3> rpy = {};
  std::array<float, 3> omega = {};
};

// 电机控制命令
struct MotorCommand {
  std::array<float, G1_NUM_MOTOR> q_target = {};    // 目标位置
  std::array<float, G1_NUM_MOTOR> dq_target = {};   // 目标速度
  std::array<float, G1_NUM_MOTOR> kp = {};          // 阻抗控制增益
  std::array<float, G1_NUM_MOTOR> kd = {};
  std::array<float, G1_NUM_MOTOR> tau_ff = {};      // 前馈力矩
};
// 电机状态反馈
struct MotorState {
  std::array<float, G1_NUM_MOTOR> q = {};           // 当前实际位置
  std::array<float, G1_NUM_MOTOR> dq = {};          // 当前实际速度
};
/********************************************************************************/


/********************************************************************************/
// G1各电机的类型表 & 电机枚举 
/********************************************************************************/
enum MotorType { GearboxS = 0, GearboxM = 1, GearboxL = 2 };

// G1每个电机的类型表：6x2腿部 + 3个腰部 + 14个手臂（7x2）
std::array<MotorType, G1_NUM_MOTOR> G1MotorType{
    // clang-format off
    // legs
    GearboxM, GearboxM, GearboxM, GearboxL, GearboxS, GearboxS,
    GearboxM, GearboxM, GearboxM, GearboxL, GearboxS, GearboxS,
    // waist
    GearboxM, GearboxS, GearboxS,
    // arms
    GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS,
    GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS, GearboxS
    // clang-format on
};

enum PRorAB { PR = 0, AB = 1 };

// 关节名称枚举，忽略腿部关节
enum G1JointValidIndex {
  LeftShoulderPitch = 15,
  LeftShoulderRoll = 16,
  LeftShoulderYaw = 17,
  LeftElbow = 18,
  LeftWristRoll = 19,
  LeftWristPitch = 20,
  LeftWristYaw = 21,
  RightShoulderPitch = 22,
  RightShoulderRoll = 23,
  RightShoulderYaw = 24,
  RightElbow = 25,
  RightWristRoll = 26,
  RightWristPitch = 27,
  RightWristYaw = 28
};
/********************************************************************************/


/********************************************************************************/
// 底层的通讯安全：CRC32 校验函数
/*****************************************************************************/
inline uint32_t Crc32Core(uint32_t *ptr, uint32_t len) {
  uint32_t xbit = 0;
  uint32_t data = 0;
  uint32_t CRC32 = 0xFFFFFFFF;
  const uint32_t dwPolynomial = 0x04c11db7;
  for (uint32_t i = 0; i < len; i++) {
    xbit = 1 << 31;
    data = ptr[i];
    for (uint32_t bits = 0; bits < 32; bits++) {
      if (CRC32 & 0x80000000) {
        CRC32 <<= 1;
        CRC32 ^= dwPolynomial;
      } else
        CRC32 <<= 1;
      if (data & xbit) CRC32 ^= dwPolynomial;

      xbit >>= 1;
    }
  }
  return CRC32;
};
/*****************************************************************************/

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
/*************************************************************************************************/
/*************************************************************************************************/
// 修改部分

class G1Example {
 private:
  double time_;
  double control_dt_;  // 控制时间间隔 [2ms]
  double duration_;    // 某个阶段的持续时间  [3 s]
  PRorAB mode_;        // 控制模式（姿态控制 PR or 顺应控制 AB）
  uint8_t mode_machine_;  // 机器人系统状态标志（如动作使能等）
  std::vector<std::vector<double>> frames_data_; //存储多关节在多个时间点上的轨迹点，每个 std::vector<double>表示一帧数据（29个关节），外层容器表示多帧

  // 多线程场景下缓存机器人状态与控制命令
  DataBuffer<MotorState> motor_state_buffer_;       
  DataBuffer<MotorCommand> motor_command_buffer_;   
  DataBuffer<ImuState> imu_state_buffer_;

  // DDS 发布订阅组件，unitree_hg::msg::dds_::LowCmd_ 和 LowState_ 是IDL 定义的 ROS2 消息类型
  ChannelPublisherPtr<unitree_hg::msg::dds_::LowCmd_> lowcmd_publisher_;
  ChannelSubscriberPtr<unitree_hg::msg::dds_::LowState_> lowstate_subscriber_;
  ThreadPtr command_writer_ptr_, control_thread_ptr_;     // Unitree 提供的线程包装类指针【定时写入控制命令（高频）, 控制逻辑或状态更新（低频或周期性控制）】

  std::shared_ptr<MotionSwitcherClient> msc; // msc是控制系统的“动作模式管理器”，请求 G1 从一个“模式”切换到另一个

 public:
  G1Example(std::string networkInterface)
    // 1.初始化成员变量，设置默认控制参数
      : time_(0.0),
        control_dt_(0.002), // 500Hz  
        duration_(3.0),
        mode_(PR),
        mode_machine_(0) {

    // 2.初始化 DDS 通信工厂，用户传入的字符串，指定你要使用的网卡名称
    ChannelFactory::Instance()->Init(0, networkInterface); 
    
    // 3.初始化动作模式控制器
    msc.reset(new MotionSwitcherClient()); // 创建一个新的 MotionSwitcherClient 实例并用智能指针管理
    msc->SetTimeout(5.0F);                 // 设置等待模式切换响应的超时时间为 5 秒
    msc->Init();                           // 完成客户端初始化（一般是建立 DDS 或服务通信通道）
    // 后续可以通过它控制机器人从行走切换为双臂模式、解除安全锁定等
    
    /***************************************************************************************/
    /*Shut down  motion control-related service*/
    // 关闭默认控制服务：安全进入控制模式
    while(queryMotionStatus())
    {
        std::cout << "Try to deactivate the motion control-related service." << std::endl;
        int32_t ret = msc->ReleaseMode(); 
        if (ret == 0) {
            std::cout << "ReleaseMode succeeded." << std::endl;
        } else {
            std::cout << "ReleaseMode failed. Error code: " << ret << std::endl;
        }
        sleep(5); // 等待5s
    }

    // 加载G1 行为库
    loadBehaviorLibrary("motion_test");

    // create publisher
    lowcmd_publisher_.reset(
        new ChannelPublisher<unitree_hg::msg::dds_::LowCmd_>(HG_CMD_TOPIC));
    lowcmd_publisher_->InitChannel();

    // create subscriber
    lowstate_subscriber_.reset(
        new ChannelSubscriber<unitree_hg::msg::dds_::LowState_>(HG_STATE_TOPIC));
    lowstate_subscriber_->InitChannel(
        std::bind(&G1Example::LowStateHandler, this, std::placeholders::_1), 1);
    
    // create threads
    command_writer_ptr_ =
        CreateRecurrentThreadEx("command_writer", UT_CPU_ID_NONE, 2000,
                                &G1Example::LowCommandWriter, this); // 500Hz
    control_thread_ptr_ = CreateRecurrentThreadEx(
        "control", UT_CPU_ID_NONE, 2000, &G1Example::Control, this);
  }
  /***************************************************************轨迹控制*************************************************************************/
  /*
  从 .seq 文件中加载一个预定义的 动作轨迹（Behavior Library），并将轨迹数据解析到 frames_data_ 中，为后续动作插值和执行做准备
  */

  void loadBehaviorLibrary(std::string behavior_name) {                         // 加载的行为名称，尝试加载文件：BLIB_DIR + behavior_name + ".seq"
    std::string resource_dir = BLIB_DIR;                                        // 一个宏定义的目录，表示行为库的存放路径（你可以在 CMake 或头文件中找到它）     
    YAML::Node motion = YAML::LoadFile(resource_dir + behavior_name + ".seq");  // motion 是加载出来的 .seq 文件的 YAML 树结构
    
    // 打印基本信息
    std::string content = motion["components"][1]["content"].as<std::string>(); // 打印出这个行为的描述内容，例如 "arm motion"；
    int num_parts = motion["components"][1]["num_parts"].as<int>();             // 打印关节数量（通常是29个 DOF）
    std::cout << "BehaviorName: " << behavior_name + ".seq\n";
    std::cout << content << " with " << num_parts << "\n";

    auto frames = motion["components"][1]["frames"];                            // frames 是一个二维数组，每一项是一个关节空间下的关键帧姿态


    /*
    存入 frames_data_，杂在二维向量储存关键帧，作为后续插值控制的输入
    外层遍历所有帧，内层将每一帧中的每个关节角度读取为 double 类型
    frames_data_[i][j] == 第 i 帧中第 j 个关节的角度值
    */
    for (const auto &frame : frames) {
      std::vector<double> frame_data;
      for (const auto &element : frame) {
        frame_data.push_back(element.as<double>());
      }
      frames_data_.push_back(frame_data);
    }

    // 打印加载完成信息
    std::cout << frames_data_.size() << " knots with " << frames_data_[0].size()
              << " DOF\n";
  }
  /***************************************************************轨迹控制*************************************************************************/
  
  // 打印 IMU 欧拉角
  void ReportRPY() {
    const std::shared_ptr<const ImuState> imu_tmp_ptr =
        imu_state_buffer_.GetData();
    if (imu_tmp_ptr) {
      std::cout << "rpy: [" << imu_tmp_ptr->rpy.at(0) << ", "
                << imu_tmp_ptr->rpy.at(1) << ", " << imu_tmp_ptr->rpy.at(2)
                << "]" << std::endl;
    }
  }

  // 解析机器人状态（回调函数），处理每一帧从 G1 发来的状态数据：电机位置/速度，IMU 姿态/角速度，机器人模式状态 mode_machine_
  void LowStateHandler(const void *message) {
    unitree_hg::msg::dds_::LowState_ low_state =
        *(const unitree_hg::msg::dds_::LowState_ *)message;

    if (low_state.crc() !=
        Crc32Core((uint32_t *)&low_state,
                  (sizeof(unitree_hg::msg::dds_::LowState_) >> 2) - 1)) {
      std::cout << "low_state CRC Error" << std::endl;
      return;
    }

    // get motor state
    MotorState ms_tmp;
    for (int i = 0; i < G1_NUM_MOTOR; ++i) {
      ms_tmp.q.at(i) = low_state.motor_state()[i].q();
      ms_tmp.dq.at(i) = low_state.motor_state()[i].dq();
    }
    motor_state_buffer_.SetData(ms_tmp);

    // get imu state
    ImuState imu_tmp;
    imu_tmp.omega = low_state.imu_state().gyroscope();
    imu_tmp.rpy = low_state.imu_state().rpy();
    imu_state_buffer_.SetData(imu_tmp);

    // update mode machine
    if (mode_machine_ != low_state.mode_machine()) {
      if (mode_machine_ == 0)
        std::cout << "G1 type: " << unsigned(low_state.mode_machine())
                  << std::endl;
      mode_machine_ = low_state.mode_machine();
    }
  }

  // 发布控制命令到 G1 的 DDS 通道（/rt/lowcmd），LowCommandWriter() ➜ 从 motor_command_buffer_ 取出并发布出去
  void LowCommandWriter() {
    // 构造 G1 控制消息，设置当前控制模式（PRorAB）和系统状态标志（mode_machine_）
    unitree_hg::msg::dds_::LowCmd_ dds_low_command;
    dds_low_command.mode_pr() = mode_;
    dds_low_command.mode_machine() = mode_machine_;

    // 从线程安全缓冲区中读取上一次控制线程计算出的结果
    const std::shared_ptr<const MotorCommand> mc =
        motor_command_buffer_.GetData();
    // 把每个关节的期望值（位置、速度、增益、力矩）写入 LowCmd_ 消息结构中
    // 直接控制低层电机的命令值，无插值逻辑，全部依赖 Control() 生成的输入
    if (mc) {
      for (size_t i = 0; i < G1_NUM_MOTOR; i++) {
        dds_low_command.motor_cmd().at(i).mode() = 1;  // 1:Enable, 0:Disable
        dds_low_command.motor_cmd().at(i).tau() = mc->tau_ff.at(i);
        dds_low_command.motor_cmd().at(i).q() = mc->q_target.at(i);
        dds_low_command.motor_cmd().at(i).dq() = mc->dq_target.at(i);
        dds_low_command.motor_cmd().at(i).kp() = mc->kp.at(i);
        dds_low_command.motor_cmd().at(i).kd() = mc->kd.at(i);
      }

      // 为整包数据计算校验码，写入 DDS 通道，完成指令发送
      dds_low_command.crc() = Crc32Core((uint32_t *)&dds_low_command,
                                        (sizeof(dds_low_command) >> 2) - 1);
      lowcmd_publisher_->Write(dds_low_command);
    }
  }

  // 生成控制命令，包括初始化归零 + 轨迹跟踪两种阶段，负责计算目标角度等数据，写入 motor_command_buffer_
  void Control() {
    MotorCommand motor_command_tmp;
    const std::shared_ptr<const MotorState> ms = motor_state_buffer_.GetData();

    if (ms) {
      time_ += control_dt_;
      if (time_ < duration_) {
        // [Stage 1]: set robot to zero posture
        // 归零过渡：在 0 ~ 3s 之间，让所有关节从当前位置平滑过渡到零位
        for (int i = 0; i < G1_NUM_MOTOR; ++i) {
          double ratio = std::clamp(time_ / duration_, 0.0, 1.0);

          double q_des = 0;
          motor_command_tmp.tau_ff.at(i) = 0.0;
          motor_command_tmp.q_target.at(i) =
              (q_des - ms->q.at(i)) * ratio + ms->q.at(i); // 线性插值计算目标角度
          motor_command_tmp.dq_target.at(i) = 0.0;
          motor_command_tmp.kp.at(i) = GetMotorKp(G1MotorType[i]);
          motor_command_tmp.kd.at(i) = GetMotorKd(G1MotorType[i]);
        }
      } else {
        // [Stage 2]: tracking the offline trajectory
        // 轨迹跟踪：读取轨迹帧 frames_data_（之前通过 loadBehaviorLibrary() 加载的）
        // 根据 frame_index 找到当前帧对应的关节角度
        /*
        1. 前15个关节（腿 + 腰）固定为 0
        2. 只对双臂关节（15~28）使用轨迹数据
        3. 轨迹超出范围后就 RESET 时间，实现循环动作
        */
        size_t frame_index = (size_t)((time_ - duration_) / control_dt_);
        if (frame_index >= frames_data_.size()) {
          frame_index = frames_data_.size() - 1;
          time_ = 0.0;  // RESET
        }

        if (frame_index % 100 == 0)
          std::cout << "Frame Index: " << frame_index << std::endl;

        for (int i = 0; i < G1_NUM_MOTOR; ++i) {
          size_t index_in_frame = i - LeftShoulderPitch;
          motor_command_tmp.q_target.at(i) =
              (i >= LeftShoulderPitch)
                  ? frames_data_[frame_index][index_in_frame]
                  : 0.0;
          motor_command_tmp.dq_target.at(i) = 0.0;
          motor_command_tmp.tau_ff.at(i) = 0.0;
          motor_command_tmp.kp.at(i) = GetMotorKp(G1MotorType[i]);
          motor_command_tmp.kd.at(i) = GetMotorKd(G1MotorType[i]);
        }
      }

      motor_command_buffer_.SetData(motor_command_tmp);
    }
  }

  // 根据机器人形态（form）和当前运动控制器名（name），返回可读的服务名字符串
  /*
  1. form：机器人形态（"0" 表示双足形态，其他值表示轮式机器人等）
  2. name：当前运动控制器的 ID 名称，如 "normal"、"ai"、"advanced"
  */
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

  // 查询 G1 当前是否启用了运动控制服务（如：行走模式、AI模式、双臂模式等）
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
      // 当前未运行任何控制器
      {
          std::cout << "The motion control-related service is deactivated." << std::endl;
          motionStatus = 0;
      }
      else
      // 有控制器在运行
      {
          std::string serviceName = queryServiceName(robotForm,motionName);
          std::cout << "Service: "<< serviceName<< " is activate" << std::endl;
          motionStatus = 1;
      }
      return motionStatus;
  }
};

int main(int argc, char const *argv[]) {
  if (argc < 2) {
    std::cout << "Usage: g1_dual_arm_example network_interface_name"
              << std::endl;
    exit(0);
  }
  std::string networkInterface = argv[1];
  G1Example custom(networkInterface);

  while (true) sleep(10);

  return 0;
}
