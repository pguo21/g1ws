from setuptools import setup
import os
from glob import glob

package_name = 'g1_motion_highcontrol'

setup(
    name=package_name,
    version='0.1.0',
    packages=[package_name],
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),

    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='g1_user',
    maintainer_email='user@example.com',
    description='G1 Motion High Control Node',
    license='MIT',
    entry_points={
        'console_scripts': [
            'g1_motion_highcontrol = g1_motion_highcontrol.g1_motion_highcontrol_node:main',
        ],
    },
)