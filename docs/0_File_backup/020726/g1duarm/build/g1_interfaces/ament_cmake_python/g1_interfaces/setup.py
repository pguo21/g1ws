from setuptools import find_packages
from setuptools import setup

setup(
    name='g1_interfaces',
    version='0.0.0',
    packages=find_packages(
        include=('g1_interfaces', 'g1_interfaces.*')),
)
