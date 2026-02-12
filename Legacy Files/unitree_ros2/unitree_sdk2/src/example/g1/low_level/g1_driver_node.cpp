/************************************************************************************************/
/************************************** ROS节点定义 **********************************************/
/************************************************************************************************/

#include "g1_robot_sdk.hpp" 

class G1DriverNode : public rclcpp::Node {
  public:
    // 构造函数
    G1DriverNode(const rclcpp::NodeOptions & options) : Node("g1_driver_node", options),
      time_(0.0),
      control_dt_(0.002), // 500Hz  
      duration_(3.0),
      mode_(PR),
      mode_machine_(0) 
    {
      // 节点启动
      RCLCPP_INFO(this->get_logger(), "G1 Driver Node has been started.");

      // --- 1. 获取网卡参数 ---
      this->declare_parameter<std::string>("network_interface", "lo");
      std::string network_interface = this->get_parameter("network_interface").as_string();
      RCLCPP_INFO(this->get_logger(), "Using network interface: %s", network_interface.c_str());

      // --- 2. 初始化 DDS和执行安全检查 ---
      ChannelFactory::Instance()->Init(0, networkInterface); 
      msc.reset(new unitree::robot::b2::MotionSwitcherClient()); // 创建一个新的 MotionSwitcherClient 实例并用智能指针管理
      msc->SetTimeout(5.0F);                 // 等待模式切换响应的超时时间为 5 秒
      msc->Init();                           // 客户端初始化，建立DDS通信通道, 后续可控制机器人从行走切换为双臂模式、解除安全锁定等
      
      // 关闭默认控制服务：安全进入控制模式
      while(queryMotionStatus())
      {
          std::cout << "Try to deactivate the motion control-related service." << std::endl;
          int32_t ret = msc->ReleaseMode(); 
          if (ret == 0) {
              std::cout << "ReleaseMode succeeded." << std::endl;
          } else {
              std::cout << "ReleaseMode failed. Error code: " << ret << std::endl;
          }
          sleep(5); // 等待5s
      }
      RCLCPP_INFO(this->get_logger(), "Control released successfully.");

      // --- 3. 初始化 DDS 发布者 & 订阅者 & LowCommandWriter 线程 ---
      // create publisher
      RCLCPP_INFO(this->get_logger(), "Creating LowCmd publisher...");
      lowcmd_publisher_.reset(
          new ChannelPublisher<unitree_hg::msg::dds_::LowCmd_>(HG_CMD_TOPIC));
      lowcmd_publisher_->InitChannel();
      RCLCPP_INFO(this->get_logger(), "LowCmd publisher initialized.");

      // create subscriber
      RCLCPP_INFO(this->get_logger(), "Creating LowState subscriber...");
      lowstate_subscriber_.reset(
          new ChannelSubscriber<unitree_hg::msg::dds_::LowState_>(HG_STATE_TOPIC));
      lowstate_subscriber_->InitChannel(
          std::bind(&G1DriverNode::LowStateHandler, this, std::placeholders::_1), 1);
      RCLCPP_INFO(this->get_logger(), "LowState subscriber initialized.");
    
      // create threads
      RCLCPP_INFO(this->get_logger(), "Starting LowCommandWriter thread...");
      command_writer_ptr_ =
          CreateRecurrentThreadEx("command_writer", UT_CPU_ID_NONE, 2000,
                                  &G1DriverNode::LowCommandWriter, this); // 500Hz

      /*control_thread_ptr_ = CreateRecurrentThreadEx(
          "control", UT_CPU_ID_NONE, 2000, &G1DriverNode::Control, this);*/

      // RCLCPP_INFO(this->get_logger(), "Control thread started.");

      // --- 4. 初始化 ROS 发布者和订阅者 ---
      RCLCPP_INFO(this->get_logger(), "Creating ROS publishers and subscribers...");
      joint_state_pub_ = this->create_publisher<sensor_msgs::msg::JointState>("/joint_states", 10);
      traj_subscriber_ = this->create_subscription<trajectory_msgs::msg::JointTrajectory>(
          "/g1_joint_trajectory_controller/joint_trajectory", 10,
          std::bind(&G1DriverNode::trajectoryCallback, this, std::placeholders::_1));
      
      RCLCPP_INFO(this->get_logger(), "G1 Driver Node initialization complete. Ready to operate.");

  }
  
    // 析构函数：清理资源
    G1DriverNode::~G1DriverNode()
    {
        // 可添加停止线程等清理代码
        RCLCPP_INFO(this->get_logger(), "G1 Driver Node shutting down.");
    }

  private:
    // ------------------- 成员变量 -------------------
    // 所有的数据和指针
    double time_;
    double control_dt_;  // 控制时间间隔 [2ms]
    double duration_;    // 某个阶段的持续时间  [3 s]
    PRorAB mode_;        // 控制模式（姿态控制 PR or 顺应控制 AB）
    uint8_t mode_machine_;  // 机器人系统状态标志（如动作使能等）
    std::vector<std::vector<double>> frames_data_; //存储多关节在多个时间点上的轨迹点，每个 std::vector<double>表示一帧数据（29个关节），外层容器表示多帧

    // 多线程场景下缓存机器人状态与控制命令
    DataBuffer<MotorState> motor_state_buffer_;       
    DataBuffer<MotorCommand> motor_command_buffer_;   
    DataBuffer<ImuState> imu_state_buffer_;

    // DDS 发布订阅组件，unitree_hg::msg::dds_::LowCmd_ 和 LowState_ 是IDL 定义的 ROS2 消息类型
    ChannelPublisherPtr<unitree_hg::msg::dds_::LowCmd_> lowcmd_publisher_;
    ChannelSubscriberPtr<unitree_hg::msg::dds_::LowState_> lowstate_subscriber_;
    ThreadPtr command_writer_ptr_, control_thread_ptr_;     // Unitree 提供的线程包装类指针【定时写入控制命令（高频）, 控制逻辑或状态更新（低频或周期性控制）】

    rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr joint_state_pub_;
    rclcpp::Subscription<trajectory_msgs::msg::JointTrajectory>::SharedPtr traj_subscriber_;

    std::shared_ptr<MotionSwitcherClient> msc; // msc是控制系统的“动作模式管理器”，请求 G1 从一个“模式”切换到另一个

    // ------------------- 成员函数 -------------------
    void loadBehaviorLibrary(std::string behavior_name); // 加载的行为名称
    void ReportRPY(); // 打印 IMU 欧拉角
    void LowStateHandler(const void* message);// 机器人状态，处理G1发来的状态数据：电机位置/速度，IMU 姿态/角速度，机器人模式状态 mode_machine_
    void LowCommandWriter(); // 发布控制命令到 G1 的 DDS 通道（/rt/lowcmd），LowCommandWriter() ➜ 从 motor_command_buffer_ 取出并发布出去
    void Control(); // 生成控制命令，包括初始化归零 + 轨迹跟踪两种阶段，负责计算目标角度等数据，写入 motor_command_buffer_
    std::string queryServiceName(std::string form,std::string name); // form：0是双足，其他是轮式; name：当前运控ID，如 "normal"
    int queryMotionStatus(); // 查询 G1 当前是否启用了运动控制服务（如：行走模式、AI模式、双臂模式等）
    void trajectoryCallback(const trajectory_msgs::msg::JointTrajectory::SharedPtr msg);
  };

/**************************************** END ***************************************************/


/************************************* 声明函数的定义 **********************************************/
/************************************************************************************************/
void G1DriverNode::LowStateHandler(const void* message) {
      unitree_hg::msg::dds_::LowState_ low_state =
          *(const unitree_hg::msg::dds_::LowState_ *)message;

      if (low_state.crc() !=
          Crc32Core((uint32_t *)&low_state,
                    (sizeof(unitree_hg::msg::dds_::LowState_) >> 2) - 1)) {
        std::cout << "low_state CRC Error" << std::endl;
        return;
      }

      // get motor state
      MotorState ms_tmp;
      for (int i = 0; i < G1_NUM_MOTOR; ++i) {
        ms_tmp.q.at(i) = low_state.motor_state()[i].q();
        ms_tmp.dq.at(i) = low_state.motor_state()[i].dq();
      }
      motor_state_buffer_.SetData(ms_tmp);

      // get imu state
      ImuState imu_tmp;
      imu_tmp.omega = low_state.imu_state().gyroscope();
      imu_tmp.rpy = low_state.imu_state().rpy();
      imu_state_buffer_.SetData(imu_tmp);

      // update mode machine
      if (mode_machine_ != low_state.mode_machine()) {
        if (mode_machine_ == 0)
          RCLCPP_INFO(this->get_logger(), "Robot mode_machine changed from %d to %d", 
              mode_machine_, low_state.mode_machine());
        mode_machine_ = low_state.mode_machine();
      }

      // 发布关节状态消息到ROS
      sensor_msgs::msg::JointState joint_state_msg;
      joint_state_msg.header.stamp = this->get_clock()->now();

      // 填充关节名、位置和速度：我们使用之前在SDK中定义的G1JointNames全局变量
      joint_state_msg.name = G1JointNames;
      joint_state_msg.position.assign(ms_tmp.q.begin(), ms_tmp.q.end());
      joint_state_msg.velocity.assign(ms_tmp.dq.begin(), ms_tmp.dq.end());
      // joint_state_msg.effort.assign(...); // 未来可以填充力矩信息

      // 通过Publisher发布出去，让RViz等工具可以接收到
      joint_state_pub_->publish(joint_state_msg);

    }

void G1DriverNode::LowCommandWriter() {
      // 构造 G1 控制消息，设置当前控制模式（PRorAB）和系统状态标志（mode_machine_）
      unitree_hg::msg::dds_::LowCmd_ dds_low_command;
      dds_low_command.mode_pr() = mode_;
      dds_low_command.mode_machine() = mode_machine_;

      // 从线程安全缓冲区中读取上一次控制线程计算出的结果
      const std::shared_ptr<const MotorCommand> mc =
          motor_command_buffer_.GetData();
      // 把每个关节的期望值（位置、速度、增益、力矩）写入 LowCmd_ 消息结构中
      // 直接控制低层电机的命令值，无插值逻辑，全部依赖 Control() 生成的输入
      if (mc) {
        for (size_t i = 0; i < G1_NUM_MOTOR; i++) {
          dds_low_command.motor_cmd().at(i).mode() = 1;  // 1:Enable, 0:Disable
          dds_low_command.motor_cmd().at(i).tau() = mc->tau_ff.at(i);
          dds_low_command.motor_cmd().at(i).q() = mc->q_target.at(i);
          dds_low_command.motor_cmd().at(i).dq() = mc->dq_target.at(i);
          dds_low_command.motor_cmd().at(i).kp() = mc->kp.at(i);
          dds_low_command.motor_cmd().at(i).kd() = mc->kd.at(i);
        }

        // 为整包数据计算校验码，写入 DDS 通道，完成指令发送
        dds_low_command.crc() = Crc32Core((uint32_t *)&dds_low_command,
                                          (sizeof(dds_low_command) >> 2) - 1);
        lowcmd_publisher_->Write(dds_low_command);
      }
    }

// ROS -> DDS：接收ROS轨迹，并将其分解为指令放入缓存
void G1DriverNode::trajectoryCallback(const trajectory_msgs::msg::JointTrajectory::SharedPtr msg)
{
    RCLCPP_INFO(this->get_logger(), "Received a new trajectory with %ld points for %ld joints.",
     msg->points.size(), msg->joint_names.size());

    // 创建一个从ROS关节名到电机ID的映射
    std::map<std::string, int> joint_name_to_id;
    for (size_t i = 0; i < msg->joint_names.size(); ++i) {
        std::string ros_joint_name = msg->joint_names[i];
        // 在我们的G1关节名列表中查找匹配项
        for (size_t j = 0; j < G1JointNames.size(); ++j) {
            if (ros_joint_name == G1JointNames[j]) {
                joint_name_to_id[ros_joint_name] = j;
                break;
            }
        }
    }
    
    // 按500Hz的节奏，逐个执行轨迹点
    // 注意：一个更精确的实现会使用每个point的time_from_start字段来动态调整等待时间
    rclcpp::Rate rate(1.0 / control_dt_); // control_dt_ 是 0.002s
    const auto last_motor_state = motor_state_buffer_.GetData();

    for (const auto& point : msg->points)
    {
        MotorCommand motor_command_tmp;
        // (A) 继承上一个状态，防止未指定的关节乱动
        if(last_motor_state){
            motor_command_tmp.q_target = last_motor_state->q;
        } else {
            std::fill(motor_command_tmp.q_target.begin(), motor_command_tmp.q_target.end(), 0.0f);
        }

        // (B) 根据收到的轨迹指令，精确地填充目标关节的位置
        for (size_t i = 0; i < msg->joint_names.size(); ++i)
        {
            std::string joint_name = msg->joint_names[i];
            int motor_id = joint_name_to_id[joint_name];
            motor_command_tmp.q_target.at(motor_id) = point.positions[i];
        }
        
        // (C) 为所有关节设置默认的kp, kd和前馈力矩
        for (int i = 0; i < G1_NUM_MOTOR; ++i)
        {
            motor_command_tmp.kp.at(i) = GetMotorKp(G1MotorType[i]);
            motor_command_tmp.kd.at(i) = GetMotorKd(G1MotorType[i]);
            motor_command_tmp.dq_target.at(i) = 0.0f; // 暂不使用速度控制
            motor_command_tmp.tau_ff.at(i) = 0.0f;
        }

        // (D) 将计算好的单帧指令放入缓存区
        motor_command_buffer_.SetData(motor_command_tmp);
        // (E) 等待2ms，进入下一个循环
        rate.sleep();
    }
    RCLCPP_INFO(this->get_logger(), "Trajectory execution finished.");
}
/**************************************** END ***************************************************/

// 查询 G1 当前是否启用了运动控制服务
std::string G1DriverNode::queryServiceName(std::string form,std::string name)
  {
      if(form == "0")
      {
          if(name == "normal" ) return "sport_mode"; 
          if(name == "ai" ) return "ai_sport"; 
          if(name == "advanced" ) return "advanced_sport"; 
      }
      else
      {
          if(name == "ai-w" ) return "wheeled_sport(go2W)"; 
          if(name == "normal-w" ) return "wheeled_sport(b2W)";
      }
      return "";
  }
int G1DriverNode::queryMotionStatus()
{
    std::string robotForm,motionName;
    int motionStatus;
    int32_t ret = msc->CheckMode(robotForm,motionName);
    if (ret == 0) {
        std::cout << "CheckMode succeeded." << std::endl;
    } else {
        std::cout << "CheckMode failed. Error code: " << ret << std::endl;
    }
    if(motionName.empty())
    // 当前未运行任何控制器
    {
        std::cout << "The motion control-related service is deactivated." << std::endl;
        motionStatus = 0;
    }
    else
    // 有控制器在运行
    {
        std::string serviceName = queryServiceName(robotForm,motionName);
        std::cout << "Service: "<< serviceName<< " is activate" << std::endl;
        motionStatus = 1;
    }
    return motionStatus;
}

/************************************* ROS主函数定义 **********************************************/
/************************************************************************************************/
int main(int argc, char *argv[]) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<G1DriverNode>(rclcpp::NodeOptions());
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
/**************************************** END ***************************************************/