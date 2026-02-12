# G1 Motion Control ROS Node

完整的双模式控制节点，支持LC_MODE（低级全身控制）和HC_MODE（高级控制+手臂覆盖）。

## 架构修正（对应PDF问题）

### 1.1 模式切换统一入口
- 提供 `/switch_to_lc_mode` 和 `/switch_to_hc_mode` 服务
- 实现完整切换序列：停止旧输出 → 对齐LP → Weight ramp → 启动新输出
- 避免无命令窗口和控制权冲突

### 1.2 HC输出裁剪层
- `BuildHcUpperCommand()`: 仅填充arm+waist（17个关节），腿部保持0
- `BuildLcFullBodyCommand()`: 填充全身29个关节
- Weight通道使用独立的WEIGHT_GATE_INDEX(29)

### 1.3 LP使用边界
- LC模式：LP全身有效（29维）
- HC模式：LP仅upper有效（arm+waist），腿部为stale数据禁止读取
- joint_states永远使用q_meas，不使用LP

### 2.3 分离控制和发布频率
- 控制循环：固定2ms（500Hz）
- 发布循环：LC=2ms, HC=20ms
- 避免HC模式下500Hz发送导致的通信拥塞

## 编译

```bash
cd ~/unitree_ros2/g1duarm
colcon build --packages-select g1_rosControl
source install/setup.bash
```

## 运行

```bash
# 使用默认配置
ros2 run g1_rosControl g1_motion_controlros

# 指定配置文件
ros2 run g1_rosControl g1_motion_controlros /path/to/config.yaml
```

## 配置文件

配置文件位于 `config/g1_joint_config.yaml`，包含：
- home_mode: 站立姿态的29个关节角度（单位：弧度）

## ROS2 接口

### Topics
- `/lowcmd` (LC模式) 或 `/arm_sdk` (HC模式) - 发布LowCmd
- `/lowstate` - 订阅LowState
- `/joint_states` - 发布关节状态（50Hz）

### Services
- `/reset_to_home` - 复位到HOME状态
- `/reset_to_grasp_place` - 切换到GRASP_PLACE状态
- `/LC_Mode` - 切换到LC模式
- `/HC_Mode` - 切换到HC模式（需要高级运控就绪）

### Action Servers
- `/left_arm_controller/follow_joint_trajectory` - 左臂MoveIt2接口
- `/right_arm_controller/follow_joint_trajectory` - 右臂MoveIt2接口

## 状态机

### 控制模式
- **LC_MODE**: 低级控制模式，接管全身29个关节
- **HC_MODE**: 高级控制模式，仅接管手臂+腰部17个关节

### 机器人状态
- **HOME_STATE**: 插值到home位置
- **GRASP_PLACE_STATE**: 抓取/放置状态
  - GP_HOLD: 保持当前位置
  - GP_PLANEXE: 执行MoveIt2轨迹

## 关键特性

1. **线程安全**: 使用DataBuffer模板类实现shared_mutex保护
2. **Weight平滑过渡**: HC模式权重在1.5秒内线性变化（0→1或1→0）
3. **轨迹插值**: 线性插值MoveIt2轨迹，支持多waypoint
4. **错误检测**: 关节误差超过3°时abort轨迹
5. **CRC校验**: 所有LowCmd消息包含CRC32校验

## 依赖

- ROS2 Humble
- unitree_hg (Unitree G1 消息定义)
- yaml-cpp
- unitree_sdk2 (G1 Motion Switch Client)
- control_msgs (MoveIt2)
