from setuptools import setup, find_packages

package_name = 'g1_controller'

setup(
    name=package_name,
    version='1.0.0',
    packages=find_packages(),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='Your Name',
    maintainer_email='your@email.com',
    description='G1 robot controller for receiving MoveIt2 joint trajectories',
    license='Apache-2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'joint_trajectory_controller = g1_controller.joint_trajectory_controller:main',
            'test_trajectory = g1_controller.test_trajectory:main',
        ],
    },
)
