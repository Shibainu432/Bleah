#include "spinor.hpp"
#include <cmath>
#include <stdexcept>

namespace bleah {

Spinor::Spinor() : components_(VectorXcd::Zero(4)) {}

Spinor::Spinor(const VectorXcd& components) : components_(components) {
    if (components_.size() != 4) {
        throw std::invalid_argument("Spinor must have exactly 4 components");
    }
}

Spinor::Spinor(const Spinor& other) : components_(other.components_) {}

Spinor& Spinor::operator=(const Spinor& other) {
    if (this != &other) {
        components_ = other.components_;
    }
    return *this;
}

VectorXcd Spinor::upper_components() const {
    return components_.head(2);
}

VectorXcd Spinor::lower_components() const {
    return components_.tail(2);
}

void Spinor::set_upper_components(const VectorXcd& upper) {
    if (upper.size() != 2) throw std::invalid_argument("Upper components must have size 2");
    components_.head(2) = upper;
}

void Spinor::set_lower_components(const VectorXcd& lower) {
    if (lower.size() != 2) throw std::invalid_argument("Lower components must have size 2");
    components_.tail(2) = lower;
}

double Spinor::norm() const {
    return std::sqrt((components_.conjugate().array() * components_.array()).sum().real());
}

Spinor Spinor::normalized() const {
    double n = norm();
    if (n < 1e-10) throw std::runtime_error("Cannot normalize zero spinor");
    return Spinor(components_ / n);
}

void Spinor::normalize() {
    *this = normalized();
}

Spinor Spinor::gamma_mult(int mu) const {
    MatrixXcd gamma(4, 4);
    
    if (mu == 0) {
        gamma << 1, 0, 0, 0,
                 0, 1, 0, 0,
                 0, 0, -1, 0,
                 0, 0, 0, -1;
    } else if (mu == 1) {
        gamma << 0, 0, 0, 1,
                 0, 0, 1, 0,
                 0, -1, 0, 0,
                 -1, 0, 0, 0;
    } else if (mu == 2) {
        gamma << 0, 0, 0, Complex(0, -1),
                 0, 0, Complex(0, 1), 0,
                 0, Complex(0, 1), 0, 0,
                 Complex(0, -1), 0, 0, 0;
    } else if (mu == 3) {
        gamma << 0, 0, 1, 0,
                 0, 0, 0, -1,
                 -1, 0, 0, 0,
                 0, 1, 0, 0;
    } else {
        throw std::invalid_argument("Invalid gamma matrix index");
    }
    
    return Spinor(gamma * components_);
}

Spinor Spinor::apply_chirality() const {
    MatrixXcd gamma5(4, 4);
    gamma5 << 0, 0, 1, 0,
              0, 0, 0, 1,
              1, 0, 0, 0,
              0, 1, 0, 0;
    return Spinor(gamma5 * components_);
}

Spinor Spinor::boost(double momentum, int direction) const {
    double mass = 0.363;
    double E = std::sqrt(momentum * momentum + mass * mass);
    double beta = momentum / E;
    double gamma = E / mass;
    
    MatrixXcd boost_matrix = MatrixXcd::Identity(4, 4);
    double sqrt_gamma_plus = std::sqrt((gamma + 1) / 2);
    double sqrt_gamma_minus = std::sqrt((gamma - 1) / 2);
    
    boost_matrix(0, 0) = sqrt_gamma_plus;
    boost_matrix(1, 1) = sqrt_gamma_plus;
    if (direction == 2) {
        boost_matrix(0, 3) = sqrt_gamma_minus;
        boost_matrix(3, 0) = sqrt_gamma_minus;
        boost_matrix(1, 2) = -Complex(0, 1) * sqrt_gamma_minus;
        boost_matrix(2, 1) = Complex(0, 1) * sqrt_gamma_minus;
    }
    
    return Spinor(boost_matrix * components_);
}

std::vector<Complex> Spinor::to_vector() const {
    return std::vector<Complex>(components_.data(), components_.data() + 4);
}

Spinor Spinor::from_vector(const std::vector<Complex>& vec) {
    if (vec.size() != 4) throw std::invalid_argument("Vector must have size 4");
    return Spinor(VectorXcd::Map(const_cast<Complex*>(vec.data()), 4));
}

SpinorBasis::SpinorBasis(int num_quarks) : num_quarks_(num_quarks) {}

Spinor SpinorBasis::positive_helicity_up() {
    VectorXcd components(4);
    components << 1.0, 0.0, 0.0, 0.0;
    return Spinor(components);
}

Spinor SpinorBasis::positive_helicity_down() {
    VectorXcd components(4);
    components << 0.0, 1.0, 0.0, 0.0;
    return Spinor(components);
}

Spinor SpinorBasis::negative_helicity_up() {
    VectorXcd components(4);
    components << 0.0, 0.0, 1.0, 0.0;
    return Spinor(components);
}

Spinor SpinorBasis::negative_helicity_down() {
    VectorXcd components(4);
    components << 0.0, 0.0, 0.0, 1.0;
    return Spinor(components);
}

Spinor SpinorBasis::quark_spinor(int flavor, int spin, int color) const {
    if (spin == 0) {
        return positive_helicity_up();
    } else {
        return positive_helicity_down();
    }
}

}  // namespace bleah