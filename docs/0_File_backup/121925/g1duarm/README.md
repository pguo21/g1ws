# G1 Dual Arm MoveIt2 Integration

基于Unitree G1人形机器人的MoveIt2双臂运动规划与控制系统，支持智能左右臂切换、三状态机控制和平滑轨迹执行。

---

## � 快速开始

### 一键启动
```bash
# 1. 环境配置
cd /home/ntu/g1ws/unitree_ros2/g1duarm
source /home/ntu/g1ws/unitree_ros2/setup.sh

# 2. 启动完整系统
source /home/ntu/g1ws/unitree_ros2/setup.sh && ros2 launch g1_moveit_config g1_moveit_planning.launch.py

# 3. 启动策略控制（新终端）
source /home/ntu/g1ws/unitree_ros2/setup.sh && ros2 run g1_control_stag g1_control_stag
```

### 基本使用
```bash
# 1. 选择手动模式
source /home/ntu/g1ws/unitree_ros2/setup.sh
ros2 service call /select_manual_mode std_srvs/srv/Trigger

# 2. 发送抓取目标
ros2 service call /select_manual_mode std_srvs/srv/Trigger && ros2 topic pub --once /manual_grasp_pose geometry_msgs/msg/PoseStamped "{
  header: {frame_id: 'torso_link'}, 
  pose: {
    position: {x: 0.35, y: 0.2, z: 0.15},
    orientation: {x: 0.0, y: 0.0, z: 0.0, w: 1.0}
  }
}"

ros2 service call /select_manual_mode std_srvs/srv/Trigger  && ros2 topic pub --once /manual_grasp_pose geometry_msgs/msg/PoseStamped "{
  header: {frame_id: 'd435_link'}, 
  pose: {
    position: {x: 0.035, y: 0.113, z: 0.600},
    orientation: {x: 0.0, y: 0.0, z: -0.358, w: 0.934}
  }
}"

ros2 service call /select_manual_mode std_srvs/srv/Trigger  && ros2 topic pub --once /manual_grasp_pose geometry_msgs/msg/PoseStamped "{
  header: {frame_id: 'torso_link'},
  pose: {
    position: {x: 0.26, y: 0.031, z: 0.0},
    orientation: {x: 0.877, y: 0.481, z: 0.0, w: 0.0}
  }
}"

ros2 service call /select_manual_mode std_srvs/srv/Trigger  && ros2 topic pub --once /manual_grasp_pose geometry_msgs/msg/PoseStamped "{
  header: {frame_id: 'torso_link'},
  pose: {
    position: {x: 0.291, y: 0.049, z: 0.07},
    orientation: {x: -0.707, y: 0.707, z: 0.0, w: 0.0}
  }
}"

source /home/ntu/g1ws/unitree_ros2/setup.sh && colcon build

# 3. 执行抓取
ros2 service call /execute_grasp std_srvs/srv/Trigger
```

---

## 📋 目录

- [快速开始](#快速开始)
- [编译部署](#编译部署)
- [功能特性](#功能特性)
- [系统架构](#系统架构)
- [API参考](#API参考)
- [TF坐标系统](#TF坐标系统)
- [故障排除](#故障排除)

---

## 🔧 编译部署

### 环境要求
- **OS**: Ubuntu 22.04 LTS  
- **ROS**: ROS2 Humble
- **MoveIt**: MoveIt2 2.5.x
- **Python**: 3.10+

### 完整编译
```bash
# 1. 进入工作空间
cd /home/ntu/g1ws/unitree_ros2/g1duarm

# 2. 配置环境
source /home/ntu/g1ws/unitree_ros2/setup.sh

# 3. 编译所有包
colcon build

# 4. 重新加载
source install/setup.bash
```

### 单独编译（开发时）
```bash
# 编译C++控制节点
colcon build --packages-select g1_rosControl
source install/setup.bash

# 编译Python策略节点  
colcon build --packages-select g1_control_stag
source install/setup.bash

# 编译MoveIt配置
colcon build --packages-select g1_moveit_config
source install/setup.bash
```

---

## ✨ 功能特性

### 🎯 智能双臂切换
- **自动容错规划**: 左臂规划失败时自动尝试右臂
- **工作空间优化**: 根据目标位置智能选择最优手臂
- **动态状态更新**: 成功手臂自动成为活跃臂

### 🤖 两阶段抓取策略（APPROACH-GRASP）
```
Phase 1: 当前位置 → Approach位置（目标上方+offset）
  ↓ 等待稳定（approach_wait_time）
Phase 2: Approach位置 → Final Grasp位置（目标点）
```
- **Phase 1**: 到达预抓取位置，避免碰撞
- **Phase 2**: 缓慢下降到最终抓取点
- **参数可配置**: offset距离、等待时间、下降速度

### 🔄 三状态机控制（g1_controlros）
```
HOME_MODE ──→ PRE_GRASP_MODE ──→ PLAN_MODE ──→ (超时20s自动回HOME)
   ↑                                  │
   └──────── 手动reset或完成 ←─────────┘
```
- **HOME_MODE**: 3秒平滑归零运动
- **PRE_GRASP_MODE**: 等待规划启动
- **PLAN_MODE**: 执行MoveIt规划轨迹，超时保护

### 🎮 多输入模式
```bash
# 手动模式：精确位姿控制
ros2 service call /select_manual_mode std_srvs/srv/Trigger

# YOLO模式：视觉检测抓取
ros2 service call /select_yolo_mode std_srvs/srv/Trigger
```

### 🔧 平滑运动控制
- **500Hz控制频率**: 2ms精确控制周期
- **轨迹插值**: 线性插值保证平滑执行
- **关节锁定机制**: 非执行关节保持当前位置，防止重力下垂
- **动态位置继承**: 轨迹执行完成后自动更新锁定值

### 🎛️ 位姿约束模式
```python
# 完整位姿约束（位置+姿态）
orientation: {x: 0.0, y: 0.0, z: 0.0, w: 1.0}

# 仅位置约束（姿态自由，IK自动优化）  
orientation: {x: 0.0, y: 0.0, z: 0.0, w: 0.0}
```

---

## 🏗️ 系统架构

### 完整数据流向图
```
用户输入 → g1_control_stag → g1_controlmoveit → g1_controlros → Unitree SDK → G1机器人
  ↓            ↓                  ↓                 ↓              ↓
策略验证    双臂规划策略      MoveIt接口桥接    三状态机控制   硬件执行反馈
```

### 核心组件

| 组件 | 类型 | 功能 |
|------|------|------|
| **g1_control_stag** | Python节点 | 输入验证、模式切换、策略触发 |
| **g1_controlmoveit** | C++节点 | Approach-Grasp规划、双臂容错、轨迹发布 |
| **g1_controlros** | C++节点 | 三状态机、轨迹执行、电机控制 |
| **move_group** | MoveIt核心 | OMPL规划器、碰撞检测、IK求解 |

### 包结构

```
g1duarm/
├── src/
│   ├── g1_description/          # URDF机器人模型
│   ├── g1_moveit_config/        # MoveIt2配置和launch文件
│   ├── g1_rosControl/           # 控制桥接节点（C++）
│   │   ├── g1_controlros        # 底层电机控制
│   │   ├── g1_controlmoveit     # MoveIt规划桥接
│   │   ├── g1_armplanning       # 双臂规划策略模块
│   │   └── g1_moveitcomm        # 通讯接口模块
│   ├── g1_control_stag/         # 策略控制节点（Python）
│   └── tf_README.md             # TF坐标系统详细说明
├── build/
├── install/
└── log/
```

---

## 📡 API参考

### 核心话题

| 话题 | 类型 | 频率 | 说明 |
|------|------|------|------|
| `/manual_grasp_pose` | PoseStamped | 触发时 | 手动输入目标位姿 |
| `/joint_states` | JointState | 50Hz | 关节状态反馈 |
| `/lowcmd` | LowCmd | 500Hz | 电机控制命令 |
| `/lowstate` | LowState | 500Hz | 电机状态反馈 |

### 关键服务

| 服务 | 类型 | 功能 |
|------|------|------|
| `/select_manual_mode` | Trigger | 切换到手动输入模式 |
| `/select_yolo_mode` | Trigger | 切换到YOLO检测模式 |
| `/execute_grasp` | Trigger | 执行抓取规划 |

### 位姿参数说明

#### Position（位置）- 相对torso_link
```python
position: {
  x: 0.35,    # 前后：[0.0, 1.0] 米
  y: 0.2,     # 左右：[-0.8, 0.8] 米  
  z: 0.15     # 上下：[0.0, 1.5] 米
}
```

#### Orientation（姿态）- 四元数
```python
# 无旋转（手掌朝前）
orientation: {x: 0.0, y: 0.0, z: 0.0, w: 1.0}

# 向下抓取（绕Y轴90度）
orientation: {x: 0.0, y: 0.7071068, z: 0.0, w: 0.7071068}

# 仅位置约束（姿态自由）
orientation: {x: 0.0, y: 0.0, z: 0.0, w: 0.0}
```

### 使用示例

#### 基础抓取流程
```bash
# 1. 选择模式
ros2 service call /select_manual_mode std_srvs/srv/Trigger

# 2. 发送目标（手掌朝前，伸向前方）
ros2 topic pub --once /manual_grasp_pose geometry_msgs/msg/PoseStamped "{
  header: {frame_id: 'torso_link'},
  pose: {
    position: {x: 0.4, y: 0.0, z: 0.3},
    orientation: {x: 0.0, y: 0.0, z: 0.0, w: 1.0}
  }
}"

# 3. 执行
ros2 service call /execute_grasp std_srvs/srv/Trigger
```

#### 向下抓取（桌面物体）
```bash
ros2 topic pub --once /manual_grasp_pose geometry_msgs/msg/PoseStamped "{
  header: {frame_id: 'torso_link'},
  pose: {
    position: {x: 0.35, y: 0.15, z: 0.6},
    orientation: {x: 0.0, y: 0.7071068, z: 0.0, w: 0.7071068}
  }
}"
```

#### 位置约束（姿态自适应）
```bash
ros2 topic pub --once /manual_grasp_pose geometry_msgs/msg/PoseStamped "{
  header: {frame_id: 'torso_link'},
  pose: {
    position: {x: 0.3, y: 0.2, z: 0.2},
    orientation: {x: 0.0, y: 0.0, z: 0.0, w: 0.0}
  }
}"
```

---

## 🔄 系统工作流程详解

### 完整节点架构图

```
┌──────────────────────────────────────────────────────────────────┐
│                    g1_control_stag (Python)                      │
│  策略控制层 - 输入验证与模式管理                                    │
│                                                                  │
│  核心职责:                                                        │
│  • 模式切换: Manual / YOLO                                        │
│  • 输入验证: frame_id检查 + 范围验证                               │
│  • 状态管理: WAITING → EXECUTING                                 │
│                                                                  │
│  对外接口:                                                        │
│  服务: /select_manual_mode, /select_yolo_mode                   │
│  订阅: /manual_grasp_pose, /yolo/grasp_pose                     │
│  发布: /grasp_point (PoseStamped)                               │
│  调用: /execute_grasp (Trigger)                                 │
└───────────────────┬──────────────────────────────────────────────┘
                    │
                    │ PoseStamped /grasp_point
                    ↓
┌──────────────────────────────────────────────────────────────────┐
│                  g1_controlmoveit (C++)                          │
│  规划策略层 - MoveIt桥接与双臂智能规划                              │
│                                                                  │
│  核心模块:                                                        │
│  ┌────────────────────────────────────────────────────────┐    │
│  │ G1ArmPlanning (g1_armplanning.hpp)                     │    │
│  │ • planApproachAndGrasp(): 两阶段规划                    │    │
│  │   - Phase 1: 规划到Approach位置 (目标+offset)            │    │
│  │   - Phase 2: 规划从Approach到Final Grasp               │    │
│  │ • 双臂容错: 左臂失败→自动尝试右臂                         │    │
│  │ • 智能约束: 有效姿态→完整约束 | 无效→仅位置约束           │    │
│  └────────────────────────────────────────────────────────┘    │
│                                                                  │
│  ┌────────────────────────────────────────────────────────┐    │
│  │ G1MoveItComm (g1_moveitcomm.hpp)                       │    │
│  │ • 订阅 /grasp_point                                     │    │
│  │ • 提供 /execute_grasp 服务                              │    │
│  │ • 发布轨迹到 action servers                             │    │
│  └────────────────────────────────────────────────────────┘    │
│                                                                  │
│  规划配置 (moveit_planning.yaml):                               │
│  • approach_offset: 0.05m (Phase 1偏移高度)                    │
│  • approach_wait_time: 10.0s (等待稳定时间)                    │
│  • velocity_scaling: 0.5                                       │
└───────────────────┬──────────────────────────────────────────────┘
                    │
                    │ JointTrajectory (via Action)
                    ↓
┌──────────────────────────────────────────────────────────────────┐
│                    move_group (MoveIt2 Core)                     │
│  运动规划核心 - OMPL规划器与碰撞检测                               │
│                                                                  │
│  • Planning Pipeline: RRTConnect / CHOMP                        │
│  • Collision Checking: FCL库                                    │
│  • IK Solver: KDL (timeout: 0.5s, attempts: 10)                │
│  • Planning Frame: odom (通过TF链定位torso_link)                │
└───────────────────┬──────────────────────────────────────────────┘
                    │
                    │ FollowJointTrajectory Action
                    ↓
┌──────────────────────────────────────────────────────────────────┐
│                    g1_controlros (C++)                           │
│  执行控制层 - 三状态机与电机控制                                    │
│                                                                  │
│  ┌────────────────────────────────────────────────────────┐    │
│  │  三状态机 (ControlMode)                                 │    │
│  │                                                         │    │
│  │  HOME_MODE                                             │    │
│  │    • 3秒平滑归零                                        │    │
│  │    • 所有关节回到初始位置                                │    │
│  │    ↓                                                   │    │
│  │  PRE_GRASP_MODE                                        │    │
│  │    • 等待规划触发                                        │    │
│  │    • 关节锁定在当前位置                                  │    │
│  │    ↓                                                   │    │
│  │  PLAN_MODE                                             │    │
│  │    • 执行MoveIt轨迹                                     │    │
│  │    • 线性插值 (500Hz)                                   │    │
│  │    • 超时保护 (20s自动回HOME)                           │    │
│  │    • 非执行关节锁定机制                                  │    │
│  └────────────────────────────────────────────────────────┘    │
│                                                                  │
│  ┌────────────────────────────────────────────────────────┐    │
│  │  Action Servers                                        │    │
│  │  • /left_arm_controller/follow_joint_trajectory        │    │
│  │  • /right_arm_controller/follow_joint_trajectory       │    │
│  └────────────────────────────────────────────────────────┘    │
│                                                                  │
│  ┌────────────────────────────────────────────────────────┐    │
│  │  Motor Control Loop (2ms timer)                        │    │
│  │  • 轨迹点插值                                           │    │
│  │  • 关节锁定逻辑 (kp=300.0)                              │    │
│  │  • 更新 motor_command_buffer_                          │    │
│  │  • 发布 /lowcmd (DDS)                                  │    │
│  └────────────────────────────────────────────────────────┘    │
│                                                                  │
│  ┌────────────────────────────────────────────────────────┐    │
│  │  State Feedback (10ms timer)                           │    │
│  │  • 订阅 /lowstate (DDS)                                │    │
│  │  • 发布 /joint_states                                  │    │
│  └────────────────────────────────────────────────────────┘    │
└───────────────────┬──────────────────────────────────────────────┘
                    │
                    │ DDS (Unitree Protocol)
                    ↓
┌──────────────────────────────────────────────────────────────────┐
│                      G1 Robot Hardware                           │
│  • 29个电机: 双臂14 + 双腿12 + 腰部3                              │
│  • 实时反馈: 位置、速度、力矩                                      │
└──────────────────────────────────────────────────────────────────┘
```

---

### 核心节点详解

#### 1. g1_control_stag - 策略控制节点

**文件**: `g1_control_stag/g1_control_stag/g1_control_stag_node.py`

**核心功能**:
```python
class G1ControlStagNode:
    def __init__(self):
        # 参数
        self.robot_base_frame = 'torso_link'  # 唯一支持的坐标系
        
    def validate_input(self, msg: PoseStamped) -> bool:
        """验证输入 - 仅支持torso_link坐标系"""
        # 1. 检查frame_id
        if msg.header.frame_id != 'torso_link':
            return False
            
        # 2. 范围检查
        x, y, z = msg.pose.position.x, msg.pose.position.y, msg.pose.position.z
        if not (0.0 <= x <= 1.0 and -0.8 <= y <= 0.8 and -1.0 <= z <= 1.0):
            return False
            
        return True
```

**状态转换**:
```
WAITING_FOR_INPUT 
  ↓ (调用/select_manual_mode)
WAITING_FOR_MANUAL 
  ↓ (收到/manual_grasp_pose)
验证输入 
  ↓ (验证通过)
EXECUTING
  ↓ (发布/grasp_point + 调用/execute_grasp)
WAITING_FOR_INPUT
```

---

#### 2. g1_controlmoveit - MoveIt规划桥接

**文件**: `g1_rosControl/src/g1_controlmoveit.cpp`

**核心流程**:
```cpp
bool G1ControlMoveIt::executeGraspPlanning() {
    // 1. 获取目标位姿
    auto target_pose = moveit_comm_->getLastGraspPose();
    
    // 2. 调用Approach-Grasp规划
    auto report = arm_planning_->planApproachAndGrasp(*target_pose);
    
    if (report.result == SUCCESS) {
        // 3. 发布Phase 1轨迹 (到Approach位置)
        auto approach_plan = arm_planning_->getApproachPlan();
        moveit_comm_->publishTrajectory(approach_plan.trajectory_);
        
        // 4. 等待轨迹执行完成
        double traj_duration = calculateDuration(approach_plan);
        sleep(traj_duration + safety_margin);
        
        // 5. 在Approach位置等待稳定
        sleep(approach_wait_time);  // 10秒
        
        // 6. 发布Phase 2轨迹 (下降到Final Grasp)
        auto final_plan = arm_planning_->getFinalApproachPlan();
        moveit_comm_->publishTrajectory(final_plan.trajectory_);
        
        // 7. 等待最终轨迹执行完成
        sleep(calculateDuration(final_plan) + safety_margin);
        
        return true;
    }
    return false;
}
```

**双臂容错机制** (`g1_armplanning.cpp`):
```cpp
PlanningReport planApproachAndGrasp(const PoseStamped& target) {
    // 计算Approach位姿 (z方向+offset)
    auto approach_pose = calculateApproachPose(target, config_.approach_offset);
    
    // 尝试规划顺序: left_arm → right_arm
    for (const auto& arm : {"left_arm", "right_arm"}) {
        // Phase 1: 规划到Approach
        if (attemptSingleArmPlanning(arm, approach_pose)) {
            approach_plan_ = last_successful_plan_;
            
            // Phase 2: 从Approach规划到Final
            // 关键: 设置起始状态为Phase 1的终点
            move_group->setStartState(approach_end_state);
            if (attemptSingleArmPlanning(arm, target)) {
                final_approach_plan_ = last_successful_plan_;
                return {SUCCESS, arm};
            }
        }
    }
    return {FAILED_BOTH_ARMS, ""};
}
```

---

#### 3. g1_controlros - 底层电机控制

**文件**: `g1_rosControl/src/g1_controlros.cpp`

**三状态机实现**:
```cpp
void G1ControlROS::trajectoryControlCallback() {
    auto now = this->now();
    
    switch (control_mode_) {
        case HOME_MODE:
            // 3秒归零轨迹
            executeHomingTrajectory(now);
            if (homing_完成) {
                control_mode_ = PRE_GRASP_MODE;
            }
            break;
            
        case PRE_GRASP_MODE:
            // 锁定当前位置，等待规划
            lockAllJoints();
            // 由action server触发进入PLAN_MODE
            break;
            
        case PLAN_MODE:
            // 执行MoveIt轨迹
            executeTrajectoryPoint(current_point);
            
            // 非执行手臂锁定
            if (!executing_left_arm_) {
                lockArmJoints(LEFT_ARM, locked_positions_);
            }
            
            // 超时检查
            if ((now - trajectory_start_time_).seconds() > 20.0) {
                RCLCPP_ERROR(..., "Trajectory timeout!");
                control_mode_ = HOME_MODE;
            }
            break;
    }
}
```

**关节锁定机制**:
```cpp
void lockArmJoints(Arm arm, const vector<double>& positions) {
    int start_idx = (arm == LEFT_ARM) ? 0 : 10;  // 左臂0-9, 右臂10-19
    
    for (int i = start_idx; i < start_idx + 10; ++i) {
        lowCmd.motor_cmd[i].q = positions[i];    // 目标位置
        lowCmd.motor_cmd[i].dq = 0.0;            // 目标速度
        lowCmd.motor_cmd[i].kp = 300.0;          // 位置刚度
        lowCmd.motor_cmd[i].kd = 15.0;           // 阻尼
        lowCmd.motor_cmd[i].tau = 0.0;           // 前馈力矩
    }
}
```

---

## 🌐 TF坐标系统

**详细说明**: 请参阅 [`src/tf_README.md`](src/tf_README.md)

### 当前TF树（静态TF）
```
odom (世界坐标系)
  └─ [static_tf: z=1.0m] pelvis
      └─ [腰部3关节] torso_link
          ├─ [手臂7关节×2] L/R_gripper_tcp
          └─ [腿部6关节×2] 足端
```

### 静态TF配置
```python
# g1_moveit_planning.launch.py
static_tf_node = Node(
    package="tf2_ros",
    executable="static_transform_publisher",
    arguments=["0", "0", "1.0", "0", "0", "0", "odom", "pelvis"],
)
```

### 实际机器人站立状态数据（2025-12-15实测）

#### 骨盆高度与IMU状态
```yaml
# 骨盆高度估算: ~0.82m (基于关节运动学)
# 建议更新静态TF: z从1.0m改为0.82m

imu_state:
  quaternion: [0.9918, -0.0041, 0.0065, 0.1275]
  
  rpy (欧拉角):
    roll:  -0.0064 rad  (-0.37°)  # 几乎无侧倾
    pitch:  0.0139 rad  ( 0.80°)  # 轻微前倾
    yaw:    0.2557 rad  (14.65°)  # 机器人朝向
  
  gyroscope (角速度):
    ωx: 0.0 rad/s
    ωy: 0.0 rad/s  
    ωz: -0.0035 rad/s  # 微小旋转
  
  accelerometer (加速度):
    ax: -0.01 m/s²
    ay: -0.04 m/s²
    az:  9.79 m/s²     # 接近重力加速度，确认站立状态
  
  temperature: 78°C
```

#### 关节位置数据（来自/lowstate）
```yaml
# 双腿关节 (motor 0-11)
left_leg:
  motor_0_left_hip_pitch:    -0.2645 rad  (-15.2°)
  motor_1_left_hip_roll:      0.0234 rad  ( 1.3°)
  motor_2_left_hip_yaw:       0.0011 rad  ( 0.1°)
  motor_3_left_knee:          0.4758 rad  (27.3°)  # 膝盖弯曲
  motor_4_left_ankle_pitch:  -0.2273 rad  (-13.0°)
  motor_5_left_ankle_roll:   -0.0224 rad  (-1.3°)

right_leg:
  motor_6_right_hip_pitch:   -0.2417 rad  (-13.8°)
  motor_7_right_hip_roll:     0.0060 rad  ( 0.3°)
  motor_8_right_hip_yaw:     -0.0071 rad  (-0.4°)
  motor_9_right_knee:         0.4811 rad  (27.6°)  # 膝盖弯曲
  motor_10_right_ankle_pitch: -0.2209 rad  (-12.7°)
  motor_11_right_ankle_roll:  -0.0102 rad  (-0.6°)

# 腰部关节 (motor 12-14)
waist:
  motor_12_waist_yaw:        -0.0001 rad  (-0.01°)
  motor_13_waist_roll:        0.0000 rad  ( 0.00°)  # 未激活
  motor_14_waist_pitch:       0.0000 rad  ( 0.00°)  # 未激活

# 双臂关节 (motor 15-28)
left_arm:
  motor_15_left_shoulder_pitch:  0.2961 rad  (17.0°)
  motor_16_left_shoulder_roll:   0.2202 rad  (12.6°)
  motor_17_left_shoulder_yaw:   -0.0073 rad  (-0.4°)
  motor_18_left_elbow:           0.9820 rad  (56.3°)
  motor_19_left_wrist_roll:      0.0851 rad  ( 4.9°)
  motor_20_left_wrist_pitch:     0.0452 rad  ( 2.6°)
  motor_21_left_wrist_yaw:      -0.0075 rad  (-0.4°)

right_arm:
  motor_22_right_shoulder_pitch:  0.2949 rad  (16.9°)
  motor_23_right_shoulder_roll:  -0.2307 rad  (-13.2°)
  motor_24_right_shoulder_yaw:    0.0296 rad  ( 1.7°)
  motor_25_right_elbow:           0.9809 rad  (56.2°)
  motor_26_right_wrist_roll:     -0.2446 rad  (-14.0°)
  motor_27_right_wrist_pitch:     0.0278 rad  ( 1.6°)
  motor_28_right_wrist_yaw:       0.0064 rad  ( 0.4°)
```

#### 关键观察
1. **稳定站立**: IMU的az≈9.79 m/s²（重力加速度），Roll/Pitch<1°
2. **骨盆姿态**: 基本水平，轻微前倾0.80°
3. **膝盖弯曲**: 左右膝盖约27°，典型的站立姿态
4. **配置更新**: 这些数据已更新到`g1_joint_config.yaml`的home_mode和pre_grasp_mode

### 未来WBC适配
- **动态TF需求**: 实时反映pelvis位姿（从状态估计器）
- **状态估计器**: EKF融合IMU+运动学
- **全身控制器**: WBC基于实时TF进行优化控制
- **详细方案**: 见 `src/tf_README.md` 中的Phase 1-3实现步骤

---

## ⚙️ 配置参数说明

### MoveIt规划参数 (`moveit_planning.yaml`)

```yaml
g1_controlmoveit:
  ros__parameters:
    # 手臂选择
    active_arm: "left_arm"  # "left_arm", "right_arm", or "dual_arm"
    
    # 规划参数
    velocity_scaling: 0.5          # 速度缩放 (0.0-1.0)
    acceleration_scaling: 0.5      # 加速度缩放 (0.0-1.0)
    planning_time: 10.0            # 规划时间限制（秒）
    planning_attempts: 5           # 规划尝试次数
    orientation_tolerance: 0.17    # 姿态容差（弧度，约10度）
    
    # Approach-Grasp策略参数
    approach_offset: 0.05          # Phase 1偏移高度（米）⚠️ 可调整
    approach_wait_time: 10.0       # 到达Approach后等待时间（秒）
    final_approach_velocity: 0.1   # Phase 2下降速度（米/秒）
```

**关键参数说明**:
- `approach_offset`: **Approach位置的偏移高度**
  - 当前: 0.05m (5cm)
  - 建议: 0.1m-0.15m (10-15cm) - 更明显的两阶段运动
  - 作用: 决定Phase 1到达的高度 = 目标z + offset

- `approach_wait_time`: **稳定等待时间**
  - 当前: 10.0秒
  - 作用: 在Approach位置等待，确保机器人稳定
  - 调试时可缩短至3-5秒

### IK求解器配置 (`kinematics.yaml`)

```yaml
left_arm:
  kinematics_solver: kdl_kinematics_plugin/KDLKinematicsPlugin
  kinematics_solver_timeout: 0.5     # 求解超时（秒）
  kinematics_solver_attempts: 10     # 尝试次数
  
right_arm:
  kinematics_solver: kdl_kinematics_plugin/KDLKinematicsPlugin
  kinematics_solver_timeout: 0.5
  kinematics_solver_attempts: 10
```

### 关节限位 (`joint_limits.yaml`)

```yaml
# 所有关节的默认值
default_velocity_scaling_factor: 0.3
default_acceleration_scaling_factor: 0.3

# 手臂关节示例
left_shoulder_pitch_joint:
  has_velocity_limits: true
  max_velocity: 3.14159  # rad/s
  has_acceleration_limits: true  
  max_acceleration: 6.28318  # rad/s²
```

---

## 🔧 开发与调试

### 编译模式

```bash
# Debug编译（包含调试信息）
colcon build --cmake-args -DCMAKE_BUILD_TYPE=Debug

# Release编译（性能优化）
colcon build --cmake-args -DCMAKE_BUILD_TYPE=Release

# 单包编译
colcon build --packages-select g1_rosControl
source install/setup.bash
```

### 日志调试

```bash
# 设置详细日志
ros2 run g1_rosControl g1_controlmoveit --ros-args --log-level DEBUG

# 实时监控话题
ros2 topic echo /move_group/display_planned_path  # 规划路径
ros2 topic echo /joint_states --no-arr            # 关节状态
ros2 topic echo /lowcmd --no-arr                  # 电机命令

# 查看TF树
ros2 run tf2_tools view_frames
evince frames.pdf
```

### 性能监控

```bash
# 控制频率
ros2 topic hz /lowcmd    # 期望: ~500Hz
ros2 topic hz /tf        # 当前: 0Hz (静态TF)

# 节点资源占用
htop -p `pgrep -f g1_control`

# 网络延迟
ros2 topic delay /lowcmd
```

### 常见问题排查

#### 问题1: 规划失败 "No IK solution found"
**排查**:
```bash
# 1. 检查目标是否在工作空间
ros2 run moveit_ros_planning moveit_workspace_analysis

# 2. 降低姿态约束
orientation: {x: 0.0, y: 0.0, z: 0.0, w: 0.0}  # 仅位置

# 3. 增加IK超时
kinematics_solver_timeout: 1.0  # 增加到1秒
```

#### 问题2: Phase 1看不出offset效果
**解决**:
```yaml
# 增大offset值
approach_offset: 0.15  # 从0.05改到0.15米

# 重新编译并测试
colcon build --packages-select g1_moveit_config
source install/setup.bash
```

#### 问题3: TF lookup failed
**排查**:
```bash
# 检查TF链
ros2 run tf2_ros tf2_echo odom torso_link

# 确认静态TF发布
ros2 topic echo /tf_static

# 查看完整TF树
ros2 run tf2_tools view_frames
```

#### 问题4: 轨迹执行中断
**排查**:
```bash
# 检查action状态
ros2 action send_goal /left_arm_controller/follow_joint_trajectory \
  control_msgs/action/FollowJointTrajectory "{...}"

# 查看controlros日志
ros2 node info /g1_controlros
```

---

## 📚 外部依赖

### 必需的ROS2包
- **MoveIt2** (humble): 运动规划框架
  - `moveit_core`
  - `moveit_ros_planning_interface`
  - `moveit_ros_planning`
  - `moveit_planners_ompl`

- **ROS2基础包**:
  - `rclcpp` / `rclcpp_action`
  - `sensor_msgs`
  - `trajectory_msgs`
  - `control_msgs`
  - `tf2_ros` / `tf2_geometry_msgs`

### Unitree SDK依赖
- **路径**: `unitree_ros2/example/src/`
- **关键包含**:
  - `include/g1/g1_loco_client.hpp`: 运动控制客户端
  - `include/unitree/idl/hg/LowCmd_.hpp`: 低级命令消息
  - `include/unitree/idl/hg/LowState_.hpp`: 低级状态消息

### 环境配置
- **文件**: `unitree_ros2/setup_local.sh`
- **关键变量**:
  ```bash
  UNITREE_SDK_CONFIG_DIR=/home/ntu/g1ws/unitree_ros2/example/src/resource/
  ```

---

## 🚀 未来扩展

### 计划功能

1. **WBC全身控制器**
   - 动态TF状态估计器
   - 全身优化控制（QP求解器）
   - 平衡约束与ZMP稳定性
   - 详见: `src/tf_README.md`

2. **视觉集成优化**
   - YOLO模式完整实现
   - 深度相机点云处理
   - 动态目标跟踪

3. **力控抓取**
   - 末端力传感器集成
   - 自适应抓取力控制
   - 滑动检测与补偿

4. **双臂协同**
   - 双臂同步规划
   - 协作任务分配
   - 碰撞避免优化

### 已知限制

- ❌ 当前仅支持`torso_link`坐标系输入
- ❌ YOLO模式未完全集成（需修改frame_id）
- ❌ 静态TF限制动态运动（WBC需动态TF）
- ⚠️ Phase 1 offset默认5cm可能不明显

---

## 📖 参考文档

- [MoveIt2官方文档](https://moveit.picknik.ai/humble/)
- [Unitree G1 SDK文档](https://github.com/unitreerobotics/unitree_sdk2)
- [TF2教程](https://docs.ros.org/en/humble/Tutorials/Intermediate/Tf2/Tf2-Main.html)
- [本项目TF详解](src/tf_README.md)

---

## 📄 许可证

本项目遵循 [Apache 2.0 License](LICENSE)

##### 轨迹控制层 (TrajectoryControl - 2ms)
```cpp
void TrajectoryControl() {
    // 1. 获取当前电机状态（真实或模拟）
    // 2. 为所有电机设置默认命令（保持当前位置）
    // 3. 如果有活跃轨迹，计算插值点
    // 4. 更新对应关节的目标位置
    // 5. 写入motor_command_buffer_
}
```

##### 底层通信层
```cpp
// 发送命令 (LowCommandWriter - 2ms)
void LowCommandWriter() {
    // 从buffer读取电机命令
    // 发布到/lowcmd (DDS)
}

// 接收状态 (LowStateReader - callback)
void LowStateCallback(unitree_hg::msg::LowState msg) {
    // 更新motor_state_buffer_
    // 提供真实电机反馈
}

// 关节状态发布 (PublishJointStates - 10ms)
void PublishJointStates() {
    // 转换电机索引到关节名称
    // 发布/joint_states供MoveIt2使用
}
```

#### 5. **robot_state_publisher**
- **功能**: 发布TF树
- **订阅**: `/joint_states`
- **发布**: `/tf`, `/tf_static`

#### 6. **rviz2**
- **功能**: 可视化和交互界面
- **订阅**: `/tf`, `/joint_states`, `/monitored_planning_scene`
- **发布**: Interactive Marker命令

### 通信主题

| 主题名称 | 类型 | 方向 | 频率 | 说明 |
|---------|------|------|------|------|
| `/grasp_point` | `geometry_msgs::msg::PoseStamped` | g1_control_stag → g1_controlmoveit | 触发时 | 验证后的抓取位姿 |
| `/manual_grasp_pose` | `geometry_msgs::msg::PoseStamped` | 用户 → g1_control_stag | 触发时 | 手动输入位姿 |
| `/yolo/grasp_pose` | `geometry_msgs::msg::PoseStamped` | YOLO → g1_control_stag | YOLO检测时 | YOLO检测位姿 |
| `/joint_trajectory_controller/joint_trajectory` | `trajectory_msgs::msg::JointTrajectory` | g1_controlmoveit → move_group | 规划后 | MoveIt规划轨迹 |
| `/lowcmd` | `unitree_hg::msg::LowCmd` | Bridge → Robot | 500Hz | 电机目标位置、增益等 |
| `/lowstate` | `unitree_hg::msg::LowState` | Robot → Bridge | ~500Hz | 电机实际位置、速度等 |
| `/joint_states` | `sensor_msgs::msg::JointState` | Bridge → MoveIt2 | 100Hz | 关节状态（MoveIt2格式） |
| `/monitored_planning_scene` | `moveit_msgs::msg::PlanningScene` | move_group → * | 变化时 | 规划场景 |

### 数据流向

**完整抓取流程**:
```
1. 用户选择输入模式
   ros2 service call /select_manual_mode std_srvs/srv/Trigger
       ↓
2. g1_control_stag等待输入
   (WAITING_FOR_MANUAL状态)
       ↓
3. 用户发送目标位姿
   ros2 topic pub /manual_grasp_pose ...
       ↓
4. g1_control_stag验证输入
   检查范围、坐标系
       ↓
5. 发布到 /grasp_point (PoseStamped)
       ↓
6. g1_controlmoveit收到位姿
   使用MoveIt2规划轨迹
       ↓
7. 发布规划结果
   /joint_trajectory_controller/joint_trajectory
       ↓
8. move_group接收轨迹
   通过Action调用g1_controlros
       ↓
9. g1_controlros执行
   TrajectoryControl插值 → motor_command_buffer_
       ↓
10. LowCommandWriter发送
    /lowcmd → G1 Robot
       ↓
11. 机器人反馈状态
    /lowstate → motor_state_buffer_
       ↓
12. 发布关节状态
    /joint_states → MoveIt2更新
       ↓
13. RViz显示更新
```

**传统MoveIt流程（可选）**:
```
用户拖动Interactive Marker (RViz)
    ↓
move_group规划轨迹 (CHOMP)
    ↓
通过Action发送到g1_controlros
    ↓
(后续流程相同)
```

---

## 依赖关系

### 文件路径映射

```
/home/steve/g1ws/
├── unitree_ros2/                    # Unitree SDK和示例
│   ├── setup_local.sh               # 主环境配置脚本 ⭐
│   ├── example/src/                 # Unitree SDK头文件
│   │   ├── include/                 # C++ API
│   │   └── resource/                # DDS配置
│   └── g1duarm/                     # 本项目 ⭐
│       └── src/
│           ├── g1_description/
│           ├── g1_moveit_config/
│           └── g1_rosControl/
└── ws_moveit/                       # MoveIt2工作空间
    └── install/                     # MoveIt2安装包
```

### setup_local.sh分析

**位置**: `/home/steve/g1ws/unitree_ros2/setup_local.sh`

**核心内容**:
```bash
#!/bin/bash

# 1. Source ROS2 Humble
source /opt/ros/humble/setup.bash

# 2. Source MoveIt2工作空间
source /home/steve/g1ws/ws_moveit/install/setup.bash

# 3. Source Unitree示例工作空间
source /home/steve/g1ws/unitree_ros2/example/install/setup.bash
source /home/steve/g1ws/unitree_ros2/cyclonedds_ws/install/setup.bash

# 4. Source g1duarm工作空间
source /home/steve/g1ws/unitree_ros2/g1duarm/install/setup.bash

# 5. 设置Unitree SDK配置目录 ⭐⭐⭐
export UNITREE_SDK_CONFIG_DIR=/home/steve/g1ws/unitree_ros2/example/src/resource/

# 6. 配置DDS
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export CYCLONEDDS_URI=file:///home/steve/g1ws/unitree_ros2/g1duarm/cyclonedds.xml
```

**⚠️ 实机操作注意事项**:
1. **必须先source**: 每次新终端都要执行
   ```bash
   source /home/steve/g1ws/unitree_ros2/setup_local.sh
   ```

2. **网络配置**: 实机时需要修改`cyclonedds.xml`中的网络接口
   ```xml
   <NetworkInterfaceAddress>your_ethernet_interface</NetworkInterfaceAddress>
   ```

3. **SDK配置目录**: `UNITREE_SDK_CONFIG_DIR`必须指向正确的resource目录

---

## 编译与运行

### 编译流程

#### 完整编译
```bash
# 1. 进入工作空间
cd /home/steve/g1ws/unitree_ros2/g1duarm

# 2. Source环境
source /home/steve/g1ws/unitree_ros2/setup_local.sh

# 3. 编译所有包
colcon build --packages-select g1_description g1_moveit_config g1_rosControl g1_control_stag

# 4. 重新source安装空间
source install/setup.bash
```

#### 单独编译节点
```bash
cd /home/steve/g1ws/unitree_ros2/g1duarm

# 编译C++节点
colcon build --packages-select g1_rosControl
source install/setup.bash

# 编译Python节点
colcon build --packages-select g1_control_stag
source install/setup.bash
```

### 运行系统

#### 模式1: 仿真模式（无真实机器人，只启动MoveIt+RViz）
```bash
# Source环境
source /home/steve/g1ws/unitree_ros2/setup_local.sh

# 启动完整系统（MoveIt + RViz + move_group）
cd /home/steve/g1ws/unitree_ros2/g1duarm
ros2 launch src/g1_moveit_config/launch/demo_pure_bridge.launch.py
```

**预期输出**:
```
[move_group] You can start planning now!
[g1_controlros] G1 Example Node with MoveIt2 Bridge Initialized
[g1_controlros] TrajectoryControl: using simulated motor state (no /lowstate data)
```

#### 模式2: 策略控制模式（g1_control_stag + g1_controlmoveit）

**终端1: 启动MoveIt+RViz**
```bash
source /home/steve/g1ws/unitree_ros2/setup_local.sh
cd /home/steve/g1ws/unitree_ros2/g1duarm
ros2 launch src/g1_moveit_config/launch/demo_pure_bridge.launch.py
```

**终端2: 启动g1_controlmoveit**
```bash
source /home/steve/g1ws/unitree_ros2/setup_local.sh
ros2 run g1_rosControl g1_controlmoveit --ros-args -p active_arm:=left_arm
```

**终端3: 启动g1_control_stag**
```bash
source /home/steve/g1ws/unitree_ros2/setup_local.sh
ros2 run g1_control_stag g1_control_stag
```

**终端4: 使用策略节点**
```bash
# 选择手动输入模式
ros2 service call /select_manual_mode std_srvs/srv/Trigger

# 发送目标位姿
ros2 topic pub --once /manual_grasp_pose geometry_msgs/msg/PoseStamped \
'{
  header: {frame_id: "torso_link"},
  pose: {
    position: {x: 0.5, y: 0.2, z: 0.8},
    orientation: {x: 1.0, y: 0.0, z: 0.0, w: 0.0}
  }
}'
```

#### 模式3: 实机模式

**前置条件**:
1. G1机器人已开机并连接网络
2. 主机与机器人在同一网段
3. DDS配置正确

**启动步骤**:
```bash
# 1. 确认网络连接
ping <robot_ip>

# 2. Source环境
source /home/steve/g1ws/unitree_ros2/setup_local.sh

# 3. 启动系统
cd /home/steve/g1ws/unitree_ros2/g1duarm
ros2 launch src/g1_moveit_config/launch/demo_pure_bridge.launch.py

# 4. 检查是否收到真实数据
# 应该看到: "TrajectoryControl: using real motor state" (不再有WARNING)
```

### 使用流程

#### 方式1: 使用策略节点（推荐）

1. **启动所有节点** (3个终端)
   ```bash
   # 终端1: MoveIt+RViz
   ros2 launch src/g1_moveit_config/launch/demo_pure_bridge.launch.py
   
   # 终端2: MoveIt桥接
   ros2 run g1_rosControl g1_controlmoveit
   
   # 终端3: 策略控制
   ros2 run g1_control_stag g1_control_stag
   ```

2. **选择输入模式**
   ```bash
   # 手动模式
   ros2 service call /select_manual_mode std_srvs/srv/Trigger
   
   # 或YOLO模式
   ros2 service call /select_yolo_mode std_srvs/srv/Trigger
   ```

3. **发送目标位姿**
   ```bash
   # 手动模式示例
   ros2 topic pub --once /manual_grasp_pose geometry_msgs/msg/PoseStamped \
   '{header: {frame_id: "torso_link"}, 
     pose: {position: {x: 0.5, y: 0.2, z: 0.8}, 
            orientation: {x: 1.0, y: 0.0, z: 0.0, w: 0.0}}}'
   ```

4. **自动执行**
   - g1_control_stag验证输入
   - 发布到/grasp_point
   - g1_controlmoveit规划轨迹
   - demo_pure_bridge执行

#### 方式2: 使用RViz Interactive Markers（传统方式）

---

## 数据结构

### 1. LowCmd (电机命令)

**定义**: `unitree_hg::msg::LowCmd`
**路径**: `unitree/idl/hg/LowCmd_.hpp`

```cpp
struct LowCmd {
    uint8_t mode_pr;              // PR模式 (0=PR_MODE, 1=AB_MODE)
    uint8_t mode_machine;         // 机器模式
    
    // 29个电机的命令
    MotorCmd motor_cmd[29];       // 索引0-28
    
    uint32_t crc;                 // CRC校验
};

struct MotorCmd {
    uint8_t mode;                 // 电机模式 (0=Disable, 1=Enable)
    float q;                      // 目标位置 (rad) ⭐
    float dq;                     // 目标速度 (rad/s)
    float tau;                    // 前馈力矩 (N·m)
    float kp;                     // 位置增益 ⭐
    float kd;                     // 速度增益 ⭐
};
```

**电机索引映射** (关键):
```cpp
// 左臂: 15-21 (7个电机)
LEFT_SHOULDER_PITCH = 15  // 肩关节俯仰
LEFT_SHOULDER_ROLL  = 16  // 肩关节翻滚
LEFT_SHOULDER_YAW   = 17  // 肩关节偏航
LEFT_ELBOW          = 18  // 肘关节
LEFT_WRIST_YAW      = 19  // 腕关节偏航
LEFT_WRIST_ROLL     = 20  // 腕关节翻滚
LEFT_WRIST_PITCH    = 21  // 腕关节俯仰

// 右臂: 22-28 (7个电机)
RIGHT_SHOULDER_PITCH = 22
RIGHT_SHOULDER_ROLL  = 23
RIGHT_SHOULDER_YAW   = 24
RIGHT_ELBOW          = 25
RIGHT_WRIST_YAW      = 26
RIGHT_WRIST_ROLL     = 27
RIGHT_WRIST_PITCH    = 28
```

**增益参数** (按电机类型):
```cpp
enum MotorType { GEARBOX_S = 0, GEARBOX_M = 1, GEARBOX_L = 2 };

float GetMotorKp(MotorType type) {
    if (type == GEARBOX_S) return 40.0f;   // 手臂电机
    if (type == GEARBOX_M) return 80.0f;   // 中型电机
    if (type == GEARBOX_L) return 120.0f;  // 大型电机
}

float GetMotorKd(MotorType type) {
    if (type == GEARBOX_S) return 1.0f;
    if (type == GEARBOX_M) return 2.0f;
    if (type == GEARBOX_L) return 3.0f;
}
```

### 2. LowState (电机状态)

**定义**: `unitree_hg::msg::LowState`

```cpp
struct LowState {
    // 29个电机的状态
    MotorState motor_state[29];
    
    // IMU数据
    IMUState imu_state;
    
    uint32_t crc;
};

struct MotorState {
    uint8_t mode;                 // 当前模式
    float q;                      // 实际位置 (rad) ⭐
    float dq;                     // 实际速度 (rad/s)
    float ddq;                    // 加速度 (rad/s²)
    float tau_est;                // 估计力矩 (N·m)
    int16_t q_raw;                // 原始编码器值
    int16_t dq_raw;               // 原始速度
    int16_t ddq_raw;              // 原始加速度
    int8_t temperature;           // 温度 (°C)
    uint32_t lost;                // 丢包计数
};
```

### 3. JointState (ROS2标准)

**定义**: `sensor_msgs::msg::JointState`

```cpp
struct JointState {
    std_msgs::Header header;
    
    std::vector<std::string> name;      // 关节名称
    std::vector<double> position;       // 关节位置 (rad)
    std::vector<double> velocity;       // 关节速度 (rad/s)
    std::vector<double> effort;         // 关节力/力矩 (N or N·m)
};
```

**示例**:
```
name: ['left_shoulder_pitch', 'left_shoulder_roll', ...]
position: [-0.122, 0.034, ...]  # 来自motor_state[15].q, motor_state[16].q, ...
velocity: [0.0, 0.0, ...]
```

### 4. FollowJointTrajectory (Action)

**定义**: `control_msgs::action::FollowJointTrajectory`

```cpp
// Goal
struct Goal {
    trajectory_msgs::JointTrajectory trajectory;
    // trajectory.joint_names: ["left_shoulder_pitch", ...]
    // trajectory.points[]: 轨迹点序列
};

struct JointTrajectoryPoint {
    std::vector<double> positions;      // 目标位置
    std::vector<double> velocities;     // 目标速度
    builtin_interfaces::Duration time_from_start;  // 时间戳
};

// Result
struct Result {
    int32_t error_code;                 // 执行结果
    std::string error_string;
};

// Feedback
struct Feedback {
    std_msgs::Header header;
    std::vector<std::string> joint_names;
    JointTrajectoryPoint desired;       // 期望状态
    JointTrajectoryPoint actual;        // 实际状态
    JointTrajectoryPoint error;         // 误差
};
```

### 5. 内部数据结构 (g1_moveit_bridge)

```cpp
// 电机命令缓冲区
struct MotorCommand {
    std::array<float, 29> q_target;     // 目标位置
    std::array<float, 29> dq_target;    // 目标速度
    std::array<float, 29> kp;           // 位置增益
    std::array<float, 29> kd;           // 速度增益
    std::array<float, 29> tau_ff;       // 前馈力矩
};

// 电机状态缓冲区
struct MotorState {
    std::array<float, 29> q;            // 实际位置
    std::array<float, 29> dq;           // 实际速度
};

// 线程安全数据缓冲区
template<typename T>
class DataBuffer {
    void SetData(const T &new_data);    // 写入（TrajectoryControl调用）
    std::shared_ptr<const T> GetData(); // 读取（LowCommandWriter调用）
private:
    std::shared_ptr<T> data_;
    std::shared_mutex mutex_;           // 读写锁
};
```

---

## 常见问题

### 1. 配置问题

#### ❌ 问题: move_group崩溃，提示"No root/virtual joint"
**原因**: SRDF中virtual_joint配置错误

**解决方案**:
```xml
<!-- g1duarm/src/g1_moveit_config/config/g1.srdf -->
<!-- ❌ 错误: child是torso_link -->
<virtual_joint name="virtual_joint" type="fixed" parent_frame="odom" child_link="torso_link"/>

<!-- ✅ 正确: child是pelvis（URDF的root） -->
<virtual_joint name="virtual_joint" type="fixed" parent_frame="odom" child_link="pelvis"/>
```

#### ❌ 问题: Interactive Markers不显示
**原因**: RViz节点缺少kinematics参数

**解决方案**:
```python
# g1duarm/src/g1_moveit_config/launch/demo_pure_bridge.launch.py
rviz_node = Node(
    package='rviz2',
    executable='rviz2',
    parameters=[
        robot_description,
        robot_description_semantic,
        robot_description_kinematics,  # ⭐ 必须添加这一行
        kinematics_yaml,
    ],
)
```

#### ❌ 问题: "Controller dual_arm_controller not found"
**原因**: moveit_controllers.yaml中的控制器名称与bridge不匹配

**解决方案**:
```yaml
# ❌ 错误配置
controller_names:
  - dual_arm_controller

# ✅ 正确配置（匹配bridge的action servers）
controller_names:
  - left_arm_controller
  - right_arm_controller
```

### 2. 编译问题

#### ❌ 问题: 找不到Unitree SDK头文件
**错误信息**:
```
fatal error: unitree/idl/hg/LowCmd_.hpp: No such file or directory
```

**解决方案**:
```bash
# 1. 确认SDK路径存在
ls /home/steve/g1ws/unitree_ros2/example/src/include/unitree/

# 2. 重新source环境
source /home/steve/g1ws/unitree_ros2/setup_local.sh

# 3. 检查CMakeLists.txt中的include路径
include_directories(
  ../../../example/src/include  # 相对路径
)
```

#### ❌ 问题: MoveIt2库找不到
**解决方案**:
```bash
# 1. 确认MoveIt2已安装
apt list --installed | grep moveit

# 2. Source MoveIt2工作空间
source /home/steve/g1ws/ws_moveit/install/setup.bash

# 3. 或安装系统版本
sudo apt install ros-humble-moveit
```

### 3. 运行时问题

#### ❌ 问题: 轨迹执行超时 "Controller failed with error TIMED_OUT"
**原因**: frame_index循环逻辑错误导致succeed()未调用

**已修复**: `g1_moveit_bridge.cpp` line 523-530
```cpp
// ✅ 修复后的逻辑
size_t frame_index = left_trajectory_.points.size();  // 默认为最后
for (size_t i = 0; i < left_trajectory_.points.size(); ++i) {
    double point_time = ...;
    if (elapsed <= point_time) {
        frame_index = i;  // 只有未超时才更新
        break;
    }
}
// 现在当elapsed > 所有点时间，frame_index = points.size()，触发完成
```

#### ❌ 问题: "using simulated motor state (no /lowstate data)"
**情况1 - 正常**: 仿真模式，无真实机器人
**情况2 - 异常**: 实机模式但未收到数据

**排查步骤**:
```bash
# 1. 检查/lowstate话题
ros2 topic list | grep lowstate

# 2. 检查是否有数据
ros2 topic echo /lowstate --once

# 3. 检查DDS配置
echo $RMW_IMPLEMENTATION  # 应该是 rmw_cyclonedds_cpp
echo $CYCLONEDDS_URI      # 应该指向cyclonedds.xml

# 4. 检查网络连接（实机）
ping <robot_ip>
```

#### ❌ 问题: 电机命令发送但机器人不动
**可能原因**:
1. **模式未切换**: 机器人未进入运动控制模式
2. **增益为零**: kp/kd值未正确设置
3. **安全保护**: 机器人检测到异常并锁定

**排查**:
```bash
# 1. 检查/lowcmd发布的内容
ros2 topic echo /lowcmd --once

# 应该看到:
# motor_cmd[15].q: -0.122      # 非零目标位置
# motor_cmd[15].kp: 40.0       # 正确增益
# motor_cmd[15].kd: 1.0
# motor_cmd[15].mode: 1        # Enable

# 2. 确认TrajectoryControl正在运行
# 日志应该显示正在处理轨迹点
```

### 4. 性能问题

#### ⚠️ 注意: 控制频率
- **TrajectoryControl**: 2ms (500Hz)
- **LowCommandWriter**: 2ms (500Hz)
- **PublishJointStates**: 10ms (100Hz)

**保持高频率的重要性**:
- 低于100Hz可能导致轨迹跟踪不平滑
- 与Unitree SDK的期望频率匹配

### 5. 规划失败

#### ❌ 问题: "PLANNING_FAILED" 或 "NO_SOLUTION_FOUND"
**常见原因**:
1. 目标不可达（IK无解）
2. 碰撞检测失败
3. 规划时间不足

**解决方案**:
```yaml
# 调整规划器参数 (g1duarm/src/g1_moveit_config/config/chomp_planning.yaml)
chomp:
  planning_time_limit: 10.0      # 增加规划时间
  max_iterations: 200            # 增加迭代次数
  
  ridge_factor: 0.01             # 调整平滑度
  learning_rate: 0.01
```

**使用不同规划器**:
```python
# 在RViz Motion Planning面板
# Context标签 → Planning Library → 选择 OMPL 或 CHOMP
```

### 6. SRDF Planning Groups配置

#### ⚠️ 注意: 不要使用chain定义
**错误配置**:
```xml
<!-- ❌ Chain方式容易出错 -->
<group name="left_arm">
    <chain base_link="torso_link" tip_link="left_wrist_pitch_link"/>
</group>
```

**正确配置**:
```xml
<!-- ✅ 明确列出所有关节 -->
<group name="left_arm">
    <joint name="left_shoulder_pitch"/>
    <joint name="left_shoulder_roll"/>
    <joint name="left_shoulder_yaw"/>
    <joint name="left_elbow"/>
    <joint name="left_wrist_yaw"/>
    <joint name="left_wrist_roll"/>
    <joint name="left_wrist_pitch"/>
</group>
```

---

## 调试技巧

### 查看话题
```bash
# 列出所有话题
ros2 topic list

# 查看关键话题
ros2 topic echo /joint_states
ros2 topic echo /lowcmd
ros2 topic echo /lowstate

# 查看话题频率
ros2 topic hz /lowcmd
```

### 查看节点信息
```bash
# 列出所有节点
ros2 node list

# 查看节点详情
ros2 node info /g1_moveit_bridge

# 查看action servers
ros2 action list
```

### 查看TF树
```bash
# 安装工具
sudo apt install ros-humble-tf2-tools

# 查看TF树
ros2 run tf2_tools view_frames

# 生成tf_tree.pdf
evince frames.pdf
```

### RViz可视化
- **Displays → MotionPlanning → Query Goal State**: 查看目标位姿
- **Displays → MotionPlanning → Planned Path**: 查看规划轨迹
- **Displays → TF**: 查看坐标系
- **Displays → RobotModel**: 调整机器人透明度

---

## 参考资料

- [MoveIt2 Documentation](https://moveit.picknik.ai/humble/index.html)
- [Unitree Robotics SDK](https://github.com/unitreerobotics)
- [ROS2 Humble Documentation](https://docs.ros.org/en/humble/)
- [CHOMP Planner](http://www.nathanratliff.com/thesis-research/chomp)

---

## 维护者

- **项目**: G1 Dual Arm MoveIt2 Integration
- **版本**: 1.0.0
- **ROS版本**: ROS2 Humble
- **MoveIt版本**: MoveIt2 2.5.x

---

## License

本项目遵循 [Apache 2.0 License](LICENSE)