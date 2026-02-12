from setuptools import find_packages, setup

package_name = 'src' # Or whatever your package is named

setup(
    # ... other settings like name, version, author, etc.
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='ntu',
    maintainer_email='ntu@todo.todo',
    description='TODO: Package description',
    license='TODO: License declaration',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            # This is where your node executable is defined
            # Format is: 'executable_name = package_name.python_file:main'
            'decoder = src.g1_console_decoder:main', 
            'teleop = src.g1_remote_control:main',
            'SPmove = src.simple_move_arm:main',
            'CPmove = src.simple_control_arm:main',
        ],
    },
)
