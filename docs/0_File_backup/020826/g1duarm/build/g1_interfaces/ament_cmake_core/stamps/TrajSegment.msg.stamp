# TrajSegment: 对应 traj_segment<segment_type, boundary_index>
# 轨迹分段信息（用于 ExecutionMotion 分段执行）

# segment_type 枚举常量
uint8 FREE_SPACE = 0      # 自由空间轨迹（从当前位置到 offset 或 offset 之间的轨迹）
uint8 LINEAR_SEG1 = 1     # 线性轨迹第一段（offset → target）
uint8 LINEAR_SEG2 = 2     # 线性轨迹第二段（target → offset）

uint8 segment_type        # 轨迹分段类型

# boundary_index: 轨迹分段边界索引
# - 对于 FREE_SPACE：boundary_index = -1（无分段）
# - 对于 LINEAR_SEG1 和 LINEAR_SEG2：记录在原始融合轨迹中的 points[] 边界索引
int32 boundary_index

