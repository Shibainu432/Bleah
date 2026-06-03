#pragma once

#include "spinor.hpp"
#include "dirac_equation.hpp"
#include <Eigen/Dense>
#include <vector>
#include <complex>
#include <map>

namespace bleah {

/**
 * @class FlavorMatrices
 * @brief Flavor SU(3) and Spin SU(2) matrix operations
 * 
 * Handles quark flavor (u, d, s) and color degree of freedom.
 */
class FlavorMatrices {
public:
    FlavorMatrices();

    // Pauli matrices for spin
    static MatrixXcd sigma_0();
    static MatrixXcd sigma_x();
    static MatrixXcd sigma_y();
    static MatrixXcd sigma_z();

    // Gell-Mann matrices for flavor SU(3)
    static MatrixXcd lambda_matrix(int i);  // i = 0..8

    // Dirac matrices in flavor space
    MatrixXcd flavor_diagonal(const std::vector<double>& quark_masses) const;

    // Construct flavor-spin matrix for nucleon
    MatrixXcd nucleon_flavor_matrix() const;
    MatrixXcd nucleon_spin_matrix() const;

    // Color structure
    static MatrixXcd color_singlet();  // Color-averaged structure

private:
    std::map<int, MatrixXcd> sigma_cache_;
    std::map<int, MatrixXcd> lambda_cache_;
};

/**
 * @class BoundState
 * @brief Multi-quark bound state solver
 * 
 * Solves bound states of quark systems using variational method
 * and LaMET framework.
 */
class BoundState {
public:
    struct Parameters {
        // Quark masses (GeV)
        double constituent_u_mass = 0.363;
        double constituent_d_mass = 0.363;
        double constituent_s_mass = 0.563;

        // Current quark masses
        double current_u_mass = 0.0022;
        double current_d_mass = 0.0047;
        double current_s_mass = 0.095;

        // Diquark masses (effective)
        double ud_diquark_mass = 0.65;
        double ss_diquark_mass = 1.2;

        // Coupling and scales
        double alpha_s = 0.118;  // Strong coupling at MZ
        double mu_R = 2.0;       // Renormalization scale (GeV)
        double mu_IR = 0.2;      // Infrared cutoff (GeV)

        // External momentum (GeV)
        double external_momentum = 0.0;
        int momentum_direction = 2;  // z-direction

        // Wilson line displacement
        double wilson_displacement = 0.0;

        // Grid parameters
        int grid_points = 100;
        double grid_max = 10.0;
    };

    explicit BoundState(const Parameters& params);
    ~BoundState() = default;

    /**
     * Solve for baryon wavefunction (3-quark system)
     * Flavors: 1=u, 2=d, 3=s
     */
    Spinor solve_baryon(
        const std::vector<int>& flavors,
        const std::vector<int>& spins
    );

    /**
     * Solve for meson wavefunction (quark-antiquark)
     */
    Spinor solve_meson(int quark_flavor, int antiquark_flavor);

    /**
     * Compute form factors
     */
    double compute_form_factor(
        const std::string& name,
        double momentum_transfer_squared
    );

    // Pre-configured hadrons
    static BoundState proton();
    static BoundState proton(const Parameters& base_params);
    static BoundState neutron();
    static BoundState neutron(const Parameters& base_params);
    static BoundState pion();
    static BoundState pion(const Parameters& base_params);
    static BoundState kaon();
    static BoundState kaon(const Parameters& base_params);

    // Getters
    inline const Parameters& params() const { return params_; }
    inline const Spinor& wavefunction() const { return current_wavefunction_; }

    // Energy eigenvalue
    double binding_energy() const { return binding_energy_; }

private:
    Parameters params_;
    Spinor current_wavefunction_;
    double binding_energy_;
    DiracEquation dirac_solver_;
    FlavorMatrices flavor_matrices_;

    // Variational minimization
    void minimize_energy();

    // Effective potential for bound state
    VectorXd effective_potential(double r) const;

    // Confinement potential
    VectorXd confinement_potential(double r) const;
};

}  // namespace bleah