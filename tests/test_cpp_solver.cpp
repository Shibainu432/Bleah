#include <cassert>
#include <iostream>
#include "lamet_solver.hpp"

using namespace bleah;

int main() {
    std::cout << "Testing Bleah Solver..." << std::endl;

    // Test Spinor
    Spinor s;
    assert(s.norm() == 0.0);
    std::cout << "✓ Spinor default constructor" << std::endl;

    // Test normalization
    VectorXcd components(4);
    components << 1.0, 0.0, 0.0, 0.0;
    Spinor s2(components);
    assert(std::abs(s2.norm() - 1.0) < 1e-10);
    std::cout << "✓ Spinor norm computation" << std::endl;

    // Test LametSolver
    LametSolver solver;
    auto particles = solver.available_particles();
    assert(particles.size() > 0);
    std::cout << "✓ Available particles: " << particles.size() << " particles" << std::endl;

    // Test proton solving
    auto proton_wf = solver.solve_particle("proton");
    assert(proton_wf.norm() > 0);
    std::cout << "✓ Proton wavefunction solved" << std::endl;

    std::cout << "\nAll tests passed!" << std::endl;
    return 0;
}
