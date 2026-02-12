import rclpy
from rclpy.node import Node
from unitree_hg.msg import LowState  # G1 LowState msg
import struct
import os

# Define the button bitmask of the g1 remote console
# Data structure: https://support.unitree.com/home/zh/G1_developer/remote_control_data

BUTTON_MAP = {
    #  uint16_t: 16位整数中的每一位代表一个按键
    'START':    0x0001,
    'SELECT':   0x0002,
    # 0x0004, 0x0008, 0x0010, 0x0020, 0x0040 are for D-pad
    'A':        0x0080,
    'B':        0x0100,
    'X':        0x0200,
    'Y':        0x0400,
    'L1':       0x0800,
    'R1':       0x1000,
    'L2_BTN':   0x2000, # L2作为一个按键的触发
    'R2_BTN':   0x4000, # R2作为一个按键的触发
}

class RemoteDecoderNode(Node):
    """
    1. Subscribe to /lowstate topic
    2. Decode wireless_remote data
    3. Print remote control status
    """
    def __init__(self):
        super().__init__('remote_decoder_node')

        # Subscribe to topic, modify the topic name based on your needs
        # G1 SDK uses 'rt/lowstate' for LowState messages
        self.subscription = self.create_subscription(
            LowState,
            'lowstate', 
            self._lowstate_callback,
            10)

        self.get_logger().info("Decoder is started, listening to 'rt/lowstate' topic...")

        # Store last frame data to avoid redundant prints
        self._last_remote_data = None

    def _lowstate_callback(self, msg):
        # extract the wireless_remote byte array
        remote_data = bytes(msg.wireless_remote)
        
        # if data is same as last time, skip
        if remote_data == self._last_remote_data:
            return

        # Update last frame data
        self._last_remote_data = remote_data

        # Decode and print
        self._decode_and_print(remote_data)

    def _decode_and_print(self, data):
        if len(data) != 40:
            self.get_logger().warn(f"data length is not 40 bytes: {len(data)}")
            return
            
        try:
            # '<' 表示小端字节序
            # '2B'  表示2个无符号字节 (帧头)
            # 'H'   表示1个无符号短整型 (16位按键值)
            # '4f'  表示4个浮点数 (4个摇杆轴)
            # 'f'   表示 L2 的模拟量值
            header1, header2, buttons, rh_x, rh_y, lh_x, lh_y, l2_analog = struct.unpack('<2B H 5f', data[:24])

            # --- Start Printing ---
            # Clear the screen for better readability
            os.system('cls' if os.name == 'nt' else 'clear')

            self.get_logger().info("--- Unitree Remote Controller Real-time Data ---")

            # 1. Print joystick data
            print("\nJoysticks (Axes):")
            print(f"  - Right Joystick X (Left/Right): {rh_x:+.4f}")
            print(f"  - Right Joystick Y (Up/Down): {rh_y:+.4f}")
            print(f"  - Left Joystick X (Left/Right): {lh_x:+.4f}")
            print(f"  - Left Joystick Y (Up/Down): {lh_y:+.4f}")
            print(f"  - L2 Trigger Analog Value: {l2_analog:+.4f}") # 字节20-23可能是L2模拟量

            # 2. Print button data
            pressed_buttons = []
            for name, mask in BUTTON_MAP.items():
                if (buttons & mask):
                    pressed_buttons.append(name)

            print("\nButtons:")
            if pressed_buttons:
                print(f"  - Pressed: {', '.join(pressed_buttons)}")
            else:
                print("  - Pressed: (None)")
            print(f"  - Raw Value (uint16): {buttons}")

            # 3. Print raw byte data for reference
            print("\nRaw Bytes (original Data):")
            print(f"  - {[int(b) for b in data]}")
            
            print("\n---------------------------------")
            print("check the console for updates...")

        except struct.error as e:
            self.get_logger().error(f"Decoding error occurred while unpacking data: {e}")

# Replace the old main function with this one
def main(args=None):
    rclpy.init(args=args)
    decoder_node = RemoteDecoderNode()
    try:
        rclpy.spin(decoder_node)
    except KeyboardInterrupt:
        pass
    finally:
        # Destroy the node explicitly
        # (optional - otherwise it will be done automatically
        # when the garbage collector destroys the node object)
        decoder_node.destroy_node()
        rclpy.shutdown()