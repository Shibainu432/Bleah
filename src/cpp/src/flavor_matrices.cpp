#include "bound_state.hpp"
#include <cmath>

namespace bleah {

FlavorMatrices::FlavorMatrices() {}

MatrixXcd FlavorMatrices::sigma_0() {
    MatrixXcd s(2, 2);
    s << 1, 0, 0, 1;
    return s;
}

MatrixXcd FlavorMatrices::sigma_x() {
    MatrixXcd s(2, 2);
    s << 0, 1, 1, 0;
    return s;
}

MatrixXcd FlavorMatrices::sigma_y() {
    MatrixXcd s(2, 2);
    s << 0, Complex(0, -1), Complex(0, 1), 0;
    return s;
}

MatrixXcd FlavorMatrices::sigma_z() {
    MatrixXcd s(2, 2);
    s << 1, 0, 0, -1;
    return s;
}

MatrixXcd FlavorMatrices::lambda_matrix(int i) {
    MatrixXcd lambda(3, 3);
    lambda.setZero();
    
    switch(i) {
        case 0:
            lambda = (2.0/std::sqrt(3.0)) * MatrixXcd::Identity(3, 3);
            break;
        case 1:
            lambda(0, 1) = lambda(1, 0) = 1;
            break;
        case 2:
            lambda(0, 1) = Complex(0, -1);
            lambda(1, 0) = Complex(0, 1);
            break;
        case 3:
            lambda(0, 0) = 1;
            lambda(1, 1) = -1;
            break;
        case 4:
            lambda(0, 2) = lambda(2, 0) = 1;
            break;
        case 5:
            lambda(0, 2) = Complex(0, -1);
            lambda(2, 0) = Complex(0, 1);
            break;
        case 6:
            lambda(1, 2) = lambda(2, 1) = 1;
            break;
        case 7:
            lambda(1, 2) = Complex(0, -1);
            lambda(2, 1) = Complex(0, 1);
            break;
        case 8:
            lambda(0, 0) = lambda(1, 1) = 1;
            lambda(2, 2) = -2;
            lambda = lambda / std::sqrt(3.0);
            break;
    }
    return lambda;
}

MatrixXcd FlavorMatrices::flavor_diagonal(const std::vector<double>& quark_masses) const {
    MatrixXcd diag = MatrixXcd::Zero(3, 3);
    for (size_t i = 0; i < std::min(size_t(3), quark_masses.size()); ++i) {
        diag(i, i) = quark_masses[i];
    }
    return diag;
}

MatrixXcd FlavorMatrices::nucleon_flavor_matrix() const {
    return MatrixXcd::Identity(3, 3);
}

MatrixXcd FlavorMatrices::nucleon_spin_matrix() const {
    return sigma_z();
}

MatrixXcd FlavorMatrices::color_singlet() {
    MatrixXcd singlet = (1.0 / std::sqrt(3.0)) * MatrixXcd::Identity(3, 3);
    return singlet;
}

BoundState::BoundState(const Parameters& params)
    : params_(params),
      current_wavefunction_(),
      binding_energy_(0.0),
      dirac_solver_(params.grid_points, params.grid_max),
      flavor_matrices_() {}

Spinor BoundState::solve_baryon(const std::vector<int>& flavors, const std::vector<int>& spins) {
    if (flavors.size() != 3) {
        throw std::invalid_argument("Baryon must have exactly 3 quarks");
    }
    
    std::vector<double> masses(3);
    for (int i = 0; i < 3; ++i) {
        if (flavors[i] == 1) masses[i] = params_.constituent_u_mass;
        else if (flavors[i] == 2) masses[i] = params_.constituent_d_mass;
        else if (flavors[i] == 3) masses[i] = params_.constituent_s_mass;
    }
    
    double avg_mass = (masses[0] + masses[1] + masses[2]) / 3.0;
    
    auto potential = [this](const VectorXd& x) {
        return VectorXd::Zero(3);
    };
    
    auto scalar_potential = [this, avg_mass](const VectorXd& x) {
        double r = x.norm();
        return confinement_potential(r)[0];
    };
    
    current_wavefunction_ = dirac_solver_.solve(avg_mass, potential, scalar_potential);
    return current_wavefunction_;
}

Spinor BoundState::solve_meson(int quark_flavor, int antiquark_flavor) {
    double quark_mass = (quark_flavor == 1) ? params_.constituent_u_mass : params_.constituent_d_mass;
    
    auto potential = [](const VectorXd& x) { return VectorXd::Zero(3); };
    auto scalar_potential = [this](const VectorXd& x) {
        double r = x.norm();
        return confinement_potential(r)[0];
    };
    
    current_wavefunction_ = dirac_solver_.solve(quark_mass, potential, scalar_potential);
    return current_wavefunction_;
}

double BoundState::compute_form_factor(const std::string& name, double momentum_transfer_squared) {
    return std::exp(-momentum_transfer_squared / (4.0 * params_.mu_R * params_.mu_R));
}

BoundState BoundState::proton() {
    return BoundState(Parameters());
}

BoundState BoundState::proton(const Parameters& base_params) {
    return BoundState(base_params);
}

BoundState BoundState::neutron() {
    return BoundState(Parameters());
}

BoundState BoundState::neutron(const Parameters& base_params) {
    return BoundState(base_params);
}

BoundState BoundState::pion() {
    return BoundState(Parameters());
}

BoundState BoundState::pion(const Parameters& base_params) {
    return BoundState(base_params);
}

BoundState BoundState::kaon() {
    return BoundState(Parameters());
}

BoundState BoundState::kaon(const Parameters& base_params) {
    return BoundState(base_params);
}

void BoundState::minimize_energy() {
}

VectorXd BoundState::effective_potential(double r) const {
    return VectorXd::Constant(1, 0.44 * r);
}

VectorXd BoundState::confinement_potential(double r) const {
    double sigma = 0.89;
    return VectorXd::Constant(1, sigma * r);
}

}  // namespace bleah