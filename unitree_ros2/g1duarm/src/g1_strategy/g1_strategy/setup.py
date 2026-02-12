from setuptools import setup, find_packages
import os
from glob import glob

package_name = 'g1_strategy'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        (os.path.join('share', package_name, 'launch'), glob('launch/*.launch.py')),
        (os.path.join('share', package_name, 'config'), glob('config/*.yaml')),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='g1_dev',
    maintainer_email='g1_dev@todo.todo',
    description='G1 Strategy (Interface + Task)',
    license='Apache-2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'g1_strategy_interface = g1_strategy.nodes.g1_strategy_interface:main',
            'g1_strategy_task = g1_strategy.nodes.g1_strategy_task:main',
        ],
    },
)