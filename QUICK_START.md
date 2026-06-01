# Quick Start Guide

## Installation

### Prerequisites
- GCC 11+ or Clang 14+
- CMake 3.20+
- Python 3.9+
- Node.js 16+ (optional, for build tooling)

### Step 1: Clone Repository
```bash
git clone https://github.com/Shibainu432/Bleah.git
cd Bleah
```

### Step 2: Install C++ Dependencies

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install libeigen3-dev libblas-dev liblapack-dev libopenblas-dev
```

**macOS:**
```bash
brew install eigen openblas lapack
```

**With Intel MKL (optional, better performance):**
```bash
sudo apt-get install intel-mkl  # Ubuntu
brew install mkl                 # macOS
```

### Step 3: Install Python Dependencies
```bash
pip install --upgrade pip
pip install numpy scipy torch jax jaxlib pybind11
pip install -e .  # Install Bleah in development mode
```

### Step 4: Build C++ Components
```bash
mkdir -p build
cd build

# Standard build
cmake .. -DENABLE_PYTHON_BINDINGS=ON

# Or with Intel MKL
cmake .. -DENABLE_PYTHON_BINDINGS=ON -DUSE_MKL=ON

make -j$(nproc)
make install
```

### Step 5: Verify Installation
```bash
# Run C++ tests
./build/test_spinor

# Test Python module
python -c "from bleah import LametSolver; solver = LametSolver(); print(solver.available_particles())"
```

## Web Interface

### Local Testing
```bash
# Using Python's built-in server
cd web
python -m http.server 8000

# Then visit: http://localhost:8000
```

### GitHub Pages Deployment
```bash
# Push to gh-pages branch
git add web/*
git commit -m "Update web interface"
git push origin gh-pages

# Visit: https://shibainu432.github.io/Bleah
```

## Usage Examples

### Python API

```python
from bleah import LametSolver, Parameters

# Create solver
solver = LametSolver()

# Solve proton with default parameters
proton_wf = solver.solve_particle("proton")
print(f"Proton norm: {proton_wf.norm()}")
print(f"JSON output:\n{proton_wf.to_json()}")

# Custom parameters
params = Parameters.proton()
params.alpha_s = 0.120  # Modify coupling
params.mu_R = 3.0       # Change renormalization scale

custom_proton = solver.solve_particle("proton", params)

# Available particles
print(solver.available_particles())
# Output: ['proton', 'neutron', 'pion', 'kaon']
```

### C++ API

```cpp
#include "lamet_solver.hpp"
#include <iostream>

using namespace bleah;

int main() {
    LametSolver solver;
    
    // Solve proton
    Wavefunction proton_wf = solver.solve_particle("proton");
    
    // Access wavefunction
    std::cout << "Norm: " << proton_wf.norm() << std::endl;
    std::cout << "JSON: " << proton_wf.to_json() << std::endl;
    
    return 0;
}
```

### Julia API

```julia
include("src/julia/LametSolver.jl")
using .LametSolver

flavors = [1, 1, 2]  # proton
spins = [0, 0, 0]

psi = solve_baryon(flavors, Dict())
println("Norm: ", norm(psi))
```

## Web Interface Usage

1. **Select Particle Preset**:
   - Click "Proton", "Neutron", "Pion", or "Kaon"
   - Parameters auto-fill with optimal values

2. **Adjust Parameters**:
   - Quark masses (GeV)
   - Strong coupling constant (αₛ)
   - Renormalization scale (μᵣ)
   - External hadron momentum
   - Wilson line displacement

3. **Solve**:
   - Click "Solve" button
   - Computation runs in background (Web Worker)
   - Status updates in real-time

4. **Visualize**:
   - 3D wavefunction displayed with color mapping
   - Rotate with mouse (if available)
   - Color intensity = probability density

## Common Tasks

### Change Computational Parameters

```python
params = Parameters()
params.grid_points = 200      # Finer grid
params.alpha_s = 0.120        # Different coupling
params.constituent_u_mass = 0.35  # Custom quark mass

wf = solver.solve_particle("proton", params)
```

### Extract Parton Distribution

```python
x_values = np.linspace(0.01, 0.99, 50)
pdf = solver.extract_pdf(proton_wf, x_values, Q_squared=4.0)
print(pdf)
```

### Compute Form Factors

```python
from bleah import BoundState

bs = BoundState(params)
FF_Q2_0 = bs.compute_form_factor("electric", 0.0)
FF_Q2_1 = bs.compute_form_factor("electric", 1.0)
```

## Troubleshooting

### CMake not finding Eigen3
```bash
cmake .. -DEIGEN3_INCLUDE_DIR=/usr/include/eigen3
```

### Python bindings not building
```bash
pip install pybind11
cmake .. -DENABLE_PYTHON_BINDINGS=ON
```

### MKL link errors
```bash
# Use OpenBLAS instead
cmake .. -DUSE_MKL=OFF
```

### Web worker not loading
- Ensure workers/solver_worker.js is in the correct path
- Check browser console for 404 errors
- Use local HTTP server, not file:// protocol

## Next Steps

- Read [ARCHITECTURE.md](ARCHITECTURE.md) for detailed design
- Check [examples/](examples/) for advanced usage
- See GitHub Issues for feature requests
- Contribute improvements via pull requests
