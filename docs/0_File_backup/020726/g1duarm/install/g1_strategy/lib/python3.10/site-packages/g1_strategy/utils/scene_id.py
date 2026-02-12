"""
g1_strategy.utils.scene_id
==========================

Scene ID 管理模块

根据架构设计文档定义:
- update_scene_id(): 当"物体集合/位姿/放置点定义"变化时递增 scene_id

TODO: 实现具体函数
"""

from typing import Optional
import threading


class SceneIdManager:
    """
    Scene ID 管理器
    
    线程安全的 scene_id 维护
    """
    
    def __init__(self, initial_id: int = 0):
        self._scene_id = initial_id
        self._lock = threading.Lock()
    
    @property
    def scene_id(self) -> int:
        """获取当前 scene_id"""
        with self._lock:
            return self._scene_id
    
    def update_scene_id(self, force_increment: bool = False) -> int:
        """
        当"物体集合/位姿/放置点定义"变化时递增 scene_id
        
        Args:
            force_increment: 是否强制递增
            
        Returns:
            新的 scene_id
        """
        with self._lock:
            if force_increment:
                self._scene_id += 1
            return self._scene_id
    
    def reset(self, new_id: int = 0) -> None:
        """重置 scene_id"""
        with self._lock:
            self._scene_id = new_id


# 全局单例
_scene_id_manager: Optional[SceneIdManager] = None


def get_scene_id_manager() -> SceneIdManager:
    """获取全局 SceneIdManager 实例"""
    global _scene_id_manager
    if _scene_id_manager is None:
        _scene_id_manager = SceneIdManager()
    return _scene_id_manager


def update_scene_id(force_increment: bool = False) -> int:
    """便捷函数：更新 scene_id"""
    return get_scene_id_manager().update_scene_id(force_increment)


def get_current_scene_id() -> int:
    """便捷函数：获取当前 scene_id"""
    return get_scene_id_manager().scene_id
