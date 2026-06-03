from setuptools import setup, find_packages
from setuptools.extension import Extension
from setuptools.command.build_ext import build_ext
import sys
import setuptools

class get_pybind_include:
    def __str__(self):
        import pybind11
        return pybind11.get_include()

ext_modules = [
    Extension(
        'bleah._core',
        ['src/cpp/src/python_bindings.cpp'],
        include_dirs=[
            'src/cpp/include',
            get_pybind_include(),
        ],
        libraries=['bleah_core', 'blas', 'lapack'],
        library_dirs=['build/lib'],
        language='c++',
        extra_compile_args=['-std=c++17'],
    ),
]

setup(
    name='bleah',
    version='0.1.0',
    author='Shibainu432',
    description='Relativistic Many-Body Bound-State Solver (LaMET Framework)',
    packages=find_packages(),
    install_requires=[
        'numpy>=1.21',
        'scipy>=1.7',
        'torch>=1.10',
        'jax>=0.3',
        'jaxlib>=0.3',
        'pybind11>=2.6',
    ],
    ext_modules=ext_modules,
    cmdclass={'build_ext': build_ext},
    python_requires='>=3.9',
    classifiers=[
        'Development Status :: 3 - Alpha',
        'Intended Audience :: Science/Research',
        'Topic :: Scientific/Engineering :: Physics',
        'Programming Language :: Python :: 3.9',
        'Programming Language :: Python :: 3.10',
        'Programming Language :: Python :: 3.11',
    ],
)