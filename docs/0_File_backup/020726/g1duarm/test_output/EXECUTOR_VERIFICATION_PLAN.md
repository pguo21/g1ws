# Executor Layer 验证计划

## 概述

自下而上验证 Executor Layer，确保：
1. 能正确接收 Task Layer 的 PlanMotion / ExecutionMotion 请求
2. 能正确输出 trajectory 给 Controlros (Mock)
3. 数据格式符合设计文档要求

## 文件清单

### 新创建的测试文件
- `/g1duarm/src/g1_test/g1_test/test_executor_layer.py` - Executor Layer 测试节点

### 需要检查的 Executor 文件
- `/g1duarm/src/g1_motion/g1_motion/include/g1_motion/executor/g1_motion_executor.hpp`
- `/g1duarm/src/g1_motion/g1_motion/include/g1_motion/executor/ik_joints_holder.hpp`
- `/g1duarm/src/g1_motion/g1_motion/include/g1_motion/executor/trajectory_holders.hpp`
- `/g1duarm/src/g1_motion/g1_motion/include/g1_motion/executor/grasp_module.hpp`
- `/g1duarm/src/g1_motion/g1_motion/include/g1_motion/executor/place_module.hpp`
- `/g1duarm/src/g1_motion/g1_motion/src/utils/ik_joints_holder.cpp`
- `/g1duarm/src/g1_motion/g1_motion/src/utils/ik_kinematic_functions.cpp`
- `/g1duarm/src/g1_motion/g1_motion/src/utils/trajectory_holders.cpp`
- `/g1duarm/src/g1_motion/g1_motion/src/modules/grasp_module.cpp`
- `/g1duarm/src/g1_motion/g1_motion/src/modules/place_module.cpp`
- `/g1duarm/src/g1_motion/g1_motion/src/g1_motion_executor.cpp`

## 验证步骤

### 1. 构建测试节点

```bash
cd ~/g1ws/unitree_ros2/g1duarm
colcon build --packages-select g1_test
source install/setup.bash
```

### 2. 启动完整数据流

需要 **4 个终端**：

#### Terminal 1: Mock Controlros (test_executor_layer)
```bash
cd ~/g1ws/unitree_ros2/g1duarm
source install/setup.bash
ros2 run g1_test test_executor_layer
```

#### Terminal 2: Interface Layer (真实)
```bash
cd ~/g1ws/unitree_ros2/g1duarm
source install/setup.bash
ros2 run g1_strategy g1_strategy_interface
```

#### Terminal 3: Task Layer (真实)
```bash
cd ~/g1ws/unitree_ros2/g1duarm
source install/setup.bash
ros2 run g1_strategy g1_strategy_task
```

#### Terminal 4: Executor Layer (真实)
```bash
cd ~/g1ws/unitree_ros2/g1duarm
source install/setup.bash
ros2 run g1_motion g1_motion_executor
```

### 3. 发送测试数据

在 Terminal 1 (test_executor_layer) 中输入：
- `P` - 开始发布 YOLO 数据 (1Hz)
- `T` - 打印统计信息
- `C` - 导出 CSV 文件
- `S` - 停止发布 YOLO
- `Q` - 退出

### 4. 验证内容

#### 4.1 PlanMotion Action (Task → Executor)

**Stage: init**
- Goal 输入：
  - `action_COMP.stage == "init"`
  - `action_COMP.type == "GRASP"` / `"PLACE"`
  - `plan_target[]` 包含 5 个手术器械

- Result 输出：
  - `object_iKSorted[]` - IK 排序后的物体列表
  - `plan_Msg[]` - 规划结果消息
  - 检查：所有物体都有 `q_sol_id`

**Stage: evaluate**
- Goal 输入：
  - `action_COMP.stage == "evaluate"`
  - 使用 Stage 1 的 `planINFO`

- Result 输出：
  - `plan_Msg[]` - 精细规划结果
  - 检查：`traj_id` 存在且唯一

#### 4.2 ExecutionMotion Action (Task → Executor)

- Goal 输入：
  - `action_COMP.stage == "execute"`
  - `planINFO[]` 引用之前规划的轨迹

- Executor 输出 (Executor → Controlros):
  - 调用 `/left_arm_controller/execute`
  - 调用 `/right_arm_controller/execute`
  - 调用 `/dual_arm_controller/execute`
  - 调用 `/set_gripper`

#### 4.3 Trajectory 格式验证

检查 `traj_data` 字段：
- `joint_names: string[]` - 关节名称列表 (应为 7 个)
- `q_traj_start: float64[]` - 起点关节角
- `q_traj_end: float64[]` - 终点关节角
- `points[]` - 轨迹点列表
  - `positions: float64[]`
  - `velocities: float64[]`
  - `accelerations: float64[]`
  - `time_from_start: duration`

#### 4.4 CSV 输出

查看 `~/g1ws/unitree_ros2/g1duarm/test_output/executor_debug_YYYYMMDD_HHMMSS.csv`：
- 包含所有 LeftArm / RightArm / DualArm 调用
- 记录 joint_count, point_count, duration

## 需要检查的 Executor 代码问题

### 1. 消息定义检查
- [ ] `g1_interfaces/msg/TrajData.msg` 是否包含所有必需字段
- [ ] `g1_interfaces/action/LeftArm.action` 定义是否正确
- [ ] `g1_interfaces/action/RightArm.action` 定义是否正确
- [ ] `g1_interfaces/action/DualArm.action` 定义是否正确

### 2. IKJointsHolder 检查
- [ ] `IKHolderKey` 结构体定义是否完整
- [ ] `addIKSolution()` 方法是否正确存储
- [ ] `getIKSolution()` 方法是否能正确检索
- [ ] `clearStage()` 是否正确清空数据

### 3. TrajectoryHolders 检查
- [ ] `linear_traj_Holder` 是否正确存储 init 阶段轨迹
- [ ] `free_traj_Holder` 是否正确存储 evaluate 阶段轨迹
- [ ] `traj_Holder` 是否正确融合轨迹
- [ ] `traj_execute_Holder` 是否正确分段

### 4. GraspModule / PlaceModule 检查
- [ ] `init()` 方法是否调用 IK 求解
- [ ] `evaluate()` 方法是否调用轨迹规划
- [ ] 返回值是否包含 `object_iKSorted` 和 `plan_Msg`

### 5. g1_motion_executor.cpp 检查
- [ ] PlanMotion Action Server 是否正确创建
- [ ] ExecutionMotion Action Server 是否正确创建
- [ ] LeftArm / RightArm / DualArm Action Client 是否正确创建
- [ ] 回调函数是否正确处理 Goal / Feedback / Result

## 预期结果

成功验证后应看到：
1. ✅ Executor 接收到 PlanMotion.goal (init)
2. ✅ Executor 返回 PlanMotion.result (包含 object_iKSorted)
3. ✅ Executor 接收到 PlanMotion.goal (evaluate)
4. ✅ Executor 返回 PlanMotion.result (包含 plan_Msg)
5. ✅ Executor 接收到 ExecutionMotion.goal
6. ✅ Executor 发送 trajectory 给 LeftArm / RightArm
7. ✅ Mock Controlros 返回执行成功
8. ✅ Executor 返回 ExecutionMotion.result

## 下一步

验证完 Executor Layer 后：
1. 检查 Controlros Layer 的实现
2. 真实硬件测试 (无 Mock)
3. 集成 Stage 4 (Switch Zone 处理)
