#include "dirac_equation.hpp"
#include <Eigen/Eigenvalues>
#include <cmath>

namespace bleah {

DiracEquation::DiracEquation(int grid_points, double grid_max)
    : grid_points_(grid_points), grid_max_(grid_max), bc_(BoundaryCondition::DIRICHLET) {
    
    grid_.resize(grid_points);
    double dx = grid_max / grid_points;
    for (int i = 0; i < grid_points; ++i) {
        grid_[i] = i * dx;
    }
}

Spinor DiracEquation::solve(
    double mass,
    const std::function<VectorXd(const VectorXd&)>& potential,
    const std::function<double(const VectorXd&)>& scalar_potential) {
    
    MatrixXcd H = build_hamiltonian(mass, potential, scalar_potential);
    Eigen::ComplexEigenSolver<MatrixXcd> solver(H);
    
    VectorXcd ground_state = solver.eigenvectors().col(0);
    return Spinor(ground_state);
}

std::pair<std::vector<double>, std::vector<Spinor>> DiracEquation::solve_eigenvalues(
    double mass,
    const std::function<VectorXd(const VectorXd&)>& potential,
    int num_eigenvalues) {
    
    MatrixXcd H = build_hamiltonian(mass, potential, [](const VectorXd&) { return 0.0; });
    Eigen::ComplexEigenSolver<MatrixXcd> solver(H);
    
    std::vector<double> eigenvalues;
    std::vector<Spinor> eigenfunctions;
    
    int n = std::min(num_eigenvalues, (int)solver.eigenvalues().size());
    for (int i = 0; i < n; ++i) {
        eigenvalues.push_back(solver.eigenvalues()[i].real());
        eigenfunctions.push_back(Spinor(solver.eigenvectors().col(i)));
    }
    
    return {eigenvalues, eigenfunctions};
}

void DiracEquation::set_boundary_condition(BoundaryCondition bc) {
    bc_ = bc;
}

MatrixXcd DiracEquation::build_hamiltonian(
    double mass,
    const std::function<VectorXd(const VectorXd&)>& potential,
    const std::function<double(const VectorXd&)>& scalar_potential) {
    
    int N = grid_points_ * 4;
    MatrixXcd H = MatrixXcd::Zero(N, N);
    double dx = grid_max_ / grid_points_;
    
    MatrixXcd gamma0 = gamma_0();
    MatrixXcd gamma1 = gamma_i(1);
    MatrixXcd kinetic = mass * gamma0;
    
    for (int i = 0; i < grid_points_; ++i) {
        int start = i * 4;
        
        H.block(start, start, 4, 4) += kinetic * (1.0 / (dx * dx));
        
        if (i > 0) {
            H.block(start, start - 4, 4, 4) -= gamma1 * (Complex(0, 1) / (2.0 * dx));
        }
        if (i < grid_points_ - 1) {
            H.block(start, start + 4, 4, 4) += gamma1 * (Complex(0, 1) / (2.0 * dx));
        }
    }
    
    return H;
}

MatrixXcd DiracEquation::gamma_0() {
    MatrixXcd g0(4, 4);
    g0 << 1, 0, 0, 0,
          0, 1, 0, 0,
          0, 0, -1, 0,
          0, 0, 0, -1;
    return g0;
}

MatrixXcd DiracEquation::gamma_i(int i) {
    MatrixXcd gi(4, 4);
    gi << 0, 0, 0, 1,
          0, 0, 1, 0,
          0, -1, 0, 0,
          -1, 0, 0, 0;
    return gi;
}

MatrixXcd DiracEquation::gamma_5() {
    MatrixXcd g5(4, 4);
    g5 << 1, 0, 0, 0,
          0, 1, 0, 0,
          0, 0, -1, 0,
          0, 0, 0, -1;
    return g5;
}

}  // namespace bleah