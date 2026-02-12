# ik_test_non_ros.py
# This script tests the G1 Arm IK solver using the direct Unitree Python SDK,
# bypassing ROS 2 to isolate and verify the IK and low-level control logic.
# It is refactored to use the same communication pattern as robot_arm.py.

import time
import numpy as np
import struct
import threading
import pinocchio as pin

import os
import sys
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)


# --- Import necessary SDK and IK components ---
try:
    from unitree_sdk2py.core.channel import ChannelFactoryInitialize, ChannelPublisher, ChannelSubscriber
    from unitree_sdk2py.idl.unitree_hg.msg.dds_ import LowCmd_ as hg_LowCmd, LowState_ as hg_LowState
    from unitree_sdk2py.idl.default import unitree_hg_msg_dds__LowCmd_
    from unitree_sdk2py.utils.crc import CRC
    from unitree_sdk2py.comm.motion_switcher.motion_switcher_client import MotionSwitcherClient
    from teleop.robot_control.robot_arm_ik import G1_29_ArmIK
except (ModuleNotFoundError, FileNotFoundError) as e:
    print(f"Fatal Error: Could not import a required module.")
    print("Please ensure 'xr_teleoperate' and 'unitree_sdk2_python' are installed in your environment.")
    print(f"Detail: {e}")
    sys.exit(1)

# --- Constants and Topics ---
kTopicLowCommand = "rt/lowcmd"
kTopicLowState = "rt/lowstate"
BUTTON_MAP = {
    'R1': 0x0001, 'L1': 0x0002, 'start': 0x0004, 'select': 0x0008,
    'R2': 0x0010, 'L2': 0x0020, 'F1': 0x0040, 'F2': 0x0080,
    'A': 0x0100, 'B': 0x0200, 'X': 0x0400, 'Y': 0x0800,
    'up': 0x1000, 'right': 0x2000, 'down': 0x4000, 'left': 0x8000,
}
G1_NUM_MOTOR = 29
ARM_MOTOR_IDS = list(range(15, 29))
Kp = [80]*15 + [60, 40, 40, 40, 40, 40, 40, 60, 40, 40, 40, 40, 40, 40]
Kd = [3]*15 + [1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1]
JOYSTICK_SPEED = 1.5
Z_SPEED = 0.5
CONTROL_FREQUENCY = 200

# --- Thread-safe data buffer (from robot_arm.py) ---
class DataBuffer:
    def __init__(self):
        self.data = None
        self.lock = threading.Lock()

    def GetData(self):
        with self.lock:
            return self.data

    def SetData(self, data):
        with self.lock:
            self.data = data

def create_se3_matrix(translation):
    """Helper function to create a 4x4 SE(3) matrix from a translation vector."""
    mat = np.eye(4)
    mat[:3, 3] = translation
    return mat

class IKTestController:
    def __init__(self):
        self.running = True
        self.lowstate_buffer = DataBuffer()

        # --- Initialize IK Solver ---
        print("Initializing IK solver...")
        try:
            self.ik_solver = G1_29_ArmIK(Unit_Test=False)
            # Fix: Recreate the data object after frames are added to ensure proper indexing
            self.ik_solver.reduced_robot.data = self.ik_solver.reduced_robot.model.createData()
        except Exception as e:
            print(f"Failed to initialize IK solver: {e}")
            self.running = False
            return
        print("IK solver initialized.")

        # --- Initialize DDS Communication (from robot_arm.py) ---
        self.lowcmd_publisher = ChannelPublisher(kTopicLowCommand, hg_LowCmd)
        self.lowcmd_publisher.Init()
        self.lowstate_subscriber = ChannelSubscriber(kTopicLowState, hg_LowState)
        self.lowstate_subscriber.Init()

        # --- Initialize and start subscriber thread ---
        self.subscribe_thread = threading.Thread(target=self._subscribe_motor_state)
        self.subscribe_thread.daemon = True
        self.subscribe_thread.start()

        print("Waiting to receive robot state...")
        while self.lowstate_buffer.GetData() is None:
            time.sleep(0.1)
        print("Robot state received.")

        # --- State Variables ---
        self.buttons = 0
        self.joystick_lx, self.joystick_ly = 0.0, 0.0
        self.joystick_rx, self.joystick_ry = 0.0, 0.0
        self.crc_calculator = CRC()

        # --- Initialize Arm Target Poses from current robot state ---
        print("Calculating initial arm poses using Forward Kinematics...")
        initial_state = self.lowstate_buffer.GetData()
        initial_full_q = np.array([m.q for m in initial_state.motor_state])
        
        # The IK solver uses a reduced model, so we need to map the full q to the reduced q.
        # The reduced model in G1_29_ArmIK keeps joints 15-28.
        initial_arm_q = initial_full_q[ARM_MOTOR_IDS]

        # Use the IK solver's internal robot model to run FK
        pin.forwardKinematics(self.ik_solver.reduced_robot.model, self.ik_solver.reduced_robot.data, initial_arm_q)
        pin.updateFramePlacements(self.ik_solver.reduced_robot.model, self.ik_solver.reduced_robot.data)

        # Get the initial poses from the model's frame data
        L_hand_id = self.ik_solver.reduced_robot.model.getFrameId("L_ee")
        R_hand_id = self.ik_solver.reduced_robot.model.getFrameId("R_ee")
        self.left_target_pose = self.ik_solver.reduced_robot.data.oMf[L_hand_id].homogeneous.copy()
        self.right_target_pose = self.ik_solver.reduced_robot.data.oMf[R_hand_id].homogeneous.copy()
        print("Initial arm poses set. Ready for teleoperation.")


        # --- Take Over Robot Control ---
        print("Requesting low-level control of the robot...")
        self.msc = MotionSwitcherClient()
        self.msc.Init()
        status, result = self.msc.CheckMode()
        while result['name']:
            self.msc.ReleaseMode()
            status, result = self.msc.CheckMode()
            time.sleep(1)
        print("Successfully acquired low-level control!")

    def _subscribe_motor_state(self):
        """Continuously reads from the lowstate subscriber and updates the buffer."""
        while self.running:
            msg = self.lowstate_subscriber.Read()
            if msg is not None:
                self.lowstate_buffer.SetData(msg)
            time.sleep(0.002) # Read at ~500Hz

    def _decode_remote(self, remote_data):
        """Decodes joystick and button data from the wireless_remote byte array."""
        if len(remote_data) == 40:
            try:
                _h1, _h2, buttons, lh_x, rh_x, rh_y, _unk, lh_y = struct.unpack('<2B H 5f', remote_data[:24])
                self.buttons = buttons
                self.joystick_lx = lh_x if abs(lh_x) > 0.1 else 0.0
                self.joystick_ly = lh_y if abs(lh_y) > 0.1 else 0.0
                self.joystick_rx = rh_x if abs(rh_x) > 0.1 else 0.0
                self.joystick_ry = rh_y if abs(rh_y) > 0.1 else 0.0
            except struct.error:
                pass

    def run(self):
        """Main control loop."""
        print("Starting non-ROS IK test controller. Press Ctrl+C to exit.")
        last_time = time.time()

        while self.running:
            try:
                # --- Get State ---
                state = self.lowstate_buffer.GetData()
                if state is None:
                    time.sleep(0.01)
                    continue

                current_full_q = np.array([m.q for m in state.motor_state])
                current_full_dq = np.array([m.dq for m in state.motor_state])
                self._decode_remote(bytes(state.wireless_remote))

                # --- Update Target Poses ---
                # Independent Z-axis control for each arm
                left_delta_z = 0.0
                right_delta_z = 0.0
                
                # Left arm Z control: L1 = up, L2 = down
                if self.buttons & BUTTON_MAP['L1']: 
                    left_delta_z = Z_SPEED / CONTROL_FREQUENCY
                elif self.buttons & BUTTON_MAP['L2']: 
                    left_delta_z = -Z_SPEED / CONTROL_FREQUENCY
                
                # Right arm Z control: R1 = up, R2 = down
                if self.buttons & BUTTON_MAP['R1']: 
                    right_delta_z = Z_SPEED / CONTROL_FREQUENCY
                elif self.buttons & BUTTON_MAP['R2']: 
                    right_delta_z = -Z_SPEED / CONTROL_FREQUENCY
                
                # Apply Z movements to respective arms
                self.left_target_pose[2, 3] += left_delta_z
                self.right_target_pose[2, 3] += right_delta_z

                # Keep existing joystick XY control
                self.left_target_pose[0, 3] += self.joystick_ly * JOYSTICK_SPEED / CONTROL_FREQUENCY
                self.left_target_pose[1, 3] += -self.joystick_lx * JOYSTICK_SPEED / CONTROL_FREQUENCY

                self.right_target_pose[0, 3] += self.joystick_ry * JOYSTICK_SPEED / CONTROL_FREQUENCY
                self.right_target_pose[1, 3] += -self.joystick_rx * JOYSTICK_SPEED / CONTROL_FREQUENCY

                # --- Inverse Kinematics ---
                current_arm_q = current_full_q[ARM_MOTOR_IDS]
                current_arm_dq = current_full_dq[ARM_MOTOR_IDS]
                sol_q, sol_tauff = self.ik_solver.solve_ik(
                    self.left_target_pose, self.right_target_pose, current_arm_q, current_arm_dq)

                # --- Construct and Send Command ---
                sdk_cmd = unitree_hg_msg_dds__LowCmd_()
                sdk_cmd.mode_machine = state.mode_machine
                for i in range(G1_NUM_MOTOR):
                    sdk_cmd.motor_cmd[i].mode = 1 # Servo mode
                    sdk_cmd.motor_cmd[i].dq = 0.0
                    sdk_cmd.motor_cmd[i].kp = float(Kp[i])
                    sdk_cmd.motor_cmd[i].kd = float(Kd[i])

                    if i in ARM_MOTOR_IDS:
                        arm_idx = ARM_MOTOR_IDS.index(i)
                        sdk_cmd.motor_cmd[i].q = sol_q[arm_idx]
                        sdk_cmd.motor_cmd[i].tau = sol_tauff[arm_idx]
                    else:
                        # Hold position for non-arm motors
                        sdk_cmd.motor_cmd[i].q = current_full_q[i]
                        sdk_cmd.motor_cmd[i].tau = 0.0
                
                sdk_cmd.crc = self.crc_calculator.Crc(sdk_cmd)
                self.lowcmd_publisher.Write(sdk_cmd)

                # --- Maintain Control Frequency ---
                elapsed_time = time.time() - last_time
                sleep_time = (1.0 / CONTROL_FREQUENCY) - elapsed_time
                if sleep_time > 0:
                    time.sleep(sleep_time)
                last_time = time.time()

            except KeyboardInterrupt:
                print("\nCaught KeyboardInterrupt.")
                self.shutdown()
    
    def shutdown(self):
        print("Shutting down, releasing control...")
        self.running = False
        time.sleep(0.1) # Allow threads to see the flag
        self.msc.ReleaseMode()
        print("Control released. Exiting.")

def main():
    network_interface = "eno1"
    if len(sys.argv) > 1:
        network_interface = sys.argv[1]
    
    ChannelFactoryInitialize(0, network_interface)
    
    controller = IKTestController()
    if controller.running:
        controller.run()

if __name__ == '__main__':
    main()