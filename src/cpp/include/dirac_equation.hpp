#pragma once

#include "spinor.hpp"
#include <Eigen/Dense>
#include <vector>
#include <complex>
#include <functional>

namespace bleah {

/**
 * @class DiracEquation
 * @brief Solver for the relativistic Dirac equation
 * 
 * Implements numerical solution of:
 * (i γ^μ ∂_μ - m) ψ = 0
 * 
 * In presence of external fields and potentials.
 */
class DiracEquation {
public:
    enum class BoundaryCondition {
        DIRICHLET,
        PERIODIC,
        OUTGOING_WAVE
    };

    DiracEquation(int grid_points = 100, double grid_max = 10.0);
    ~DiracEquation() = default;

    /**
     * Solve Dirac equation on spatial grid
     * @param mass Quark mass in GeV
     * @param potential Vector potential Aμ(x)
     * @param scalar_potential Lorentz scalar potential S(x)
     * @return Spinor wavefunction solution
     */
    Spinor solve(
        double mass,
        const std::function<VectorXd(const VectorXd&)>& potential,
        const std::function<double(const VectorXd&)>& scalar_potential
    );

    /**
     * Solve eigenvalue problem for bound states
     * @param mass Quark mass
     * @param potential Vector potential
     * @param num_eigenvalues Number of eigenvalues to compute
     * @return Pair of eigenvalues and eigenfunctions
     */
    std::pair<std::vector<double>, std::vector<Spinor>> solve_eigenvalues(
        double mass,
        const std::function<VectorXd(const VectorXd&)>& potential,
        int num_eigenvalues = 5
    );

    // Getters
    inline int grid_points() const { return grid_points_; }
    inline double grid_max() const { return grid_max_; }
    inline const std::vector<double>& grid() const { return grid_; }

    void set_boundary_condition(BoundaryCondition bc);

private:
    int grid_points_;
    double grid_max_;
    std::vector<double> grid_;
    BoundaryCondition bc_;

    // Build discretized Hamiltonian
    MatrixXcd build_hamiltonian(
        double mass,
        const std::function<VectorXd(const VectorXd&)>& potential,
        const std::function<double(const VectorXd&)>& scalar_potential
    );

    // Generate Dirac matrices
    static MatrixXcd gamma_0();
    static MatrixXcd gamma_i(int i);  // i = 1,2,3 for spatial directions
    static MatrixXcd gamma_5();
};

}  // namespace bleah