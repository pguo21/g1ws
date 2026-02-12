#ifndef G1_CONTROLMOVEIT_HPP
#define G1_CONTROLMOVEIT_HPP

#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <memory>
#include "g1_motion_planner.hpp"
#include "g1_moveitcomm.hpp"

namespace g1_control {

/**
 * @brief G1 MoveIt主控制器 - 简化版模块协调器
 * 
 * 功能：
 * 1. 协调规划策略模块 (G1MotionPlanner)
 * 2. 协调通讯模块 (G1MoveItComm)  
 * 3. 处理执行状态回调
 * 4. 参数管理
 */
class G1ControlMoveIt : public rclcpp::Node {
public:
  explicit G1ControlMoveIt(const rclcpp::NodeOptions& options = rclcpp::NodeOptions());
  ~G1ControlMoveIt() = default;

private:
  // ========== 初始化 ==========
  void initializeMoveIt();

  // ========== 回调函数 ==========
  void onExecutionStatusChanged(G1MoveItComm::ExecutionStatus status, const std::string& message);

  // ========== 核心协调功能 ==========
  bool executeGraspPlanning();
  bool executeHomePlanning();

  
  // MoveIt接口
  std::shared_ptr<moveit::planning_interface::MoveGroupInterface> left_arm_move_group_;
  std::shared_ptr<moveit::planning_interface::MoveGroupInterface> right_arm_move_group_;

  // 模块实例  
  std::unique_ptr<G1MotionPlanner> arm_planning_;
  std::unique_ptr<G1MoveItComm> moveit_comm_;
  
  // 成员变量
  std::string active_arm_;
  rclcpp::TimerBase::SharedPtr init_timer_;
};

} // namespace g1_control

#endif // G1_CONTROLMOVEIT_HPP
