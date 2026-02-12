from setuptools import setup

package_name = 'g1_motionseq_cyc'

setup(
    name=package_name,
    version='0.0.1',
    packages=[package_name],
    data_files=[
    ('share/g1_motionseq_cyc', ['package.xml']),
    ('share/ament_index/resource_index/packages', ['resource/g1_motionseq_cyc']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='Steve',
    maintainer_email='stevehmguo@gmail.com',
    description='G1 Python motion controller',
    license='Apache-2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'g1_motionseq_cyc = g1_motionseq_cyc.g1_motionseq_cyc:main'
        ],
    },
)

