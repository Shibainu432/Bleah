#pragma once

#include "bound_state.hpp"
#include "wavefunction.hpp"
#include <memory>
#include <map>
#include <string>

namespace bleah {

/**
 * @class LametSolver
 * @brief Main solver class for LaMET framework
 * 
 * Orchestrates the solution pipeline for relativistic many-body
 * bound states within the Large-Momentum Effective Theory framework.
 */
class LametSolver {
public:
    LametSolver();
    ~LametSolver() = default;

    /**
     * Solve for a specific particle configuration
     */
    Wavefunction solve_particle(
        const std::string& particle_name,
        const BoundState::Parameters& params = BoundState::Parameters()
    );

    /**
     * Available particles: "proton", "neutron", "pion", "kaon", "lambda", etc.
     */
    std::vector<std::string> available_particles() const;

    /**
     * Get preset parameters for a particle
     */
    BoundState::Parameters get_preset(const std::string& particle_name) const;

    /**
     * Solve with custom configuration
     */
    Wavefunction solve_custom(
        const std::vector<int>& quark_flavors,
        const BoundState::Parameters& params
    );

    // PDF extraction
    std::vector<double> extract_pdf(
        const Wavefunction& wf,
        const std::vector<double>& x_values,
        double Q_squared = 4.0
    );

    // Moments of distributions
    double compute_moment(const Wavefunction& wf, int n, int l = 0);

private:
    std::map<std::string, BoundState::Parameters> presets_;

    void initialize_presets();
};

}  // namespace bleah