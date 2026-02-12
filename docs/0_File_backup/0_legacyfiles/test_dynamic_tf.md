# 动态TF测试说明

## 修改内容

### 1. 代码修改
- **g1_controlros.cpp**: 
  - 添加了 `tf2_ros::TransformBroadcaster` 用于发布动态TF
  - 添加了 `base_position_` 和 `base_orientation_` 成员变量存储基座位姿
  - 在 `PublishJointStates()` 末尾调用 `PublishBaseTF()` 以50Hz发布odom→pelvis变换
  - 新增 `PublishBaseTF()` 函数实现动态TF广播

- **demo_pure_bridge.launch.py**:
  - 移除了静态TF节点 `static_transform_publisher`
  - 添加注释说明TF现在由g1_controlros动态发布

- **package.xml**:
  - 添加了 `tf2_ros`, `tf2_geometry_msgs`, `geometry_msgs` 依赖

### 2. 当前默认值
```cpp
base_position_ = {0.0, 0.0, 1.0};  // x, y, z (单位: 米)
base_orientation_ = {0.0, 0.0, 0.0, 1.0};  // quaternion (x, y, z, w)
```

## 测试步骤

### 1. 重启系统
```bash
# 关闭当前运行的节点 (Ctrl+C)
# 重新启动
source /home/ntu/g1ws/unitree_ros2/setup.sh
ros2 launch g1_moveit_config demo_pure_bridge.launch.py
```

### 2. 验证TF树
打开新终端：
```bash
# 查看TF树
ros2 run tf2_tools view_frames

# 或实时监控odom→pelvis变换
ros2 run tf2_ros tf2_echo odom pelvis
```

应该看到：
- Translation: [0.0, 0.0, 1.0]
- Rotation (quaternion): [0.0, 0.0, 0.0, 1.0]
- **注意**: 时间戳应该实时更新（不是静态的）

### 3. 在RViz中验证
- Fixed Frame设置为 `odom`
- 添加 `TF` 显示
- 应该看到从odom到pelvis的动态连接

## 后续WBC集成

当引入WBC（全身控制）后，可以在WBC控制器中更新基座位姿：

```cpp
// 在WBC控制循环中更新
base_position_[0] = wbc_computed_x;
base_position_[1] = wbc_computed_y;
base_position_[2] = wbc_computed_z;

base_orientation_[0] = wbc_quat_x;
base_orientation_[1] = wbc_quat_y;
base_orientation_[2] = wbc_quat_z;
base_orientation_[3] = wbc_quat_w;
```

这些值会在下一次 `PublishJointStates()` 调用时自动发布到TF树。

## 优势

1. **动态更新**: TF随机器人真实位姿实时更新
2. **WBC兼容**: 可以轻松集成全身控制器的基座状态
3. **规划准确**: MoveIt规划基于实际的机器人基座位置
4. **统一频率**: TF以50Hz更新，与joint_states同步
