/************************************************************************************************/
/************************************** G1头文件定义 **********************************************/
/************************************************************************************************/

#pragma once // 头文件保护符，防止被重复引用

// C++
#include <cmath> 
#include <string>
#include <vector>
#include <thread>
#include <memory> // C++ 智能指针与线程安全同步机制
#include <mutex>
#include <shared_mutex>
#include <yaml-cpp/yaml.h> // 读取YAML配置文件

// ROS2
#include "rclcpp/rclcpp.hpp"
#include <sensor_msgs/msg/joint_state.hpp>
#include <trajectory_msgs/msg/joint_trajectory.hpp>

// Unitree DDS & IDL
#include <unitree/robot/channel/channel_publisher.hpp>
#include <unitree/robot/channel/channel_subscriber.hpp>
#include <unitree/idl/hg/LowCmd_.hpp>    // 下发低级控制指令
#include <unitree/idl/hg/LowState_.hpp>  // 电机反馈
#include <unitree/robot/b2/motion_switcher/motion_switcher_client.hpp> // Unitree 提供的运动控制切换接口

/************************************************************************************************/
/*********************************** G1硬件的核心定义 *********************************************/


// 定义控制指令与状态反馈的 DDS 话题名称， 将通过这些 topic 与 G1 通信
using namespace unitree::robot::b2;
using namespace unitree::common;
using namespace unitree::robot;
const int G1_NUM_MOTOR = 29;
static const std::string HG_CMD_TOPIC = "rt/lowcmd";
static const std::string HG_STATE_TOPIC = "rt/lowstate";  

// 通用线程安全数据缓冲类，使用 共享读锁 / 独占写锁（shared_mutex）防止数据冲突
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


// 电机类型枚举，表示不同尺寸的减速器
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


// 控制模式枚举，表示两种控制模式：姿态控制（PR）和顺应控制（AB）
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

const std::vector<std::string> G1JointNames = {
    // 腿部和腰部 (0-14)
    "L_Hip_Pitch", "L_Hip_Roll", "L_Hip_Yaw", "L_Knee_Joint", "L_Ankle_Pitch", "L_Ankle_Roll",
    "R_Hip_Pitch", "R_Hip_Roll", "R_Hip_Yaw", "R_Knee_Joint", "R_Ankle_Pitch", "R_Ankle_Roll",
    "Waist_Pitch", "Waist_Roll", "Waist_Yaw",
    // 左臂 (15-21)
    "L_Shoulder_Pitch", "L_Shoulder_Roll", "L_Shoulder_Yaw", "L_Elbow_Joint",
    "L_Wrist_Roll", "L_Wrist_Pitch", "L_Wrist_Yaw",
    // 右臂 (22-28)
    "R_Shoulder_Pitch", "R_Shoulder_Roll", "R_Shoulder_Yaw", "R_Elbow_Joint",
    "R_Wrist_Roll", "R_Wrist_Pitch", "R_Wrist_Yaw"
};

// CRC32 校验函数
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