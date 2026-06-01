#pragma once

#include <Eigen/Dense>
#include <vector>
#include <complex>
#include <memory>

namespace bleah {

using Complex = std::complex<double>;
using MatrixXcd = Eigen::MatrixXcd;
using VectorXcd = Eigen::VectorXcd;
using MatrixXd = Eigen::MatrixXd;
using VectorXd = Eigen::VectorXd;

/**
 * @class Spinor
 * @brief Represents a Dirac spinor with 4 components
 * 
 * A Dirac spinor ψ = (ψ₁, ψ₂, ψ₃, ψ₄)ᵀ where ψ₁,₂ are upper
 * components and ψ₃,₄ are lower components.
 */
class Spinor {
public:
    Spinor();
    explicit Spinor(const VectorXcd& components);
    Spinor(const Spinor& other);
    Spinor& operator=(const Spinor& other);
    ~Spinor() = default;

    // Access components
    inline VectorXcd get_components() const { return components_; }
    inline Complex operator[](size_t i) const { return components_[i]; }
    inline Complex& operator[](size_t i) { return components_[i]; }

    // Upper and lower components
    VectorXcd upper_components() const;
    VectorXcd lower_components() const;
    void set_upper_components(const VectorXcd& upper);
    void set_lower_components(const VectorXcd& lower);

    // Operations
    double norm() const;
    Spinor normalized() const;
    void normalize();

    // Dirac matrices operations
    Spinor gamma_mult(int mu) const;  // γ^μ ψ
    Spinor apply_chirality() const;    // γ^5 ψ

    // Boost operation
    Spinor boost(double momentum, int direction) const;

    // Export/Import
    std::vector<Complex> to_vector() const;
    static Spinor from_vector(const std::vector<Complex>& vec);

private:
    VectorXcd components_;  // 4-component spinor
};

/**
 * @class SpinorBasis
 * @brief Complete spinor basis for hadronic systems
 */
class SpinorBasis {
public:
    explicit SpinorBasis(int num_quarks = 3);

    // Generate standard bases
    static Spinor positive_helicity_up();
    static Spinor positive_helicity_down();
    static Spinor negative_helicity_up();
    static Spinor negative_helicity_down();

    // Flavor combinations
    Spinor quark_spinor(int flavor, int spin, int color) const;

private:
    int num_quarks_;
};

}  // namespace bleah