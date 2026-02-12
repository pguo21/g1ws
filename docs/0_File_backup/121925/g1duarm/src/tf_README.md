# TF树结构与静态/动态TF说明

## 当前TF树结构

```
odom (世界坐标系)
  └─ [static_tf: z=1.0m] pelvis (骨盆/浮动基座)
      └─ [waist_yaw_joint] waist_yaw_link
          └─ [waist_roll_joint] waist_roll_link
              └─ [waist_pitch_joint] torso_link (腰部/规划基准)
                  ├─ [shoulder_pitch/roll/yaw] ... → L_gripper_tcp (左臂末端)
                  ├─ [shoulder_pitch/roll/yaw] ... → R_gripper_tcp (右臂末端)
                  └─ [其他腰部连接部件]
```

---

## 静态TF配置

### 当前实现位置
**文件**: `g1duarm/src/g1_moveit_config/launch/g1_moveit_planning.launch.py`

```python
# 第102-109行
# Static transform: odom -> pelvis (1.0m height for standing robot)
static_tf_node = Node(
    package="tf2_ros",
    executable="static_transform_publisher",
    name="odom_to_pelvis_tf", 
    arguments=["0", "0", "1.0", "0", "0", "0", "odom", "pelvis"],
    output="screen",
)
```

### 参数说明
```bash
static_transform_publisher x y z qx qy qz qw parent_frame child_frame
                          │ │ │  └─────┬─────┘
                          │ │ │      姿态(四元数)
                          │ │ │
                          └─┴─┴─ 位置(米)
```

**当前值**:
- **位置**: `[0, 0, 1.0]` - pelvis在odom上方1.0米（机器人站立高度）
- **姿态**: `[0, 0, 0, 1]` - 无旋转（pelvis与odom方向一致）
- **坐标系**: `odom` → `pelvis`

---

## 静态TF的三大作用

### 1. MoveIt Planning Frame的锚点
- **MoveIt默认planning frame**: `odom`（世界坐标系）
- **手臂运动学链**: `torso_link` → ... → `L/R_gripper_tcp`
- **依赖**: MoveIt需要完整TF链 `odom → pelvis → torso_link` 来计算FK/IK

**如果缺失**:
```
[ERROR] Could not find transform from odom to torso_link
[ERROR] Planning failed: No transform available
```

### 2. 运动学链的完整性
**URDF定义** (`g1_body29_hand14.urdf`):
```xml
<!-- 第7-11行 -->
<link name="odom"></link>
<joint name="floating_base_joint" type="floating">
    <parent link="odom"/>
    <child link="pelvis"/>
</joint>
```

**MoveIt规划组** (`g1.srdf`):
```xml
<!-- 第40-41行 -->
<group name="left_arm">
    <chain base_link="torso_link" tip_link="L_gripper_tcp"/>
</group>
```

**完整链**: `odom` → (static_tf) → `pelvis` → (腰部3关节) → `torso_link` → (手臂7关节) → `gripper_tcp`

### 3. 输入坐标验证的参考系
**g1_control_stag验证** (`g1_control_stag_node.py`):
```python
# 第234行
if msg.header.frame_id != self.robot_base_frame:  # 'torso_link'
    self.get_logger().error(f"Invalid frame_id: {msg.header.frame_id}")
```

- 所有抓取目标必须在`torso_link`坐标系
- `torso_link`在世界坐标系的位置由TF树决定
- TF树断裂 → 坐标转换失败 → 验证失败

---

## 动态TF适配方案

### 为什么需要动态TF？

**静态TF的局限性**:
- ❌ 假定机器人pelvis位置固定在`[0, 0, 1.0]`
- ❌ 无法反映机器人真实运动（行走、蹲下、倾斜）
- ❌ WBC（全身控制器）需要实时base位姿反馈
- ❌ RL训练需要与仿真环境保持一致的状态估计

**动态TF的优势**:
- ✅ 实时反映pelvis的真实位姿（从IMU+运动学估计）
- ✅ 支持动态平衡和全身运动
- ✅ WBC可以基于准确的base状态进行优化
- ✅ RL策略可以直接迁移到真实机器人

---

## 动态TF所需的控制器架构

### 控制器类型：状态估计器 (State Estimator)

**核心功能**:
```
输入: IMU数据 + 关节编码器 + 足端接触力
  ↓
状态融合算法 (EKF/UKF/Complementary Filter)
  ↓
输出: pelvis位姿 [x, y, z, roll, pitch, yaw]
  ↓
发布动态TF: odom → pelvis
```

### 完整工程流程

```
┌──────────────────────────────────────────────────────────────┐
│  第1层：硬件数据采集                                            │
├──────────────────────────────────────────────────────────────┤
│  • Unitree SDK → /lowstate (500Hz)                           │
│    - IMU: 加速度、角速度、四元数                                │
│    - 关节: 位置、速度、力矩                                     │
│    - 足端: 接触力估计                                          │
└────────────────────┬─────────────────────────────────────────┘
                     │
                     ↓
┌──────────────────────────────────────────────────────────────┐
│  第2层：状态估计器节点 (新增)                                   │
├──────────────────────────────────────────────────────────────┤
│  节点名: g1_state_estimator                                   │
│  频率: 200Hz (5ms周期)                                        │
│                                                               │
│  算法选择:                                                     │
│  方案A: 扩展卡尔曼滤波 (EKF)                                   │
│    - 状态量: [x, y, z, vx, vy, vz, roll, pitch, yaw, ...]   │
│    - 观测量: IMU + 足端运动学                                  │
│    - 库: robot_localization (ROS2包)                         │
│                                                               │
│  方案B: 互补滤波 (Complementary Filter)                        │
│    - 高频: IMU积分                                            │
│    - 低频: 足端运动学校正                                      │
│    - 优点: 计算轻量、实时性好                                  │
│                                                               │
│  方案C: MuJoCo/Isaac Gym估计器                                │
│    - 仿真环境直接提供ground truth                              │
│    - 真机部署时替换为方案A/B                                   │
│                                                               │
│  输出:                                                        │
│  • /tf (TransformStamped)                                    │
│    - odom → pelvis 动态变换                                   │
│  • /odom (Odometry)                                          │
│    - 位置、速度、协方差                                        │
└────────────────────┬─────────────────────────────────────────┘
                     │
                     ↓
┌──────────────────────────────────────────────────────────────┐
│  第3层：全身控制器 (WBC) - 可选                                 │
├──────────────────────────────────────────────────────────────┤
│  节点名: g1_wbc_controller                                    │
│  频率: 200-500Hz                                              │
│                                                               │
│  输入:                                                        │
│  • TF: odom → pelvis (实时base位姿)                           │
│  • 手臂目标轨迹 (从MoveIt)                                     │
│  • 腿部支撑状态                                                │
│                                                               │
│  优化目标:                                                     │
│  • 最小化: 关节力矩 + 平衡误差                                 │
│  • 约束: ZMP稳定性 + 关节限位 + 碰撞避免                        │
│                                                               │
│  输出:                                                        │
│  • 全身关节控制命令 (29个电机)                                 │
│  • 包括手臂(14) + 腿部(12) + 腰部(3)                          │
└────────────────────┬─────────────────────────────────────────┘
                     │
                     ↓
┌──────────────────────────────────────────────────────────────┐
│  第4层：现有系统 (保持不变)                                     │
├──────────────────────────────────────────────────────────────┤
│  • g1_controlmoveit: 手臂规划 (基于实时TF)                     │
│  • g1_controlros: 电机控制                                    │
│  • MoveIt move_group: 运动规划                                │
└──────────────────────────────────────────────────────────────┘
```

---

## 实现步骤

### Phase 1: 基础动态TF（最小实现）

**目标**: 替换静态TF为动态TF，保持现有功能

**步骤**:
1. 在`g1_controlros.cpp`中添加TF广播器
   ```cpp
   #include <tf2_ros/transform_broadcaster.h>
   
   class G1ControlROS {
   private:
       std::unique_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
       
   public:
       void publishOdomToPelvisTF() {
           // 从SDK读取IMU
           auto imu = robot_->getImuState();
           
           geometry_msgs::msg::TransformStamped t;
           t.header.stamp = this->now();
           t.header.frame_id = "odom";
           t.child_frame_id = "pelvis";
           
           // 简化版本：仅使用IMU姿态，位置固定
           t.transform.translation.x = 0.0;
           t.transform.translation.y = 0.0;
           t.transform.translation.z = 1.0;  // 保持站立高度
           
           t.transform.rotation.x = imu.quaternion[0];
           t.transform.rotation.y = imu.quaternion[1];
           t.transform.rotation.z = imu.quaternion[2];
           t.transform.rotation.w = imu.quaternion[3];
           
           tf_broadcaster_->sendTransform(t);
       }
   };
   ```

2. 在主循环中调用（500Hz）
   ```cpp
   void timerCallback() {
       publishOdomToPelvisTF();  // 发布动态TF
       // ... 其他控制逻辑
   }
   ```

3. 注释掉launch文件中的静态TF
   ```python
   # static_tf_node = Node(...)  # 改为动态TF
   ```

**验证**:
```bash
# 检查TF发布频率
ros2 topic hz /tf

# 查看TF树
ros2 run tf2_tools view_frames
```

---

### Phase 2: 完整状态估计器（推荐WBC）

**新建节点**: `g1_state_estimator.cpp`

**核心算法**:
```cpp
class G1StateEstimator {
private:
    // 状态变量 [x, y, z, vx, vy, vz, roll, pitch, yaw, wx, wy, wz]
    Eigen::VectorXd state_;
    Eigen::MatrixXd covariance_;
    
public:
    void updateEKF(const ImuData& imu, const JointState& joints) {
        // 1. 预测步骤（基于IMU）
        predictState(imu.accel, imu.gyro);
        
        // 2. 更新步骤（基于足端运动学）
        Eigen::Vector3d foot_position = computeFootFK(joints);
        updateStateWithObservation(foot_position);
        
        // 3. 发布TF
        publishTF();
    }
    
    Eigen::Vector3d computeFootFK(const JointState& joints) {
        // 正运动学: pelvis → 腿部关节 → 足端
        // 如果足端接触地面，可以推算pelvis高度
        return foot_pos_in_world;
    }
};
```

**集成到系统**:
```python
# g1_moveit_planning.launch.py
state_estimator_node = Node(
    package='g1_state_estimation',
    executable='g1_state_estimator',
    parameters=[{'use_ekf': True, 'publish_rate': 200}]
)
```

---

### Phase 3: WBC全身控制器集成

**节点**: `g1_wbc_controller.cpp`

**与MoveIt协同**:
```cpp
class G1WBCController {
public:
    void updateWBC() {
        // 1. 获取MoveIt手臂轨迹
        auto arm_traj = getArmTrajectoryFromMoveIt();
        
        // 2. 获取当前base状态（从TF）
        auto base_pose = getBasePoseFromTF();
        
        // 3. 构建全身优化问题
        OptimizationProblem qp;
        qp.addCost("minimize_torque");
        qp.addCost("track_arm_trajectory", arm_traj);
        qp.addConstraint("zmp_stability", base_pose);
        qp.addConstraint("joint_limits");
        
        // 4. 求解QP
        auto solution = qp.solve();
        
        // 5. 发送全身控制命令
        sendMotorCommands(solution.joint_torques);
    }
};
```

---

## 调试检查清单

### 动态TF切换后必查

#### ✅ 1. TF发布频率
```bash
ros2 topic hz /tf
# 期望: 200-500Hz（与控制频率一致）
```

#### ✅ 2. TF链完整性
```bash
ros2 run tf2_ros tf2_echo odom torso_link
# 应输出实时变换，无ERROR
```

#### ✅ 3. TF时间戳同步
```bash
ros2 topic echo /tf --field transforms[0].header.stamp
# 时间戳应连续递增，无跳变
```

#### ✅ 4. MoveIt规划验证
```bash
# 发送测试抓取点
ros2 topic pub --once /manual_grasp_pose geometry_msgs/msg/PoseStamped \
  "{header: {frame_id: 'torso_link'}, 
    pose: {position: {x: 0.4, y: 0.2, z: 0.3}}}"

# 检查规划是否成功
ros2 topic echo /move_group/result
```

#### ✅ 5. 状态估计精度
```bash
# 对比估计值与真值（仿真环境）
ros2 topic echo /odom  # 估计器输出
ros2 topic echo /ground_truth/odom  # 仿真真值
```

---

## 参数调优指南

### 状态估计器参数

```yaml
g1_state_estimator:
  ros__parameters:
    # EKF参数
    process_noise_position: 0.01      # 位置过程噪声
    process_noise_velocity: 0.1       # 速度过程噪声
    process_noise_orientation: 0.001  # 姿态过程噪声
    
    # 观测噪声
    imu_accel_noise: 0.05
    imu_gyro_noise: 0.01
    foot_contact_noise: 0.02
    
    # 更新频率
    publish_rate: 200  # Hz
    
    # 初始协方差
    initial_position_cov: 0.1
    initial_velocity_cov: 0.5
```

### WBC控制器参数

```yaml
g1_wbc_controller:
  ros__parameters:
    # 优化权重
    weight_torque_min: 1.0
    weight_tracking: 100.0
    weight_balance: 50.0
    
    # 约束参数
    zmp_margin: 0.02  # 米
    max_joint_torque: 80.0  # Nm
    
    # 控制频率
    control_rate: 500  # Hz
```

---

## 常见问题

### Q1: 动态TF导致MoveIt规划失败
**原因**: TF抖动或延迟
**解决**:
```cpp
// 增加TF缓冲区大小
tf_buffer_ = std::make_shared<tf2_ros::Buffer>(
    this->get_clock(), 
    tf2::durationFromSec(10.0)  // 10秒缓冲
);
```

### Q2: 状态估计漂移
**原因**: 足端打滑或IMU偏置
**解决**:
```yaml
# 增加观测权重，减少IMU积分误差
imu_accel_noise: 0.1  # 增大噪声 → 降低IMU权重
foot_contact_noise: 0.01  # 减小噪声 → 增加足端权重
```

### Q3: WBC与MoveIt冲突
**原因**: 同时控制同一关节
**解决**:
```cpp
// WBC仅控制腿部+腰部，手臂交给MoveIt
wbc.setControlledJoints({
    "left_hip_*", "right_hip_*",   // 腿部
    "waist_*"                       // 腰部
});
// 手臂关节从MoveIt轨迹中读取，作为WBC的跟踪目标
```

---

## 总结

| 特性 | 静态TF | 动态TF |
|------|--------|--------|
| **实现难度** | 简单（1行代码） | 中等（需状态估计器） |
| **适用场景** | 固定站姿抓取 | 动态平衡+全身运动 |
| **WBC兼容性** | ❌ 无法反馈真实状态 | ✅ 完整闭环控制 |
| **RL训练** | ⚠️ 需单独处理 | ✅ 无缝迁移 |
| **调试复杂度** | 低 | 高（需调优估计器） |

**建议路线**:
1. **当前阶段**: 保持静态TF，专注于手臂规划优化
2. **WBC准备**: 实现Phase 1（IMU姿态动态TF）
3. **完整WBC**: 实现Phase 2（EKF状态估计器）+ Phase 3（全身优化控制）
