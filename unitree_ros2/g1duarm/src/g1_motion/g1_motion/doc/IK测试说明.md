# IK 函数测试说明

## 测试目的

验证 `ik_kinematicFunction()` 三个子模块的实现是否符合设计文档 A.1 的要求：

1. **`ik_nullSpaceSeeding()`** - A.1.1: 零空间种子生成
   - 根据 `target_pose` 解析目标腕部位置 `p_wrist`
   - 计算肩部到腕部的向量，确定臂平面
   - 在臂角 ψ ∈ [-π, π] 范围内均匀采样 N 个值
   - 对每个 ψ，利用几何关系计算肘部位置 `p_elbow`
   - 通过逆几何/解析公式，生成对应的种子关节角

2. **`ik_solveJoints()`** - A.1.2: IK 求解
   - 调用 MoveIt `RobotState::setFromIK()` 进行 IK 求解

3. **`ik_jointCostFunction()`** - A.1.3: 代价函数
   - 评价函数: $C_{total} = \lambda_1 C_{displ} + \lambda_2 C_{limit} + \lambda_3 C_{manip} + \lambda_4 C_{flip}$
   - `C_displ`: 加权关节位移成本
   - `C_limit`: 关节限位成本 (U型函数)
   - `C_manip`: 可操作度成本 (基于 Yoshikawa Index)
   - `C_flip`: 连续性成本 (检测关节跳变)

## 运行方法

### 1. 启动 MoveIt (Terminal 1)

```bash
cd ~/g1ws/unitree_ros2/g1duarm
source install/setup.bash
ros2 launch g1_startup g1_startup.launch.py use_executor:=false use_controlros:=false
```

### 2. 运行 IK 测试 (Terminal 2)

```bash
cd ~/g1ws/unitree_ros2/g1duarm
source install/setup.bash
ros2 run g1_motion test_ik_functions
```

## 默认测试参数

程序会自动运行一个默认测试：
- **手臂**: left (左臂)
- **Frame**: torso_link
- **Position**: [0.32, 0.15, 0.015] m
- **Orientation**: [0, 0, 0, 1] (无旋转)
- **初始关节角**: 来自 `g1_joint_config.yaml` 的 `pre_grasp_mode`

## 交互模式

默认测试完成后，进入交互模式：

```
Input [arm x y z]: left 0.30 0.20 0.10
Input [arm x y z]: right 0.32 -0.15 0.015
Input [arm x y z]: left 0.30 0.20 0.10 0 0.707 0 0.707  # 带姿态
Input [arm x y z]: d  # 重新运行默认测试
Input [arm x y z]: q  # 退出
```

## 输出内容

### 1. q_seedJoints[N]
每个臂角 ψ 对应的种子关节角，共 8 个种子：
```
Seed[0] (ψ=-3.14 rad): [0.5234, 0.1000, -1.5708, -0.8234, ...]
Seed[1] (ψ=-2.24 rad): [0.4521, 0.0823, -1.1234, -0.7856, ...]
...
```

### 2. q_sol[N]
每个种子经 MoveIt IK 求解后的结果：
```
q_sol[0]: ✓ [0.3456, 0.2345, -1.2345, -0.5678, ...]
q_sol[1]: ✗ FAILED (IK 无解)
q_sol[2]: ✓ [0.3789, 0.1234, -0.9876, -0.4321, ...]
...
```

### 3. Cost 分量
每个有效解的代价分量：
```
Index    C_displ    C_limit    C_manip    C_flip     C_total    Valid
────────────────────────────────────────────────────────────────────
0        0.3456     1.2345     0.5678     0.0000     4.5678     YES
2        0.2345     0.9876     0.4567     0.0000     3.4567     YES
...
```

### 4. 最优解
选择 `is_valid=true` 且 `C_total` 最小的解：
```
【最优解】 Index = 2

最终 q_sol:
  [0] shoulder_pitch:   0.3789 rad ( 21.71°)
  [1] shoulder_roll:    0.1234 rad (  7.07°)
  [2] shoulder_yaw:    -0.9876 rad (-56.58°)
  [3] elbow:           -0.4321 rad (-24.76°)
  [4] wrist_roll:       0.0567 rad (  3.25°)
  [5] wrist_pitch:      0.0234 rad (  1.34°)
  [6] wrist_yaw:        0.0012 rad (  0.07°)

最终 Cost 分量:
  C_displ (加权关节位移):  0.234567
  C_limit (关节限位):      0.987654
  C_manip (可操作度):      0.456789
  C_flip  (连续性):        0.000000
  ─────────────────────────────────
  C_total (总代价):        3.456789
```

### 5. FK 验证
验证 IK 解的准确性：
```
FK 末端 Link: left_wrist_yaw_link
FK Position:    [0.320001, 0.149998, 0.015002] m
FK Orientation: [0.000001, 0.000002, 0.000001, 1.000000]

【误差分析】
  Position Error:    0.000005 m (0.005 mm)
  Orientation Error: 0.001 deg
  ✅ IK 解精度: EXCELLENT (pos < 1mm, angle < 1°)
```

## 代价函数权重 (默认值)

| 参数 | 值 | 说明 |
|------|-----|------|
| λ_displ | 3.0 | 关节位移权重 |
| λ_limit | 2.0 | 关节限位权重 |
| λ_manip | 1.0 | 可操作度权重 |
| λ_flip | 4.0 | 连续性权重 |
| flip_threshold | 1.5 rad | Flip 检测阈值 |

关节位移权重 (大臂 > 手腕):
- `[1.0, 1.0, 1.0, 0.8, 0.2, 0.2, 0.2]`

## 常见问题

### 1. 无法连接 robot_description
**原因**: MoveIt 未启动
**解决**: 先在另一个终端启动 g1_startup

### 2. 所有 IK 解都失败
**原因**: 目标位置超出工作空间
**解决**: 尝试更近的目标位置，如 `[0.25, 0.10, 0.05]`

### 3. 所有解被 flip 淘汰
**原因**: 初始关节角与所有解差异过大
**解决**: 
- 调整 `flip_threshold` 参数
- 使用更接近目标的初始关节角
