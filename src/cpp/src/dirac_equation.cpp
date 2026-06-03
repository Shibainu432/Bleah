#include "dirac_equation.hpp"
#include <Eigen/Eigenvalues>
#include <cmath>
#include <limits>
#include <stdexcept>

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
    Eigen::SelfAdjointEigenSolver<MatrixXcd> solver(H);
    
    // Find the positive energy state closest to mass (the bound state)
    int ground_state_idx = 0;
    double min_diff = std::numeric_limits<double>::max();
    for (int i = 0; i < solver.eigenvalues().size(); ++i) {
        double val = solver.eigenvalues()[i];
        if (val > 0) {
            double diff = std::abs(val - mass);
            if (diff < min_diff) {
                min_diff = diff;
                ground_state_idx = i;
            }
        }
    }
    
    VectorXcd ground_state = solver.eigenvectors().col(ground_state_idx);
    return Spinor(ground_state.head(4));
}

std::pair<std::vector<double>, std::vector<Spinor>> DiracEquation::solve_eigenvalues(
    double mass,
    const std::function<VectorXd(const VectorXd&)>& potential,
    int num_eigenvalues) {
    
    MatrixXcd H = build_hamiltonian(mass, potential, [](const VectorXd&) { return 0.0; });
    Eigen::SelfAdjointEigenSolver<MatrixXcd> solver(H);
    
    std::vector<double> eigenvalues;
    std::vector<Spinor> eigenfunctions;
    
    int count = 0;
    for (int i = 0; i < solver.eigenvalues().size(); ++i) {
        double val = solver.eigenvalues()[i];
        if (val > 0) {
            eigenvalues.push_back(val);
            eigenfunctions.push_back(Spinor(solver.eigenvectors().col(i).head(4)));
            count++;
            if (count >= num_eigenvalues) break;
        }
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
    MatrixXcd alpha1 = gamma0 * gamma1;
    
    for (int i = 0; i < grid_points_; ++i) {
        int start = i * 4;
        VectorXd x_val(1);
        x_val(0) = grid_[i];
        
        double S = scalar_potential(x_val);
        VectorXd A = potential(x_val);
        
        MatrixXcd diagonal_term = (mass + S) * gamma0;
        if (A.size() >= 3) {
            diagonal_term += A(0) * alpha1;
        }
        
        H.block(start, start, 4, 4) += diagonal_term;
        
        if (i > 0) {
            H.block(start, start - 4, 4, 4) += alpha1 * (Complex(0, 1) / (2.0 * dx));
        }
        if (i < grid_points_ - 1) {
            H.block(start, start + 4, 4, 4) -= alpha1 * (Complex(0, 1) / (2.0 * dx));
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
    if (i == 1) {
        gi << 0, 0, 0, 1,
              0, 0, 1, 0,
              0, -1, 0, 0,
              -1, 0, 0, 0;
    } else if (i == 2) {
        gi << 0, 0, 0, Complex(0, -1),
              0, 0, Complex(0, 1), 0,
              0, Complex(0, 1), 0, 0,
              Complex(0, -1), 0, 0, 0;
    } else if (i == 3) {
        gi << 0, 0, 1, 0,
              0, 0, 0, -1,
              -1, 0, 0, 0,
              0, 1, 0, 0;
    } else {
        throw std::invalid_argument("Invalid gamma matrix index");
    }
    return gi;
}

MatrixXcd DiracEquation::gamma_5() {
    MatrixXcd g5(4, 4);
    g5 << 0, 0, 1, 0,
          0, 0, 0, 1,
          1, 0, 0, 0,
          0, 1, 0, 0;
    return g5;
}

}  // namespace bleah