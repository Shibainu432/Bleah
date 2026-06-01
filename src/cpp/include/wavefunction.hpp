#pragma once

#include "spinor.hpp"
#include "bound_state.hpp"
#include <Eigen/Dense>
#include <vector>
#include <complex>
#include <memory>

namespace bleah {

/**
 * @class Wavefunction
 * @brief Represents a solved quark wavefunction
 * 
 * Stores spatial distribution and quantum numbers.
 */
class Wavefunction {
public:
    struct GridData {
        std::vector<double> x, y, z;  // Spatial grid
        std::vector<Complex> psi;     // Wavefunction values
    };

    Wavefunction(
        const Spinor& spinor,
        const std::vector<double>& grid,
        const std::string& particle_name
    );

    // Normalization
    double norm() const;
    Wavefunction normalized() const;

    // Grid data for visualization
    GridData evaluate_on_grid(int nx, int ny, int nz) const;

    // Probability density
    std::vector<double> probability_density() const;

    // Form factors
    double electric_form_factor(double q_squared) const;
    double magnetic_form_factor(double q_squared) const;

    // Export
    std::string to_json() const;
    std::string to_hdf5() const;

    // Getters
    inline const Spinor& spinor() const { return spinor_; }
    inline const std::string& particle_name() const { return particle_name_; }
    inline const std::vector<double>& grid() const { return grid_; }

private:
    Spinor spinor_;
    std::vector<double> grid_;
    std::string particle_name_;

    // Caching
    mutable double cached_norm_;
    mutable bool norm_cached_;
};

}  // namespace bleah