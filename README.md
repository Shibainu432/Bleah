# Bleah: Relativistic Many-Body Bound-State Solver (LaMET Framework)

A fully functional first-principles relativistic many-body bound-state solver implementing the LaMET (Large-Momentum Effective Theory) framework with interactive 3D wavefunction visualization.

## Features

### Core Solver Capabilities
- **Relativistic Dirac equation solver** for hadronic systems
- **LaMET framework implementation** for parton distribution functions
- **Many-body bound-state computations** using variational methods
- **Multiple solver backends**: C++ (Eigen/BLAS/LAPACK), Python (NumPy/SciPy), Julia (LinearAlgebra)
- **GPU acceleration support** via PyTorch/JAX

### Interactive Web Interface
- **3D wavefunction visualization** using Three.js
- **Real-time parameter modification**
- **Preset particle configurations**:
  - Proton (uud quark composition)
  - Neutron (udd quark composition)
  - Custom particle definitions
- **Parametric control**:
  - Dirac/Spin structure spinors
  - Flavor/Spin matrices
  - Constituent/Current quark masses
  - Diquark masses
  - Renormalization scale (μ)
  - Strong coupling constant (αₛ)
  - External hadron momentum (P)
  - Wilson line operator displacement

## Quick Start

### Installation

```bash
git clone https://github.com/Shibainu432/Bleah.git
cd Bleah

# C++ dependencies
sudo apt-get install libeigen3-dev libblas-dev liblapack-dev libopenblas-dev

# Python
pip install -e .

# Build
mkdir build && cd build
cmake .. -DENABLE_PYTHON_BINDINGS=ON
make -j$(nproc)
```

### Web Interface

Visit: https://shibainu432.github.io/Bleah

## Architecture

- **Backend**: C++ (Eigen, BLAS, LAPACK, OpenBLAS)
- **Optimization**: Python (NumPy, SciPy, PyTorch, JAX)
- **Scientific Computing**: Julia (LinearAlgebra, TensorOperations.jl)
- **Frontend**: JavaScript (Three.js for 3D visualization)

## Key Components

1. **Spinor Class**: 4-component Dirac spinors with boost operations
2. **DiracEquation**: Relativistic equation solver on spatial grids
3. **FlavorMatrices**: SU(3) flavor and SU(2) spin operations
4. **BoundState**: Multi-quark system solver with preset hadrons
5. **LametSolver**: Main orchestration framework
6. **Wavefunction**: Output visualization and export

## References

- Ji (2013) - Parton Physics from Large-Momentum Effective Theory
- Jimenez-Delgado & Reya (2013) - Parton Distributions in QCD
- Large Momentum Effective Theory Collaboration

## License

MIT License

## Status

Active Development | Version 0.1.0-alpha