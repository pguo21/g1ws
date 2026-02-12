import rclpy
from rclpy.node import Node
from unitree_hg.msg import LowState  # G1 LowState msg
import struct
import os

# Define the button bitmask of the g1 remote console
# Data structure: https://support.unitree.com/home/zh/G1_developer/remote_control_data

BUTTON_MAP = {
    #  uint16_t: 16位整数中的每一位代表一个按键
    'L1':   0x0002,
    'L2':   0x0020,
    'R1':   0x0001,
    'R2':   0x0010,
    'Button F1':   0x0040,
    'Button F3':   0x0080,
    'Button Start':   0x0004,
    'Button Select':   0x0008,

    # for D-pad
    'A':        0x0100,
    'B':        0x0200,
    'X':        0x0400,
    'Y':        0x0800,
    'Button Up':       0x1000,
    'Button Down':     0x4000,
    'Button Left':     0x8000,
    'Button Right':    0x2000,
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
            header1, header2, buttons, lh_x, rh_x, rh_y, unknown_1, lh_y= struct.unpack('<2B H 5f', data[:24])

            # --- Start Printing ---
            # Clear the screen for better readability
            os.system('cls' if os.name == 'nt' else 'clear')

            self.get_logger().info("--- Unitree Remote Controller Real-time Data ---")

            # 1. Print joystick data
            print("\nJoysticks (Axes):")
            print(f"  - Left Joystick X (Left/Right): {lh_x:+.4f}")     # 字节 5-8
            print(f"  - Left Joystick Y (Up/Down): {lh_y:+.4f}")        # 字节索引 21-24
            print(f"  - Right Joystick X (Left/Right): {rh_x:+.4f}")    # 字节索引 9-12
            print(f"  - Right Joystick Y (Up/Down): {rh_y:+.4f}")       # 字节索引 13-16
            print(f"  - Unknown Value 1: {unknown_1:+.4f}")              # 字节索引 17-20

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
            print("Check the console for updates...")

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
        decoder_node.destroy_node()
        rclpy.shutdown()