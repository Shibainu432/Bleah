#include "wavefunction.hpp"
#include <cmath>
#include <sstream>

namespace bleah {

Wavefunction::Wavefunction(
    const Spinor& spinor,
    const std::vector<double>& grid,
    const std::string& particle_name)
    : spinor_(spinor), grid_(grid), particle_name_(particle_name),
      cached_norm_(0.0), norm_cached_(false) {}

double Wavefunction::norm() const {
    if (!norm_cached_) {
        cached_norm_ = spinor_.norm();
        norm_cached_ = true;
    }
    return cached_norm_;
}

Wavefunction Wavefunction::normalized() const {
    double n = norm();
    if (n < 1e-10) throw std::runtime_error("Cannot normalize zero wavefunction");
    return Wavefunction(spinor_.normalized(), grid_, particle_name_);
}

Wavefunction::GridData Wavefunction::evaluate_on_grid(int nx, int ny, int nz) const {
    GridData data;
    double dx = grid_.back() / nx;
    
    for (int i = 0; i < nx; ++i) {
        data.x.push_back(i * dx);
    }
    for (int i = 0; i < ny; ++i) {
        data.y.push_back(i * dx);
    }
    for (int i = 0; i < nz; ++i) {
        data.z.push_back(i * dx);
    }
    
    auto components = spinor_.get_components();
    for (int i = 0; i < nx * ny * nz; ++i) {
        data.psi.push_back(components[i % 4]);
    }
    
    return data;
}

std::vector<double> Wavefunction::probability_density() const {
    auto components = spinor_.get_components();
    std::vector<double> density;
    for (int i = 0; i < components.size(); ++i) {
        density.push_back(std::norm(components[i]));
    }
    return density;
}

double Wavefunction::electric_form_factor(double q_squared) const {
    double Lambda_QCD = 0.2;
    return std::pow(1.0 + q_squared / (0.71 * Lambda_QCD * Lambda_QCD), -2);
}

double Wavefunction::magnetic_form_factor(double q_squared) const {
    double mu = 2.79;
    double Lambda_QCD = 0.2;
    return mu * std::pow(1.0 + q_squared / (0.71 * Lambda_QCD * Lambda_QCD), -2);
}

std::string Wavefunction::to_json() const {
    std::stringstream ss;
    ss << "{";
    ss << "\"particle\":\"" << particle_name_ << "\",";
    ss << "\"norm\":" << norm() << ",";
    
    auto components = spinor_.get_components();
    ss << "\"components\":[";
    for (int i = 0; i < 4; ++i) {
        ss << "{\"real\":" << components[i].real() << ",\"imag\":" << components[i].imag() << "}";
        if (i < 3) ss << ",";
    }
    ss << "],";
    
    auto density = probability_density();
    ss << "\"probability_density\":[";
    for (size_t i = 0; i < density.size(); ++i) {
        ss << density[i];
        if (i < density.size() - 1) ss << ",";
    }
    ss << "]";
    ss << "}";
    
    return ss.str();
}

std::string Wavefunction::to_hdf5() const {
    return "HDF5 export not yet implemented";
}

}  // namespace bleah