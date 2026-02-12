"""
g1_strategy.utils.debug_publishers
==================================

Debug 数据发布管理模块

将 Debug 数据发布逻辑从节点代码中分离，便于维护和扩展。

Debug Topics 架构:
- task_debug (精简事件): 轻量级事件通知，适合实时监控
- task_debug/bulk_data (大数据): gTi[], workzone 等完整数据，适合离线分析
- task_debug/plan_motion_goal: PlanMotion Action Goal 数据
- task_debug/plan_motion_result: PlanMotion Action Result 数据  
- task_debug/execution_motion_goal: ExecutionMotion Action Goal 数据
- task_debug/execution_motion_result: ExecutionMotion Action Result 数据

使用方式:
1. 节点初始化时创建 DebugPublisherManager 实例
2. 通过 set_publishers() 设置 ROS publishers
3. 在 task_stages 中通过回调发布数据
"""

from typing import Dict, List, Any, Optional, Callable
from dataclasses import dataclass
from geometry_msgs.msg import PoseStamped
import json
from datetime import datetime


# ============================================================================
# 数据转换工具函数
# ============================================================================

def pose_stamped_to_dict(pose_stamped: Optional[PoseStamped]) -> Dict[str, Any]:
    """将 PoseStamped 转换为 JSON 可序列化的字典"""
    if pose_stamped is None:
        return {}
    try:
        if hasattr(pose_stamped, 'pose'):
            pos = pose_stamped.pose.position
            ori = pose_stamped.pose.orientation
            return {
                "frame_id": pose_stamped.header.frame_id if hasattr(pose_stamped, 'header') else "",
                "x": round(pos.x, 10),
                "y": round(pos.y, 10),
                "z": round(pos.z, 10),
                "qx": round(ori.x, 10),
                "qy": round(ori.y, 10),
                "qz": round(ori.z, 10),
                "qw": round(ori.w, 10)
            }
    except Exception:
        pass
    return {}


def get_object_name(item: Any) -> str:
    """安全获取物体名称"""
    try:
        obj_info = getattr(item, 'object_info', None)
        if obj_info is None:
            return ''
        if isinstance(obj_info, dict):
            return obj_info.get('name', '') or ''
        if hasattr(obj_info, 'object_class'):
            obj_class = obj_info.object_class
            if hasattr(obj_class, 'name'):
                return obj_class.name or ''
    except Exception:
        pass
    return ''


def get_object_type(item: Any) -> str:
    """安全获取物体类型"""
    try:
        obj_info = getattr(item, 'object_info', None)
        if obj_info is None:
            return ''
        if isinstance(obj_info, dict):
            return obj_info.get('type', '') or ''
        if hasattr(obj_info, 'object_class'):
            obj_class = obj_info.object_class
            if hasattr(obj_class, 'type'):
                return obj_class.type or ''
    except Exception:
        pass
    return ''


def target_item_to_dict(item: Any, include_pose: bool = True) -> Dict[str, Any]:
    """将 GraspTargetItem/PlaceTargetItem 转换为字典"""
    result = {
        "object_id": item.get_object_id() if hasattr(item, 'get_object_id') else -1,
        "name": get_object_name(item),
        "type": get_object_type(item),
        "confidence": getattr(item, 'confidence', 0.0),
        "source": getattr(item, 'source', 'unknown'),
    }
    if include_pose and hasattr(item, 'get_pose_stamped'):
        result["pose"] = pose_stamped_to_dict(item.get_pose_stamped())
    return result


def zone_data_to_dict(zone_data: Any, include_poses: bool = True) -> Dict[str, Any]:
    """将 ZoneData 转换为字典"""
    try:
        result = {
            "glist_target_count": len(zone_data.glist_target),
            "glist_offset_count": len(zone_data.glist_offset),
            "plist_target_count": len(zone_data.plist_target),
            "plist_offset_count": len(zone_data.plist_offset),
        }
        
        if include_poses:
            result["glist_items"] = [
                target_item_to_dict(item, include_pose=True)
                for item in zone_data.glist_target
            ]
            result["plist_items"] = [
                target_item_to_dict(item, include_pose=True)
                for item in zone_data.plist_target
            ]
        else:
            # 精简版：只包含 object_id 列表
            result["glist_object_ids"] = [
                item.get_object_id() if hasattr(item, 'get_object_id') else -1
                for item in zone_data.glist_target
            ]
            result["plist_object_ids"] = [
                item.get_object_id() if hasattr(item, 'get_object_id') else -1
                for item in zone_data.plist_target
            ]
        
        return result
    except Exception:
        return {}


# ============================================================================
# Debug 数据构建器
# ============================================================================

class DebugDataBuilder:
    """
    Debug 数据构建器
    
    负责将各种数据结构转换为可发布的 JSON 格式
    分为两种输出模式:
    - compact: 精简版，只包含关键信息和计数
    - full: 完整版，包含所有 pose 数据
    """
    
    @staticmethod
    def build_handlePTS_data(
        target_manager: Any,
        status: str,
        mode: str = "compact"
    ) -> Dict[str, Any]:
        """构建 handlePTS 完成后的数据"""
        include_poses = (mode == "full")
        
        glist = target_manager.glist
        plist = target_manager.plist
        
        base_data = {
            "status": status,
            "glist_counts": {
                "gTi": len(glist.gTi),
                "gTSys": len(glist.gTSys),
                "gTall": len(glist.gTall),
                "gOi": len(glist.gOi),
                "gOSys": len(glist.gOSys),
                "gOall": len(glist.gOall),
            },
            "plist_counts": {
                "target": len(plist.target),
                "offset": len(plist.offset),
            }
        }
        
        if include_poses:
            # Full 模式：包含所有 pose 数据
            base_data["glist_data"] = {
                "gTi": [target_item_to_dict(item, True) for item in glist.gTi],
                "gTSys": [target_item_to_dict(item, True) for item in glist.gTSys],
                "gTall": [target_item_to_dict(item, True) for item in glist.gTall],
            }
            base_data["plist_data"] = {
                "target": [target_item_to_dict(item, True) for item in plist.target],
                "offset": [target_item_to_dict(item, True) for item in plist.offset],
            }
        
        return base_data
    
    @staticmethod
    def build_assignedPTS_data(
        wz_manager: Any,
        status: str,
        mode: str = "compact"
    ) -> Dict[str, Any]:
        """构建 assignedPTS 完成后的数据"""
        include_poses = (mode == "full")
        
        base_data = {
            "status": status,
            "zone_summary": wz_manager.get_zone_summary(),
        }
        
        # 构建每个 zone 的数据
        zones_data = {}
        for zone_name, zone_data in [
            ("left", wz_manager.left()),
            ("right", wz_manager.right()),
            ("shared", wz_manager.shared()),
            ("switch", wz_manager.switch()),
            ("out_of_boundary", wz_manager.out_of_boundary()),
            ("double_check", wz_manager.double_check()),
        ]:
            zones_data[zone_name] = zone_data_to_dict(zone_data, include_poses)
        
        base_data["zones"] = zones_data
        return base_data
    
    @staticmethod
    def build_ik_result_data(
        zone_type: str,
        arm: str,
        ik_sorted_results: List[Any],
        mode: str = "compact"
    ) -> Dict[str, Any]:
        """构建 IK 排序结果数据"""
        base_data = {
            "zone": zone_type,
            "arm": arm,
            "total_count": len(ik_sorted_results),
            "success_count": sum(1 for r in ik_sorted_results if getattr(r, 'ik_success', False)),
        }
        
        if mode == "full":
            base_data["results"] = [
                {
                    "object_id": getattr(r.object_info, 'object_id', -1) if hasattr(r, 'object_info') else -1,
                    "ik_success": getattr(r, 'ik_success', False),
                    "sort_cost": round(getattr(r, 'sort_cost', 0.0), 6),
                    "grasp_target_variant": getattr(r, 'grasp_target_variant', ''),
                    "grasp_offset_variant": getattr(r, 'grasp_offset_variant', ''),
                }
                for r in ik_sorted_results
            ]
        
        return base_data


# ============================================================================
# Debug Publisher Manager
# ============================================================================

class DebugPublisherManager:
    """
    Debug 发布管理器
    
    集中管理所有 debug topic 的发布逻辑
    """
    
    def __init__(self, get_clock: Callable, get_logger: Callable):
        """
        Args:
            get_clock: 获取 ROS clock 的函数 (node.get_clock)
            get_logger: 获取 logger 的函数 (node.get_logger)
        """
        self._get_clock = get_clock
        self._get_logger = get_logger
        
        # Publishers (由节点设置)
        self._debug_pub = None          # task_debug
        self._bulk_data_pub = None      # task_debug/bulk_data
        self._plan_goal_pub = None      # task_debug/plan_motion_goal
        self._plan_result_pub = None    # task_debug/plan_motion_result
        self._exec_goal_pub = None      # task_debug/execution_motion_goal
        self._exec_result_pub = None    # task_debug/execution_motion_result
        
        # 是否启用 bulk data 发布
        self._bulk_data_enabled = True
        
        # 日志截断长度
        self._log_max_length = 1500
    
    def set_publishers(
        self,
        debug_pub=None,
        bulk_data_pub=None,
        plan_goal_pub=None,
        plan_result_pub=None,
        exec_goal_pub=None,
        exec_result_pub=None
    ) -> None:
        """设置 publishers"""
        if debug_pub:
            self._debug_pub = debug_pub
        if bulk_data_pub:
            self._bulk_data_pub = bulk_data_pub
        if plan_goal_pub:
            self._plan_goal_pub = plan_goal_pub
        if plan_result_pub:
            self._plan_result_pub = plan_result_pub
        if exec_goal_pub:
            self._exec_goal_pub = exec_goal_pub
        if exec_result_pub:
            self._exec_result_pub = exec_result_pub
    
    def set_bulk_data_enabled(self, enabled: bool) -> None:
        """设置是否启用 bulk data 发布"""
        self._bulk_data_enabled = enabled
    
    def _publish_json(self, publisher, data: Dict[str, Any], event: str = "") -> None:
        """发布 JSON 格式数据"""
        if publisher is None:
            return
        
        try:
            from std_msgs.msg import String
            msg = String()
            
            publish_data = {
                "event": event,
                "timestamp": self._get_clock().now().nanoseconds,
                "data": data
            }
            
            msg.data = json.dumps(publish_data, default=str)
            publisher.publish(msg)
        except Exception as e:
            self._get_logger().warn(f"Failed to publish debug data: {e}")
    
    def _log_debug(self, event: str, data: Dict[str, Any]) -> None:
        """打印日志 (限制长度)"""
        try:
            json_str = json.dumps(data, default=str, indent=2)
            if len(json_str) > self._log_max_length:
                json_str = json_str[:self._log_max_length] + "\n... (truncated)"
            self._get_logger().info(f"[DEBUG] {event}: {json_str}")
        except Exception:
            pass
    
    # ==================== 公开发布接口 ====================
    
    def publish_event(self, event: str, data: Dict[str, Any]) -> None:
        """
        发布事件到 task_debug topic (精简版)
        
        用于轻量级事件通知，不包含大量数据
        """
        self._publish_json(self._debug_pub, data, event)
        self._log_debug(event, data)
    
    def publish_bulk_data(self, event: str, data: Dict[str, Any]) -> None:
        """
        发布大数据到 task_debug/bulk_data topic
        
        用于包含 gTi[], workzone 完整 pose 等大量数据
        """
        if not self._bulk_data_enabled:
            return
        self._publish_json(self._bulk_data_pub, data, event)
    
    def publish_handlePTS(self, target_manager: Any, status: str) -> None:
        """发布 handlePTS 完成事件"""
        # 精简版到 task_debug
        compact_data = DebugDataBuilder.build_handlePTS_data(target_manager, status, "compact")
        self.publish_event("handlePTS_complete", compact_data)
        
        # 完整版到 bulk_data
        full_data = DebugDataBuilder.build_handlePTS_data(target_manager, status, "full")
        self.publish_bulk_data("handlePTS_complete", full_data)
    
    def publish_assignedPTS(self, wz_manager: Any, status: str) -> None:
        """发布 assignedPTS 完成事件"""
        # 精简版到 task_debug
        compact_data = DebugDataBuilder.build_assignedPTS_data(wz_manager, status, "compact")
        self.publish_event("assignedPTS_complete", compact_data)
        
        # 完整版到 bulk_data
        full_data = DebugDataBuilder.build_assignedPTS_data(wz_manager, status, "full")
        self.publish_bulk_data("assignedPTS_complete", full_data)
    
    def publish_ik_result(
        self,
        zone_type: str,
        arm: str,
        ik_sorted_results: List[Any],
        event_name: str = "ik_result"
    ) -> None:
        """发布 IK 排序结果"""
        # 精简版
        compact_data = DebugDataBuilder.build_ik_result_data(zone_type, arm, ik_sorted_results, "compact")
        self.publish_event(event_name, compact_data)
        
        # 完整版
        full_data = DebugDataBuilder.build_ik_result_data(zone_type, arm, ik_sorted_results, "full")
        self.publish_bulk_data(event_name, full_data)
    
    def publish_plan_motion_goal(self, goal: Any, stage: str, arm: str) -> None:
        """发布 PlanMotion Goal"""
        try:
            data = {
                "stage": stage,
                "arm": arm,
                "scene_id": goal.action_info.scene_id,
                "stage_id": goal.action_info.stage_id,
                "op_id": goal.action_info.op_id,
                "type": goal.action_comp.type,
                "plan_targets_count": len(goal.plan_targets),
            }
            self._publish_json(self._plan_goal_pub, data, "plan_motion_goal")
        except Exception as e:
            self._get_logger().warn(f"Failed to publish plan_motion_goal: {e}")
    
    def publish_plan_motion_result(self, result: Any, stage: str, arm: str) -> None:
        """发布 PlanMotion Result"""
        try:
            data = {
                "stage": stage,
                "arm": arm,
                "object_ik_sorted_count": len(result.object_ik_sorted),
                "plan_msgs_count": len(result.plan_msgs),
                "plan_infos_count": len(result.plan_infos),
            }
            self._publish_json(self._plan_result_pub, data, "plan_motion_result")
        except Exception as e:
            self._get_logger().warn(f"Failed to publish plan_motion_result: {e}")
    
    def publish_execution_motion_goal(self, goal: Any, arm: str) -> None:
        """发布 ExecutionMotion Goal"""
        try:
            data = {
                "arm": arm,
                "has_plan_info_a": goal.plan_info_a.traj_id != 0,
                "has_plan_info_b": goal.plan_info_b.traj_id != 0,
            }
            self._publish_json(self._exec_goal_pub, data, "execution_motion_goal")
        except Exception as e:
            self._get_logger().warn(f"Failed to publish execution_motion_goal: {e}")
    
    def publish_execution_motion_result(self, result: Any, arm: str) -> None:
        """发布 ExecutionMotion Result"""
        try:
            data = {
                "arm": arm,
                "success_a": result.execute_msg_a.success if hasattr(result.execute_msg_a, 'success') else False,
                "success_b": result.execute_msg_b.success if hasattr(result.execute_msg_b, 'success') else False,
            }
            self._publish_json(self._exec_result_pub, data, "execution_motion_result")
        except Exception as e:
            self._get_logger().warn(f"Failed to publish execution_motion_result: {e}")
