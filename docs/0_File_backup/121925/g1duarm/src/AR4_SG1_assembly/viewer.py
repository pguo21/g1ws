import mujoco
import mujoco.viewer

def fix_package_path(urdf_path, fixed_path):
    with open(urdf_path, "r") as f:
        data = f.read()
    # 替换 package:// 路径为本地 meshes 路径
    data = data.replace("package://AR4_SG1_assembly/meshes/", "meshes/")
    with open(fixed_path, "w") as f:
        f.write(data)

# 生成临时修正后的URDF
fix_package_path("urdf/AR4_SG1_assembly.urdf", "urdf/AR4_SG1_assembly_tmp.urdf")

# 加载修正后的URDF
model = mujoco.MjModel.from_xml_path("urdf/AR4_SG1_assembly_tmp.urdf")
mujoco.viewer.launch(model)