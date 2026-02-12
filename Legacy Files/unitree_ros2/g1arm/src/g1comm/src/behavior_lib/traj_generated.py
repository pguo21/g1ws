import yaml
from pathlib import Path

# 参数配置
input_seq = Path("/home/ntu/download/motion_test_dual_arm_replaced.seq")  # 原 .seq 文件路径
output_seq = Path("/mnt/data/motion_test_dual_arm_slowed.seq")  # 输出新 .seq 文件路径
repeat_factor = 10  # 重复次数，用于慢放

# 读取原始 .seq 文件
with open(input_seq, "r") as f:
    data = yaml.safe_load(f)

# 处理 JointDisplacement 部分
for comp in data["components"]:
    if comp.get("type") == "MultiValueSeq" and comp.get("content") == "JointDisplacement":
        original_frames = comp["frames"]
        # 重复每帧
        new_frames = []
        for frame in original_frames:
            new_frames.extend([frame] * repeat_factor)
        # 替换并更新帧数
        comp["frames"] = new_frames
        comp["num_frames"] = len(new_frames)

# 更新顶层总帧数
data["num_frames"] = len(new_frames)

# 写入新的 .seq 文件
with open(output_seq, "w") as f:
    yaml.dump(data, f, sort_keys=False)

output_seq