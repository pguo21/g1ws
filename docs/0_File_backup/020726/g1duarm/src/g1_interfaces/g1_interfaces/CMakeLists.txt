cmake_minimum_required(VERSION 3.8)
project(g1_interfaces)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(action_msgs REQUIRED)
find_package(builtin_interfaces REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  # 基础消息 (按依赖顺序)
  "msg/ObjectClass.msg"
  "msg/ObjectInfo.msg"
  "msg/ActionInfo.msg"
  "msg/ActionComp.msg"
  "msg/ErrMsg.msg"
  "msg/ArmStatus.msg"
  "msg/ArmStates.msg"
  # grasp/place COMP 和 Pose
  "msg/GraspCOMP.msg"
  "msg/PlaceCOMP.msg"
  "msg/GraspPose.msg"
  "msg/PlacePose.msg"
  # 轨迹相关
  "msg/JointQuantity.msg"
  "msg/TrajPoint.msg"
  "msg/TrajData.msg"
  "msg/TrajSegment.msg"
  "msg/TrajInfo.msg"
  "msg/TrajComp.msg"
  "msg/TrajStatus.msg"
  # IK 相关
  "msg/IKJointsData.msg"
  "msg/IKJointsComp.msg"
  # 目标与状态
  "msg/GraspTarget.msg"
  "msg/PlaceTarget.msg"
  "msg/PlanTarget.msg"
  "msg/PlanTargets.msg"
  "msg/PlanStatus.msg"
  "msg/ExecuteStatus.msg"
  # 结果消息
  "msg/ObjectIKInfo.msg"
  "msg/ObjectIKSorted.msg"
  "msg/PlanMsg.msg"
  "msg/PlanMsgArr.msg"
  "msg/PlanOneInfo.msg"
  "msg/ExecuteMsg.msg"
  # Interface/Task 消息
  "msg/InterfaceOutput.msg"
  "msg/TaskStatus.msg"
  "msg/YoloGraspPose.msg"
  "msg/YoloGraspPoseArray.msg"
  # 服务
  "srv/Back2GPState.srv"
  "srv/Back2HomeState.srv"
  # Actions
  "action/StrategyTask.action"
  "action/PlanMotion.action"
  "action/ExecutionMotion.action"
  "action/LeftArm.action"
  "action/RightArm.action"
  "action/DualArm.action"
  DEPENDENCIES std_msgs geometry_msgs action_msgs builtin_interfaces
)

ament_export_dependencies(rosidl_default_runtime)
ament_package()
