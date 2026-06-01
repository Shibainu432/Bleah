#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "lamet_solver.hpp"

namespace py = pybind11;
using namespace bleah;

PYBIND11_MODULE(bleah_py, m) {
    m.doc() = "Bleah: Relativistic Many-Body Bound-State Solver";

    // Spinor class
    py::class_<Spinor>(m, "Spinor")
        .def(py::init<>()
        .def("norm", &Spinor::norm)
        .def("normalize", &Spinor::normalize)
        .def("normalized", &Spinor::normalized)
        .def("upper_components", &Spinor::upper_components)
        .def("lower_components", &Spinor::lower_components)
        .def("to_vector", &Spinor::to_vector)
        .def("gamma_mult", &Spinor::gamma_mult)
        .def("apply_chirality", &Spinor::apply_chirality)
        .def("boost", &Spinor::boost);

    // BoundState::Parameters
    py::class_<BoundState::Parameters>(m, "Parameters")
        .def(py::init<>())
        .def_readwrite("constituent_u_mass", &BoundState::Parameters::constituent_u_mass)
        .def_readwrite("constituent_d_mass", &BoundState::Parameters::constituent_d_mass)
        .def_readwrite("constituent_s_mass", &BoundState::Parameters::constituent_s_mass)
        .def_readwrite("alpha_s", &BoundState::Parameters::alpha_s)
        .def_readwrite("mu_R", &BoundState::Parameters::mu_R)
        .def_readwrite("external_momentum", &BoundState::Parameters::external_momentum)
        .def_readwrite("wilson_displacement", &BoundState::Parameters::wilson_displacement)
        .def_readwrite("grid_points", &BoundState::Parameters::grid_points);

    // BoundState class
    py::class_<BoundState>(m, "BoundState")
        .def(py::init<const BoundState::Parameters&>())
        .def("solve_baryon", &BoundState::solve_baryon)
        .def("solve_meson", &BoundState::solve_meson)
        .def("compute_form_factor", &BoundState::compute_form_factor)
        .def("binding_energy", &BoundState::binding_energy)
        .def_static("proton", py::overload_cast<const BoundState::Parameters&>(&BoundState::proton))
        .def_static("neutron", py::overload_cast<const BoundState::Parameters&>(&BoundState::neutron))
        .def_static("pion", py::overload_cast<const BoundState::Parameters&>(&BoundState::pion))
        .def_static("kaon", py::overload_cast<const BoundState::Parameters&>(&BoundState::kaon));

    // Wavefunction class
    py::class_<Wavefunction>(m, "Wavefunction")
        .def("norm", &Wavefunction::norm)
        .def("normalized", &Wavefunction::normalized)
        .def("probability_density", &Wavefunction::probability_density)
        .def("electric_form_factor", &Wavefunction::electric_form_factor)
        .def("magnetic_form_factor", &Wavefunction::magnetic_form_factor)
        .def("to_json", &Wavefunction::to_json)
        .def("particle_name", &Wavefunction::particle_name);

    // LametSolver class
    py::class_<LametSolver>(m, "LametSolver")
        .def(py::init<>())
        .def("solve_particle", &LametSolver::solve_particle,
             py::arg("particle_name"),
             py::arg("params") = BoundState::Parameters())
        .def("available_particles", &LametSolver::available_particles)
        .def("get_preset", &LametSolver::get_preset)
        .def("solve_custom", &LametSolver::solve_custom)
        .def("extract_pdf", &LametSolver::extract_pdf)
        .def("compute_moment", &LametSolver::compute_moment);
}
