# 🧪 重复性测试说明

## 问题描述
用户发现：连续3次输入相同的目标位姿 `left 1.0 0.5 0.5`，每次机器人的姿态都不同，末端位置也在变化。

## 根本原因
**MoveIt2规划时没有使用当前真实的关节状态作为起点！**

### 原来的代码问题
```python
request = MotionPlanRequest()
request.group_name = planning_group
# ... 其他参数
# ❌ 缺少 start_state - MoveIt2会使用自己维护的状态（可能过时）
```

### 修复后的代码
```python
request = MotionPlanRequest()
request.group_name = planning_group
# ... 其他参数

# ✅ 添加当前关节状态作为规划起点
if len(self.current_joint_state) > 0:
    start_state = RobotState()
    start_state.joint_state = JointState()
    start_state.joint_state.header.stamp = self.get_clock().now().to_msg()
    start_state.joint_state.name = list(self.current_joint_state.keys())
    start_state.joint_state.position = list(self.current_joint_state.values())
    request.start_state = start_state
```

## 为什么会导致不同姿态？

### 场景1：没有 start_state
1. 第1次规划：MoveIt2从"初始姿态"规划到目标
2. 机器人执行，到达某个姿态A
3. 第2次规划：MoveIt2**仍然从"初始姿态"规划**（没更新）
4. MoveIt2发现当前实际在A点，但规划是从初始点出发
5. 控制器尝试执行，导致姿态变化

### 场景2：有 start_state（修复后）
1. 第1次规划：从当前状态规划到目标
2. 机器人执行，到达目标位置
3. 第2次规划：**从实际当前位置**（目标位置）规划到相同目标
4. MoveIt2发现已经在目标位置，生成极短或零运动轨迹
5. 机器人保持不动 ✅

## 测试步骤

### 1. 重启系统
```bash
cd /home/steve/g1ws/test_pipeline
./run_interactive_control.sh
```

### 2. 基线测试（应该保持不动）
```
home          # 回到初始位置
left 0.35 0.25 0.3    # 移动到目标A
left 0.35 0.25 0.3    # 再次发送相同目标 - 应该不动！
left 0.35 0.25 0.3    # 第三次 - 应该仍然不动！
```

**预期结果**：
- 第1次：机器人移动到目标位置
- 第2次：机器人几乎不动（或只有微小调整）
- 第3次：机器人完全不动

### 3. 不同位置测试
```
home
left 0.4 0.3 0.4     # 位置B
left 0.4 0.3 0.4     # 应该不动
home
left 0.4 0.3 0.4     # 再次从home到位置B - 应该和第一次相同
```

**预期结果**：
- 从home到位置B的路径应该是可重复的
- 在位置B时，重复发送相同目标应该不动

### 4. 极限测试（用户原始输入）
```
home
left 1.0 0.5 0.5     # 第1次
left 1.0 0.5 0.5     # 第2次 - 应该不动
left 1.0 0.5 0.5     # 第3次 - 应该不动
```

**注意**：(1.0, 0.5, 0.5) 可能超出工作范围，如果规划失败是正常的。

## 判断标准

### ✅ 修复成功的表现
- 第2次和第3次输入相同坐标时，终端显示：
  ```
  ⏳ 正在规划和执行，请稍候...
  ✅ 左臂已到达目标位置
  ```
  执行时间 < 1秒（因为几乎不需要移动）

- PyBullet窗口中机器人几乎不动

### ❌ 仍有问题的表现
- 每次都需要几秒钟规划
- PyBullet中看到明显的运动
- 末端位置明显变化

## 其他可能的问题

如果修复后仍有问题，可能是：

1. **IK求解器的随机性**
   - RRTConnect规划器有随机性
   - 可以尝试其他规划器（如PRM）

2. **容差太大**
   - 当前姿态容差：0.2弧度
   - 可以减小容差值

3. **控制器精度问题**
   - 控制器的goal_tolerance设置
   - 检查 `/dual_arm_controller` 的参数

4. **TF延迟**
   - pelvis frame可能在更新
   - 检查TF树是否稳定

## 日志关键字

修复后，在交互式终端应该看到：
```
✓ 使用当前关节状态作为规划起点 (共73个关节)
```

如果看到：
```
⚠️  没有当前关节状态，MoveIt2将使用默认起始状态
```
说明 `/joint_states` 话题有问题。

## 验证checklist

- [ ] 重启系统，运行 `./run_interactive_control.sh`
- [ ] 等待所有节点启动（~10秒）
- [ ] 输入 `home`，等待完成
- [ ] 输入 `left 0.35 0.25 0.3`，等待完成
- [ ] 再次输入 `left 0.35 0.25 0.3`
- [ ] 观察：机器人是否保持不动？
- [ ] 检查日志：是否看到 "使用当前关节状态作为规划起点"？

---

**修复日期**: 2025-10-20  
**修复内容**: 在 `MotionPlanRequest` 中添加 `start_state` 字段，使用实时的 `/joint_states` 数据
