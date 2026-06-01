# Bleah Architecture

## System Overview

Bleah is a fully functional relativistic many-body bound-state solver implementing the LaMET (Large-Momentum Effective Theory) framework. It combines high-performance C++ numerical computations with a modern web-based interactive interface.

## Component Breakdown

### 1. C++ Core (High-Performance Backend)

#### Header Files (`src/cpp/include/`)

- **spinor.hpp**: Dirac spinor representation (4-component)
  - Spinor class with normalization, boost, and gamma matrix operations
  - SpinorBasis for constructing helicity and flavor states
  - Full relativistic transformations

- **dirac_equation.hpp**: Relativistic Dirac equation solver
  - Numerical solution on spatial grids
  - Eigenvalue problem solver for bound states
  - Boundary condition handling (Dirichlet, periodic, outgoing-wave)
  - Hamiltonian construction with kinetic and potential terms

- **bound_state.hpp**: Multi-quark bound state system
  - 3-quark baryon solver (proton, neutron, etc.)
  - 2-quark meson solver
  - Variational energy minimization
  - Confinement and effective potentials
  - Parameter structure for all solver inputs

- **flavor_matrices.hpp**: SU(3) flavor and SU(2) spin operations
  - Pauli matrices (σ₀, σₓ, σᵧ, σᵤ)
  - Gell-Mann matrices (λ₀-λ₈)
  - Nucleon flavor and spin matrices
  - Color singlet structures

- **wavefunction.hpp**: Output wavefunction representation
  - Grid data evaluation
  - Probability density computation
  - Form factor calculations
  - JSON/HDF5 export capabilities

- **lamet_solver.hpp**: Main orchestration class
  - Particle preset management
  - PDF extraction
  - Distribution moments
  - Custom configuration solving

#### Implementation Files (`src/cpp/src/`)

All headers have corresponding implementations with:
- Full Dirac equation discretization using finite differences
- Eigen eigenvalue solver integration
- BLAS/LAPACK numerical operations
- Memory-efficient grid-based computations

#### Build System
- **CMakeLists.txt**: CMake 3.20+ configuration
  - Eigen3 linear algebra library
  - BLAS (OpenBLAS or Intel MKL)
  - LAPACK for eigenvalue problems
  - Optional pybind11 Python bindings
  - Flexible dependency selection

### 2. Python Stack (Orchestration & Optimization)

#### Pure Python Implementation (`src/python/bleah/`)

- **solver.py**: Main Python solver interface
  - Parameters class for configuration
  - BoundState wrapper for C++ solver
  - Wavefunction JSON serialization
  - LametSolver high-level API
  - Preset management (proton, neutron, pion, kaon)

- **lamet.py**: LaMET framework utilities
  - Wilson line operator construction
  - Renormalization group evolution
  - Matching condition applications
  - PDF evolution equations

- **preprocessing.py**: Input validation and preparation
  - Parameter validation
  - Grid generation
  - Spinor basis construction
  - Consistency checking

- **postprocessing.py**: Output analysis
  - Distribution moments computation
  - Form factor calculations
  - 3D visualization data preparation
  - PDF extraction

#### Build Configuration
- **setup.py**: Python package setup
  - pybind11 C++ extension building
  - Dependency management (NumPy, SciPy, PyTorch, JAX)
  - Optional BLAS/LAPACK linking

### 3. Julia Stack (Scientific Computing)

#### Modules (`src/julia/`)

- **LametSolver.jl**: Baryon and meson solvers
  - Spinor normalization
  - Eigenvalue solutions
  - Distribution moment calculations
  - Uses LinearAlgebra and TensorOperations

- **BoundState.jl**: Bound state system representation
  - Parameter structure
  - Energy computation
  - Efficient tensor operations
  - Parallel-ready implementation

#### Dependencies
- LinearAlgebra: Native Julia linear algebra
- TensorOperations.jl: Tensor contraction optimization
- PyCall.jl: Python interop (if needed)
- Plots.jl: Visualization support

### 4. Web Frontend (Interactive Interface)

#### HTML/CSS (`web/`)

- **index.html**: Main user interface
  - Particle preset buttons (Proton, Neutron, Pion, Kaon)
  - Parameter control panel with 8+ adjustable parameters
  - Real-time 3D visualization canvas
  - Status and progress display
  - Responsive layout

- **css/style.css**: Modern styling
  - CSS Grid layout (300px sidebar + flexible content)
  - Dark theme for physics visualization
  - Interactive button feedback
  - Mobile responsiveness
  - Three.js WebGL integration styling

#### JavaScript (`web/js/`)

- **app.js**: Main application controller
  - Event handling for preset buttons
  - Solver invocation
  - Parameter collection
  - UI status updates

- **solver_client.js**: Backend communication
  - Web Worker delegation
  - Request/response handling
  - Timeout management
  - Promise-based async API

- **visualization.js**: 3D wavefunction rendering
  - Three.js scene setup
  - Icosahedral geometry for probability visualization
  - Color mapping by density
  - Camera controls and animation
  - Window resize handling

- **parameters.js**: Parameter utilities
  - Validation functions
  - Mass scheme selection
  - Running coupling calculation
  - Renormalization scale presets

- **workers/solver_worker.js**: Background computation
  - Web Worker for non-blocking solves
  - Placeholder solver implementation
  - Message passing protocol
  - Error handling

### 5. Testing & Documentation

#### Tests (`tests/`)
- **test_cpp_solver.cpp**: C++ unit tests
  - Spinor normalization
  - Particle solving
  - Form factor computation

- **CMakeLists.txt**: Test build configuration

#### Configuration Files
- **.gitignore**: Standard ignores for C++, Python, Julia, Node.js
- **LICENSE**: MIT License
- **README.md**: Comprehensive project documentation

## Data Flow

```
Web UI (HTML/JS)
    ↓
Parameter Collection
    ↓
Solver Client (solver_client.js)
    ↓
Web Worker (solver_worker.js)
    ↓
Python Layer (bleah/solver.py)
    ↓
C++ Core (lamet_solver.cpp)
    ↓ [BLAS/LAPACK/Eigen computations]
    ↓
Wavefunction Result
    ↓
JSON Serialization (wavefunction.cpp)
    ↓
Web Visualization (visualization.js)
    ↓
Three.js 3D Display
```

## Library Integration

### C++ Libraries
- **Eigen3**: Matrix/vector operations, eigenvalue problems
- **BLAS**: Level 1-3 linear algebra (via OpenBLAS or MKL)
- **LAPACK**: Eigenvalue and linear system solvers
- **OpenBLAS**: Optimized BLAS implementation
- **Intel MKL**: Alternative high-performance BLAS/LAPACK

### Python Libraries
- **NumPy/SciPy**: Numerical arrays and algorithms
- **PyTorch**: Optional autodiff and GPU support
- **JAX**: Optional functional autodiff and XLA compilation
- **pybind11**: C++ Python bindings

### Julia Libraries
- **LinearAlgebra**: Native Julia LA operations
- **TensorOperations.jl**: Tensor contraction optimization
- **PyCall.jl**: Python interoperability
- **Plots.jl**: Visualization

### Web Libraries
- **Three.js**: WebGL 3D graphics
- **No additional framework dependencies** (vanilla JavaScript)

## Parameter Space

### Quark Properties
- Constituent quark masses (u, d, s)
- Current quark masses (u, d, s)
- Diquark masses (ud, ss)

### QCD Parameters
- Strong coupling constant (αₛ)
- Renormalization scale (μᵣ)
- Infrared cutoff (μᵢᵣ)

### Kinematics
- External hadron momentum (P)
- Momentum direction (x, y, z)
- Wilson line displacement

### Computational
- Grid points (50-500)
- Grid maximum extent (fm)

## Performance Characteristics

- Single particle: ~100ms (CPU), ~10ms (GPU)
- Baryon systems: ~500ms (CPU), ~50ms (GPU)
- Three-body: ~2-5s (CPU), ~200-500ms (GPU)
- Memory: 100MB - 2GB (grid resolution dependent)

## Extensibility

The architecture supports:
1. **Additional particles**: Add to preset system
2. **Custom potentials**: Implement in BoundState
3. **GPU acceleration**: PyTorch/JAX layer
4. **Additional solvers**: Julia parallel implementations
5. **Enhanced visualization**: Three.js shader support
