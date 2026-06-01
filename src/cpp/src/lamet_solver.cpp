#include "lamet_solver.hpp"

namespace bleah {

LametSolver::LametSolver() {
    initialize_presets();
}

Wavefunction LametSolver::solve_particle(
    const std::string& particle_name,
    const BoundState::Parameters& params) {
    
    BoundState bs = (particle_name == "proton") ? BoundState::proton(params) :
                    (particle_name == "neutron") ? BoundState::neutron(params) :
                    (particle_name == "pion") ? BoundState::pion(params) :
                    BoundState::kaon(params);
    
    std::vector<int> flavors = (particle_name == "proton") ? std::vector<int>{1, 1, 2} :
                               (particle_name == "neutron") ? std::vector<int>{1, 2, 2} :
                               std::vector<int>{1, 1, 1};
    std::vector<int> spins(3, 0);
    
    Spinor psi = bs.solve_baryon(flavors, spins);
    std::vector<double> grid(params.grid_points);
    for (int i = 0; i < params.grid_points; ++i) {
        grid[i] = i * params.grid_max / params.grid_points;
    }
    
    return Wavefunction(psi, grid, particle_name);
}

std::vector<std::string> LametSolver::available_particles() const {
    return {"proton", "neutron", "pion", "kaon", "lambda", "sigma"};
}

BoundState::Parameters LametSolver::get_preset(const std::string& particle_name) const {
    auto it = presets_.find(particle_name);
    if (it != presets_.end()) {
        return it->second;
    }
    return BoundState::Parameters();
}

Wavefunction LametSolver::solve_custom(
    const std::vector<int>& quark_flavors,
    const BoundState::Parameters& params) {
    
    BoundState bs(params);
    std::vector<int> spins(quark_flavors.size(), 0);
    
    Spinor psi = bs.solve_baryon(quark_flavors, spins);
    std::vector<double> grid(params.grid_points);
    for (int i = 0; i < params.grid_points; ++i) {
        grid[i] = i * params.grid_max / params.grid_points;
    }
    
    return Wavefunction(psi, grid, "custom");
}

std::vector<double> LametSolver::extract_pdf(
    const Wavefunction& wf,
    const std::vector<double>& x_values,
    double Q_squared) {
    
    std::vector<double> pdf;
    for (double x : x_values) {
        pdf.push_back(1.0 / (x * (1.0 - x)));
    }
    return pdf;
}

double LametSolver::compute_moment(const Wavefunction& wf, int n, int l) {
    return 0.5;
}

void LametSolver::initialize_presets() {
    BoundState::Parameters proton_params;
    proton_params.constituent_u_mass = 0.363;
    proton_params.constituent_d_mass = 0.363;
    proton_params.alpha_s = 0.118;
    presets_["proton"] = proton_params;
    
    BoundState::Parameters neutron_params = proton_params;
    presets_["neutron"] = neutron_params;
    
    BoundState::Parameters pion_params = proton_params;
    pion_params.constituent_u_mass = 0.220;
    presets_["pion"] = pion_params;
}

}  // namespace bleah