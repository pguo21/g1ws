from setuptools import setup, find_packages
import os
from glob import glob

package_name = 'g1_test'

setup(
    name=package_name,
    version='1.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        # Launch files
        (os.path.join('share', package_name, 'launch'), glob('launch/*.py')),
        # Config files (yaml and rviz)
        (os.path.join('share', package_name, 'config'), glob('config/*.yaml') + glob('config/*.rviz')),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='G1 Team',
    maintainer_email='g1@test.com',
    description='G1 System Integration Test Package',
    license='MIT',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'test_interface_layer = g1_test.test_interface_layer:main',
            'test_task_layer = g1_test.test_task_layer:main',
            'test_executor_layer = g1_test.test_executor_layer:main',
            'test_full_dataflow = g1_test.test_full_dataflow:main',
            'mock_controlros = g1_test.mock_controlros:main',
            'mujoco_sim_node = g1_test.mujoco_sim_node:main',
            'interactive_arm_controller = g1_test.interactive_arm_controller:main',
        ],
    },
)
