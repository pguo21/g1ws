# ObjectInfo: 对应文档中的 object_INFO<object_id, class>
# 物体信息
# 
# 包含:
# - object_id: 物体唯一标识
# - object_class: 物体类别 (ObjectClass)

int32 object_id
ObjectClass object_class    # class<name, type> (字段名改为 object_class 避免 C++ 保留字冲突)
