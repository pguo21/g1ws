# WBC（全身控制器）完整工作原理

## 什么是WBC？

**WBC (Whole Body Controller)** = 全身控制器，是人形机器人的**统一协调控制系统**。

### 核心问题
你的G1机器人有29个电机（双臂14 + 双腿12 + 腰部3），当你要：
- 用手臂抓取物体时 → 腿部需要保持平衡
- 行走时 → 双臂需要协调摆动
- 蹲下时 → 全身29个关节都要协同运动

**问题**: 如何让这29个电机协调工作，既完成任务又保持平衡？

**答案**: WBC通过**实时优化**计算出每个关节的最优力矩。

---

## 当前系统 vs WBC系统对比

### 当前系统（静态站立抓取）

```
┌─────────────────────────────────────────────────────────────┐
│  当前控制架构 (无WBC)                                         │
└─────────────────────────────────────────────────────────────┘

1️⃣ 假设：机器人pelvis固定在空中1.0米高
   └─ 静态TF: odom → pelvis (固定不动)

2️⃣ MoveIt规划：只管手臂14个关节
   └─ 输入：抓取目标位姿
   └─ 输出：手臂关节轨迹 q_arm(t)

3️⃣ g1_controlros执行：
   └─ 手臂：跟踪MoveIt轨迹
   └─ 腿部：完全锁死 (kp=300, 固定在站立姿态)
   └─ 腰部：完全锁死

4️⃣ 问题：
   ❌ 手臂运动时重心偏移 → 机器人可能倾倒
   ❌ 腿部无法调整 → 无法行走或蹲下
   ❌ 抓取重物时 → 无法自动平衡调整
```

### WBC系统（动态平衡抓取）

```
┌─────────────────────────────────────────────────────────────┐
│  WBC控制架构                                                  │
└─────────────────────────────────────────────────────────────┘

1️⃣ 实时状态估计：机器人pelvis位姿不断更新
   └─ 动态TF: odom → pelvis (每5ms更新一次)
   └─ 来源：IMU + 关节编码器 + 足端接触力

2️⃣ MoveIt规划：给出手臂期望轨迹
   └─ 输入：抓取目标
   └─ 输出：手臂期望轨迹 q_arm_desired(t)

3️⃣ WBC优化：计算全身29个关节的最优力矩
   └─ 输入：
      • 手臂期望轨迹（来自MoveIt）
      • 当前全身状态（来自状态估计器）
      • 平衡约束（ZMP稳定性）
   └─ 优化求解：
      min  Σ τ²  (最小化力矩，节能)
      s.t. 满足手臂跟踪
           满足平衡约束
           满足关节限位
   └─ 输出：全身29个关节力矩 τ₁, τ₂, ..., τ₂₉

4️⃣ g1_controlros执行：
   └─ 全身：发送WBC计算的力矩到所有电机

5️⃣ 优势：
   ✅ 手臂运动时，腿部自动微调保持平衡
   ✅ 可以边走边抓取
   ✅ 抓取重物时，腰部+腿部自动补偿
```

---

## WBC数学原理（简化版）

### 问题定义

机器人有29个关节，当前状态：
- 关节位置：q = [q₁, q₂, ..., q₂₉]
- 关节速度：q̇ = [q̇₁, q̇₂, ..., q̇₂₉]
- 关节加速度：q̈ = [q̈₁, q̈₂, ..., q̈₂₉]

机器人动力学方程：
```
M(q)·q̈ + C(q,q̇)·q̇ + G(q) = τ + J^T·F
    ↑       ↑        ↑      ↑     ↑
  惯性矩阵  科氏力   重力   关节力矩 接触力
```

### WBC做什么？

**已知**:
- 当前状态 (q, q̇) ← 从传感器读取
- 手臂期望轨迹 q_arm_desired ← 从MoveIt获取
- 期望重心位置 CoM_desired ← 保持平衡

**求解**: 最优关节力矩 τ*

**优化问题**:
```python
minimize:
    # 目标1: 力矩最小化（节能）
    w1 * ||τ||² 
    
    # 目标2: 手臂跟踪误差最小
    + w2 * ||q_arm - q_arm_desired||²
    
    # 目标3: 保持平衡
    + w3 * ||CoM - CoM_desired||²

subject to:
    # 约束1: 动力学方程
    M(q)·q̈ + C(q,q̇)·q̇ + G(q) = τ + J^T·F
    
    # 约束2: ZMP稳定性（质心投影在支撑多边形内）
    ZMP_x_min ≤ ZMP_x ≤ ZMP_x_max
    ZMP_y_min ≤ ZMP_y ≤ ZMP_y_max
    
    # 约束3: 关节限位
    q_min ≤ q ≤ q_max
    τ_min ≤ τ ≤ τ_max
    
    # 约束4: 摩擦锥（足端不打滑）
    |F_tangent| ≤ μ * F_normal
```

**求解器**: QP (二次规划) 求解器
- OSQP (开源)
- qpOASES (实时)
- Gurobi (商业，最快)

**输出**: τ* = [τ₁*, τ₂*, ..., τ₂₉*]

---

## WBC完整工作流程（5ms一个循环）

### 时间线视图

```
时刻 t=0ms
│
├─ 1️⃣ 读取传感器数据 (1ms)
│   ├─ IMU: 加速度 a=[ax,ay,az], 角速度 ω=[ωx,ωy,ωz]
│   ├─ 关节编码器: q=[q₁,...,q₂₉], q̇=[q̇₁,...,q̇₂₉]
│   └─ 足端力传感器: F_left=[Fx,Fy,Fz], F_right=[Fx,Fy,Fz]
│
├─ 2️⃣ 状态估计器 (1ms)
│   ├─ EKF预测: 
│   │   x̂⁻ = f(x̂, u)  // 用IMU积分预测
│   │   P⁻ = F·P·F^T + Q  // 协方差更新
│   │
│   ├─ EKF更新:
│   │   K = P⁻·H^T·(H·P⁻·H^T + R)⁻¹  // 卡尔曼增益
│   │   x̂⁺ = x̂⁻ + K·(z - H·x̂⁻)  // 用足端运动学校正
│   │   P⁺ = (I - K·H)·P⁻
│   │
│   └─ 输出: 
│       • pelvis位姿: [x,y,z, roll,pitch,yaw]
│       • pelvis速度: [vx,vy,vz, ωx,ωy,ωz]
│       • 发布动态TF: odom → pelvis
│
├─ 3️⃣ 读取任务指令 (0.5ms)
│   ├─ 从MoveIt获取手臂期望状态:
│   │   q_arm_desired = [q₁₄, q₁₅, ..., q₂₇]  // 14个手臂关节
│   │   q̇_arm_desired = [q̇₁₄, q̇₁₅, ..., q̇₂₇]
│   │
│   └─ 或从高层规划器获取:
│       • 期望重心位置: CoM_desired
│       • 期望基座姿态: pelvis_desired
│
├─ 4️⃣ WBC优化求解 (2ms)
│   ├─ 构建优化问题:
│   │   // 计算动力学矩阵
│   │   M = computeInertiaMatrix(q)        // 29x29
│   │   C = computeCoriolisMatrix(q, q̇)    // 29x29
│   │   G = computeGravityVector(q)        // 29x1
│   │   J_arm = computeJacobian("arm", q)  // 6x14
│   │   J_com = computeJacobian("com", q)  // 3x29
│   │
│   │   // QP问题格式: min 0.5*x^T*H*x + f^T*x
│   │   //            s.t. A*x ≤ b
│   │   //                 Aeq*x = beq
│   │   x = [q̈₁, ..., q̈₂₉, F_left, F_right]^T  // 决策变量
│   │
│   │   // 目标函数
│   │   H = w1*I + w2*J_arm^T*J_arm + ...
│   │   f = -w2*J_arm^T*(q̈_arm_desired - J̇_arm*q̇)
│   │
│   │   // 等式约束（动力学）
│   │   Aeq = [M, -J_contact^T]
│   │   beq = τ - C*q̇ - G
│   │
│   │   // 不等式约束（关节限位、摩擦锥、ZMP）
│   │   A = [I; -I; A_friction; A_zmp]
│   │   b = [q̈_max; -q̈_min; b_friction; b_zmp]
│   │
│   ├─ 调用QP求解器:
│   │   solution = OSQP.solve(H, f, A, b, Aeq, beq)
│   │   q̈* = solution.x[0:29]
│   │
│   └─ 计算力矩:
│       τ* = M*q̈* + C*q̇ + G
│
└─ 5️⃣ 发送控制命令 (0.5ms)
    ├─ 转换为电机命令:
    │   for i in range(29):
    │       lowCmd.motor_cmd[i].q = q[i]           // 期望位置
    │       lowCmd.motor_cmd[i].dq = q̇[i]          // 期望速度
    │       lowCmd.motor_cmd[i].tau = τ*[i]        // 前馈力矩
    │       lowCmd.motor_cmd[i].kp = kp_wbc[i]     // 小刚度（力矩主导）
    │       lowCmd.motor_cmd[i].kd = kd_wbc[i]     // 阻尼
    │
    └─ 发布到DDS:
        publisher_->publish(lowCmd)

时刻 t=5ms (下一个循环开始)
```

---

## 具体代码示例

### 1. 状态估计器节点

```cpp
// g1_state_estimator.cpp
class G1StateEstimator : public rclcpp::Node {
private:
    // EKF状态量 [x, y, z, vx, vy, vz, roll, pitch, yaw, wx, wy, wz]
    Eigen::VectorXd state_;      // 12x1
    Eigen::MatrixXd P_;          // 12x12 协方差矩阵
    
    // TF广播器
    std::shared_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
    
    // 订阅
    rclcpp::Subscription<LowState>::SharedPtr lowstate_sub_;
    
    // 定时器 (200Hz = 5ms)
    rclcpp::TimerBase::SharedPtr timer_;
    
public:
    void timerCallback() {
        // 1. 读取IMU数据
        auto imu = latest_lowstate_.imu;
        Eigen::Vector3d accel(imu.accel[0], imu.accel[1], imu.accel[2]);
        Eigen::Vector3d gyro(imu.gyro[0], imu.gyro[1], imu.gyro[2]);
        
        // 2. EKF预测步骤
        ekfPredict(accel, gyro, 0.005);  // dt=5ms
        
        // 3. 计算足端位置（正运动学）
        Eigen::Vector3d left_foot = computeFootFK(
            latest_lowstate_.motor_state, "left");
        Eigen::Vector3d right_foot = computeFootFK(
            latest_lowstate_.motor_state, "right");
        
        // 4. EKF更新步骤（用足端位置校正）
        if (isFootContact("left")) {
            ekfUpdate(left_foot, "left_foot");
        }
        if (isFootContact("right")) {
            ekfUpdate(right_foot, "right_foot");
        }
        
        // 5. 发布动态TF
        publishOdomToPelvisTF();
        
        // 6. 发布里程计消息
        publishOdometry();
    }
    
    void ekfPredict(const Eigen::Vector3d& accel, 
                    const Eigen::Vector3d& gyro, double dt) {
        // 状态转移函数: x(k+1) = f(x(k), u(k))
        Eigen::VectorXd x_pred(12);
        
        // 位置积分
        x_pred.segment<3>(0) = state_.segment<3>(0) + state_.segment<3>(3) * dt;
        
        // 速度积分（世界坐标系加速度）
        Eigen::Matrix3d R = eulerToRotation(
            state_(6), state_(7), state_(8));  // roll, pitch, yaw
        Eigen::Vector3d accel_world = R * accel - Eigen::Vector3d(0, 0, 9.81);
        x_pred.segment<3>(3) = state_.segment<3>(3) + accel_world * dt;
        
        // 姿态积分
        x_pred.segment<3>(6) = state_.segment<3>(6) + gyro * dt;
        x_pred.segment<3>(9) = gyro;
        
        // 协方差预测
        Eigen::MatrixXd F = computeJacobianF(state_, accel, gyro, dt);
        Eigen::MatrixXd Q = process_noise_;  // 过程噪声
        P_ = F * P_ * F.transpose() + Q;
        
        state_ = x_pred;
    }
    
    void ekfUpdate(const Eigen::Vector3d& foot_pos_measured, 
                   const std::string& foot_name) {
        // 观测函数: z = h(x)
        // 如果左脚接触地面，它在世界坐标系应该固定
        Eigen::Vector3d foot_pos_predicted = computeFootFK(state_, foot_name);
        
        Eigen::Vector3d innovation = foot_pos_measured - foot_pos_predicted;
        
        // 观测雅可比矩阵
        Eigen::MatrixXd H = computeJacobianH(state_, foot_name);  // 3x12
        
        // 卡尔曼增益
        Eigen::MatrixXd R = observation_noise_;  // 3x3
        Eigen::MatrixXd S = H * P_ * H.transpose() + R;
        Eigen::MatrixXd K = P_ * H.transpose() * S.inverse();
        
        // 状态更新
        state_ = state_ + K * innovation;
        
        // 协方差更新
        Eigen::MatrixXd I = Eigen::MatrixXd::Identity(12, 12);
        P_ = (I - K * H) * P_;
    }
    
    void publishOdomToPelvisTF() {
        geometry_msgs::msg::TransformStamped t;
        t.header.stamp = this->now();
        t.header.frame_id = "odom";
        t.child_frame_id = "pelvis";
        
        // 位置
        t.transform.translation.x = state_(0);
        t.transform.translation.y = state_(1);
        t.transform.translation.z = state_(2);
        
        // 姿态 (Euler → Quaternion)
        tf2::Quaternion q;
        q.setRPY(state_(6), state_(7), state_(8));
        t.transform.rotation.x = q.x();
        t.transform.rotation.y = q.y();
        t.transform.rotation.z = q.z();
        t.transform.rotation.w = q.w();
        
        tf_broadcaster_->sendTransform(t);
    }
};
```

---

### 2. WBC控制器节点

```cpp
// g1_wbc_controller.cpp
#include <OsqpEigen/OsqpEigen.h>  // OSQP求解器

class G1WBCController : public rclcpp::Node {
private:
    // MoveIt接口
    std::shared_ptr<moveit::planning_interface::MoveGroupInterface> arm_group_;
    
    // 状态订阅
    rclcpp::Subscription<LowState>::SharedPtr lowstate_sub_;
    rclcpp::Subscription<JointTrajectoryPoint>::SharedPtr arm_desired_sub_;
    
    // 控制发布
    rclcpp::Publisher<LowCmd>::SharedPtr lowcmd_pub_;
    
    // 机器人模型（用于动力学计算）
    std::shared_ptr<pinocchio::Model> robot_model_;
    std::shared_ptr<pinocchio::Data> robot_data_;
    
    // QP求解器
    OsqpEigen::Solver qp_solver_;
    
    // 当前状态
    Eigen::VectorXd q_;   // 29x1 关节位置
    Eigen::VectorXd dq_;  // 29x1 关节速度
    
    // 期望状态（来自MoveIt）
    Eigen::VectorXd q_arm_desired_;   // 14x1
    Eigen::VectorXd dq_arm_desired_;  // 14x1
    Eigen::VectorXd ddq_arm_desired_; // 14x1
    
    // 定时器 (200Hz = 5ms)
    rclcpp::TimerBase::SharedPtr timer_;
    
public:
    void timerCallback() {
        // 1. 更新机器人状态
        updateRobotState();
        
        // 2. 计算动力学量
        auto [M, C, G] = computeDynamics(q_, dq_);
        
        // 3. 构建QP问题
        auto qp_problem = buildQPProblem(M, C, G);
        
        // 4. 求解QP
        Eigen::VectorXd solution = solveQP(qp_problem);
        
        // 5. 提取力矩
        Eigen::VectorXd tau = solution.segment(0, 29);
        
        // 6. 发送控制命令
        publishMotorCommands(tau);
    }
    
    std::tuple<Eigen::MatrixXd, Eigen::MatrixXd, Eigen::VectorXd>
    computeDynamics(const Eigen::VectorXd& q, const Eigen::VectorXd& dq) {
        // 使用Pinocchio库计算动力学
        pinocchio::crba(*robot_model_, *robot_data_, q);  // 惯性矩阵
        Eigen::MatrixXd M = robot_data_->M;  // 29x29
        
        pinocchio::nonLinearEffects(*robot_model_, *robot_data_, q, dq);
        Eigen::VectorXd h = robot_data_->nle;  // C*dq + G
        
        // 分离科氏力和重力
        pinocchio::computeGeneralizedGravity(*robot_model_, *robot_data_, q);
        Eigen::VectorXd G = robot_data_->g;  // 29x1
        
        Eigen::VectorXd Cdq = h - G;
        
        return {M, Cdq, G};
    }
    
    struct QPProblem {
        Eigen::MatrixXd H;      // Hessian矩阵
        Eigen::VectorXd f;      // 线性项
        Eigen::MatrixXd A_ineq; // 不等式约束矩阵
        Eigen::VectorXd b_ineq; // 不等式约束向量
        Eigen::MatrixXd A_eq;   // 等式约束矩阵
        Eigen::VectorXd b_eq;   // 等式约束向量
    };
    
    QPProblem buildQPProblem(
        const Eigen::MatrixXd& M,
        const Eigen::VectorXd& Cdq,
        const Eigen::VectorXd& G) {
        
        QPProblem qp;
        
        // 决策变量: x = [ddq (29), F_left (6), F_right (6)] = 41维
        int n_vars = 29 + 6 + 6;
        
        // ============ 目标函数 ============
        // min: w1*||ddq||² + w2*||ddq_arm - ddq_arm_desired||² + w3*||tau||²
        
        Eigen::MatrixXd W1 = 0.01 * Eigen::MatrixXd::Identity(29, 29);
        Eigen::MatrixXd W2 = 100.0 * Eigen::MatrixXd::Identity(14, 14);
        Eigen::MatrixXd W3 = 1.0 * Eigen::MatrixXd::Identity(29, 29);
        
        // 手臂关节索引（假设14-27是手臂）
        std::vector<int> arm_indices;
        for (int i = 14; i < 28; ++i) arm_indices.push_back(i);
        
        // 构建Hessian
        qp.H = Eigen::MatrixXd::Zero(n_vars, n_vars);
        qp.H.block(0, 0, 29, 29) = W1 + M.transpose() * W3 * M;
        
        for (size_t i = 0; i < arm_indices.size(); ++i) {
            int idx = arm_indices[i];
            qp.H(idx, idx) += W2(i, i);
        }
        
        // 构建梯度
        qp.f = Eigen::VectorXd::Zero(n_vars);
        for (size_t i = 0; i < arm_indices.size(); ++i) {
            int idx = arm_indices[i];
            qp.f(idx) = -W2(i, i) * ddq_arm_desired_(i);
        }
        
        // ============ 等式约束：动力学方程 ============
        // M*ddq + Cdq + G = tau + J_contact^T * F
        // => M*ddq - J_left^T*F_left - J_right^T*F_right = tau - Cdq - G
        
        Eigen::MatrixXd J_left = computeContactJacobian("left_foot", q_);   // 6x29
        Eigen::MatrixXd J_right = computeContactJacobian("right_foot", q_); // 6x29
        
        qp.A_eq = Eigen::MatrixXd::Zero(29, n_vars);
        qp.A_eq.block(0, 0, 29, 29) = M;
        qp.A_eq.block(0, 29, 29, 6) = -J_left.transpose();
        qp.A_eq.block(0, 35, 29, 6) = -J_right.transpose();
        
        qp.b_eq = -Cdq - G;  // 假设tau由ddq计算，这里先设为0
        
        // ============ 不等式约束 ============
        std::vector<Eigen::MatrixXd> A_list;
        std::vector<Eigen::VectorXd> b_list;
        
        // 1. 关节加速度限制: ddq_min ≤ ddq ≤ ddq_max
        Eigen::VectorXd ddq_max = Eigen::VectorXd::Constant(29, 100.0);  // rad/s²
        Eigen::VectorXd ddq_min = -ddq_max;
        
        Eigen::MatrixXd A_ddq(58, n_vars);
        A_ddq.setZero();
        A_ddq.block(0, 0, 29, 29) = Eigen::MatrixXd::Identity(29, 29);
        A_ddq.block(29, 0, 29, 29) = -Eigen::MatrixXd::Identity(29, 29);
        
        Eigen::VectorXd b_ddq(58);
        b_ddq << ddq_max, -ddq_min;
        
        A_list.push_back(A_ddq);
        b_list.push_back(b_ddq);
        
        // 2. 力矩限制: tau_min ≤ M*ddq + Cdq + G ≤ tau_max
        Eigen::VectorXd tau_max = Eigen::VectorXd::Constant(29, 80.0);  // Nm
        Eigen::VectorXd tau_min = -tau_max;
        
        Eigen::MatrixXd A_tau(58, n_vars);
        A_tau.setZero();
        A_tau.block(0, 0, 29, 29) = M;
        A_tau.block(29, 0, 29, 29) = -M;
        
        Eigen::VectorXd b_tau(58);
        b_tau << tau_max - Cdq - G, -(tau_min - Cdq - G);
        
        A_list.push_back(A_tau);
        b_list.push_back(b_tau);
        
        // 3. 摩擦锥约束: |F_tangent| ≤ μ * F_normal
        double mu = 0.7;  // 摩擦系数
        
        // 左脚摩擦锥 (4个线性化约束)
        Eigen::MatrixXd A_friction_left(4, n_vars);
        A_friction_left.setZero();
        A_friction_left(0, 29) = 1;   A_friction_left(0, 31) = -mu;  // Fx ≤ μ*Fz
        A_friction_left(1, 29) = -1;  A_friction_left(1, 31) = -mu;  // -Fx ≤ μ*Fz
        A_friction_left(2, 30) = 1;   A_friction_left(2, 31) = -mu;  // Fy ≤ μ*Fz
        A_friction_left(3, 30) = -1;  A_friction_left(3, 31) = -mu;  // -Fy ≤ μ*Fz
        
        Eigen::VectorXd b_friction_left = Eigen::VectorXd::Zero(4);
        
        A_list.push_back(A_friction_left);
        b_list.push_back(b_friction_left);
        
        // 右脚摩擦锥（类似）
        Eigen::MatrixXd A_friction_right(4, n_vars);
        A_friction_right.setZero();
        A_friction_right(0, 35) = 1;   A_friction_right(0, 37) = -mu;
        A_friction_right(1, 35) = -1;  A_friction_right(1, 37) = -mu;
        A_friction_right(2, 36) = 1;   A_friction_right(2, 37) = -mu;
        A_friction_right(3, 36) = -1;  A_friction_right(3, 37) = -mu;
        
        Eigen::VectorXd b_friction_right = Eigen::VectorXd::Zero(4);
        
        A_list.push_back(A_friction_right);
        b_list.push_back(b_friction_right);
        
        // 4. ZMP约束（简化为CoM投影约束）
        // CoM_x,y应在支撑多边形内
        Eigen::MatrixXd J_com = computeCoMJacobian(q_);  // 3x29
        Eigen::Vector3d com_current = computeCoM(q_);
        
        // 假设双脚站立，支撑多边形: x ∈ [-0.1, 0.1], y ∈ [-0.15, 0.15]
        double x_min = -0.1, x_max = 0.1;
        double y_min = -0.15, y_max = 0.15;
        
        Eigen::MatrixXd A_zmp(4, n_vars);
        A_zmp.setZero();
        A_zmp.block(0, 0, 1, 29) = J_com.row(0);   // dCoM_x/dq * ddq
        A_zmp.block(1, 0, 1, 29) = -J_com.row(0);
        A_zmp.block(2, 0, 1, 29) = J_com.row(1);
        A_zmp.block(3, 0, 1, 29) = -J_com.row(1);
        
        double dt = 0.005;  // 5ms
        Eigen::VectorXd b_zmp(4);
        b_zmp << (x_max - com_current(0)) / dt / dt,
                 -(x_min - com_current(0)) / dt / dt,
                 (y_max - com_current(1)) / dt / dt,
                 -(y_min - com_current(1)) / dt / dt;
        
        A_list.push_back(A_zmp);
        b_list.push_back(b_zmp);
        
        // ============ 合并所有不等式约束 ============
        int total_ineq = 0;
        for (auto& b : b_list) total_ineq += b.size();
        
        qp.A_ineq = Eigen::MatrixXd(total_ineq, n_vars);
        qp.b_ineq = Eigen::VectorXd(total_ineq);
        
        int row = 0;
        for (size_t i = 0; i < A_list.size(); ++i) {
            int rows = A_list[i].rows();
            qp.A_ineq.block(row, 0, rows, n_vars) = A_list[i];
            qp.b_ineq.segment(row, rows) = b_list[i];
            row += rows;
        }
        
        return qp;
    }
    
    Eigen::VectorXd solveQP(const QPProblem& qp) {
        // 配置OSQP
        qp_solver_.settings()->setWarmStart(true);
        qp_solver_.settings()->setVerbosity(false);
        
        // 设置问题
        qp_solver_.data()->setNumberOfVariables(qp.H.rows());
        qp_solver_.data()->setNumberOfConstraints(
            qp.A_ineq.rows() + qp.A_eq.rows());
        
        // Hessian必须是稀疏矩阵
        Eigen::SparseMatrix<double> H_sparse = qp.H.sparseView();
        qp_solver_.data()->setHessianMatrix(H_sparse);
        qp_solver_.data()->setGradient(qp.f);
        
        // 合并不等式和等式约束
        Eigen::MatrixXd A_all(qp.A_ineq.rows() + qp.A_eq.rows(), qp.H.cols());
        A_all << qp.A_ineq, qp.A_eq;
        
        Eigen::VectorXd lb_all(A_all.rows());
        Eigen::VectorXd ub_all(A_all.rows());
        
        lb_all << -OsqpEigen::INFTY * Eigen::VectorXd::Ones(qp.A_ineq.rows()),
                  qp.b_eq;
        ub_all << qp.b_ineq, qp.b_eq;
        
        Eigen::SparseMatrix<double> A_sparse = A_all.sparseView();
        qp_solver_.data()->setLinearConstraintsMatrix(A_sparse);
        qp_solver_.data()->setLowerBound(lb_all);
        qp_solver_.data()->setUpperBound(ub_all);
        
        // 求解
        if (!qp_solver_.initSolver()) {
            RCLCPP_ERROR(this->get_logger(), "QP solver init failed!");
            return Eigen::VectorXd::Zero(qp.H.rows());
        }
        
        if (qp_solver_.solveProblem() != OsqpEigen::ErrorExitFlag::NoError) {
            RCLCPP_WARN(this->get_logger(), "QP solve failed!");
        }
        
        return qp_solver_.getSolution();
    }
    
    void publishMotorCommands(const Eigen::VectorXd& tau) {
        unitree_hg::msg::LowCmd lowCmd;
        
        for (int i = 0; i < 29; ++i) {
            lowCmd.motor_cmd[i].mode = 0x01;  // 伺服模式
            lowCmd.motor_cmd[i].q = q_(i);     // 当前位置
            lowCmd.motor_cmd[i].dq = dq_(i);   // 当前速度
            lowCmd.motor_cmd[i].tau = tau(i);  // WBC计算的力矩
            lowCmd.motor_cmd[i].kp = 10.0;     // 小刚度（力矩主导）
            lowCmd.motor_cmd[i].kd = 1.0;      // 小阻尼
        }
        
        lowcmd_pub_->publish(lowCmd);
    }
};
```

---

## 与现有系统的集成

### 修改后的完整架构

```
┌────────────────────────────────────────────────────────────────┐
│  用户输入层                                                      │
│  • ros2 topic pub /manual_grasp_pose ...                       │
│  • YOLO检测输出                                                 │
└──────────────────┬─────────────────────────────────────────────┘
                   ↓
┌────────────────────────────────────────────────────────────────┐
│  g1_control_stag (Python)                                      │
│  • 验证输入                                                     │
│  • 模式切换                                                     │
└──────────────────┬─────────────────────────────────────────────┘
                   ↓ /grasp_point
┌────────────────────────────────────────────────────────────────┐
│  g1_controlmoveit (C++)                                        │
│  • Approach-Grasp规划                                          │
│  • 双臂容错                                                     │
│  • 输出: 手臂期望轨迹 q_arm_desired(t)                          │
└──────────────────┬─────────────────────────────────────────────┘
                   ↓ /arm_desired_trajectory
                   
         ┌─────────┴─────────┐
         ↓                   ↓
┌─────────────────┐  ┌──────────────────────────────────────────┐
│ move_group      │  │  g1_state_estimator (新增)                │
│ (MoveIt Core)   │  │  • IMU + 关节编码器 + 足端力               │
│                 │  │  • EKF状态融合                            │
│                 │  │  • 输出: pelvis位姿估计                   │
│                 │  │  • 发布: 动态TF (odom→pelvis)             │
└─────────────────┘  └──────────────┬───────────────────────────┘
                                    ↓ pelvis状态
                     ┌──────────────┴───────────────┐
                     ↓                              ↓
            ┌────────────────────┐        ┌────────────────────┐
            │ /tf (动态TF)        │        │ /odom              │
            │ odom→pelvis         │        │ 里程计话题          │
            └────────┬───────────┘        └────────────────────┘
                     ↓
┌────────────────────────────────────────────────────────────────┐
│  g1_wbc_controller (新增 - 替代g1_controlros)                   │
│                                                                │
│  输入:                                                          │
│  1. 手臂期望轨迹 ← g1_controlmoveit                             │
│  2. 当前全身状态 ← /lowstate                                    │
│  3. pelvis位姿 ← g1_state_estimator (通过TF)                   │
│                                                                │
│  核心计算 (每5ms):                                              │
│  ┌──────────────────────────────────────────────────────┐    │
│  │ 1. 读取传感器 (IMU, 关节编码器, 足端力)               │    │
│  │ 2. 计算动力学 (M, C, G) - Pinocchio库                │    │
│  │ 3. 构建QP问题:                                        │    │
│  │    • 目标: 最小力矩 + 手臂跟踪 + 平衡                  │    │
│  │    • 约束: 动力学方程 + ZMP + 摩擦锥 + 关节限位        │    │
│  │ 4. 求解QP → 最优加速度 ddq*                           │    │
│  │ 5. 计算力矩 τ* = M*ddq* + C*dq + G                   │    │
│  │ 6. 发布到全身29个电机                                 │    │
│  └──────────────────────────────────────────────────────┘    │
│                                                                │
│  输出:                                                          │
│  • /lowcmd (29个电机的力矩命令)                                 │
└──────────────────┬─────────────────────────────────────────────┘
                   ↓ DDS (Unitree Protocol)
┌────────────────────────────────────────────────────────────────┐
│  G1 Robot Hardware                                             │
│  • 29个电机: 左臂7 + 右臂7 + 左腿6 + 右腿6 + 腰部3              │
│  • IMU: 加速度、角速度                                          │
│  • 足端力传感器                                                 │
└────────────────────────────────────────────────────────────────┘
```

---

## 关键区别总结

### 当前系统 (无WBC)

| 方面 | 当前实现 | 限制 |
|------|---------|------|
| **控制对象** | 仅手臂14个关节 | ❌ 腿部锁死，无法平衡 |
| **坐标系** | 静态TF (pelvis固定) | ❌ 无法适应运动 |
| **控制方式** | 位置控制 (kp=300) | ❌ 刚性，无力控 |
| **规划** | MoveIt仅规划手臂 | ❌ 不考虑平衡 |
| **应用** | 固定站姿抓取 | ❌ 无法行走/蹲下/动态抓取 |

### WBC系统

| 方面 | WBC实现 | 优势 |
|------|---------|------|
| **控制对象** | 全身29个关节协同 | ✅ 手臂+腿部+腰部统一优化 |
| **坐标系** | 动态TF (实时估计) | ✅ 适应任意运动 |
| **控制方式** | 力矩控制 (QP优化) | ✅ 柔顺，力控，节能 |
| **规划** | MoveIt规划 + WBC执行 | ✅ 满足任务同时保持平衡 |
| **应用** | 动态抓取+行走+蹲下 | ✅ 全功能人形机器人 |

---

## 部署步骤

### Step 1: 安装依赖

```bash
# Pinocchio (机器人动力学库)
sudo apt install ros-humble-pinocchio

# OSQP (QP求解器)
sudo apt install libeigen3-dev
git clone https://github.com/osqp/osqp
cd osqp && mkdir build && cd build
cmake .. && make && sudo make install

# OsqpEigen (OSQP的Eigen接口)
git clone https://github.com/robotology/osqp-eigen
cd osqp-eigen && mkdir build && cd build
cmake .. && make && sudo make install
```

### Step 2: 创建状态估计器包

```bash
cd /home/ntu/g1ws/unitree_ros2/g1duarm/src
ros2 pkg create g1_state_estimation --build-type ament_cmake \
  --dependencies rclcpp tf2_ros geometry_msgs nav_msgs
```

### Step 3: 创建WBC控制器包

```bash
cd /home/ntu/g1ws/unitree_ros2/g1duarm/src
ros2 pkg create g1_wbc_controller --build-type ament_cmake \
  --dependencies rclcpp pinocchio OsqpEigen
```

### Step 4: 编译

```bash
cd /home/ntu/g1ws/unitree_ros2/g1duarm
colcon build --packages-select g1_state_estimation g1_wbc_controller
source install/setup.bash
```

### Step 5: 启动（分阶段）

```bash
# 阶段1: 测试状态估计器
ros2 run g1_state_estimation g1_state_estimator

# 查看TF是否正常
ros2 run tf2_tools view_frames
ros2 topic echo /odom

# 阶段2: 测试WBC（仅控制，不接MoveIt）
ros2 run g1_wbc_controller g1_wbc_controller

# 阶段3: 完整集成
ros2 launch g1_moveit_config g1_moveit_planning_wbc.launch.py
```

---

## 总结

**WBC的本质**:
- 不是简单的"控制器"，而是一个**实时优化求解器**
- 每5ms求解一次QP问题，计算全身29个关节的最优力矩
- 同时满足：手臂跟踪任务 + 保持平衡 + 关节限位 + 摩擦约束

**为什么需要WBC**:
- 人形机器人是**欠驱动系统**（6自由度浮动基座 + 29个关节 > 控制输入）
- 多任务冲突（抓取 vs 平衡）需要**优先级权衡**
- 动态环境下，需要**实时重规划**（传统规划器做不到）

**学习曲线**:
1. **第1阶段**: 理解动力学方程（M, C, G）
2. **第2阶段**: 理解QP优化（目标函数 + 约束）
3. **第3阶段**: 实现状态估计器（EKF融合）
4. **第4阶段**: 集成WBC控制器
5. **第5阶段**: 调参和真机验证

建议先从**仿真环境**（MuJoCo/Isaac Gym）开始，再部署到真机！
