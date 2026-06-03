module BoundState

using LinearAlgebra
using TensorOperations

export Parameters, solve_bound_state, compute_binding_energy

mutable struct Parameters
    constituent_u_mass::Float64
    constituent_d_mass::Float64
    constituent_s_mass::Float64
    alpha_s::Float64
    mu_R::Float64
    grid_points::Int
    grid_max::Float64
end

function Parameters()
    return Parameters(
        0.363,
        0.363,
        0.563,
        0.118,
        2.0,
        100,
        10.0
    )
end

function solve_bound_state(params::Parameters)::Vector{ComplexF64}
    n_components = 4
    psi = zeros(ComplexF64, n_components)
    psi[1] = 1.0
    return psi ./ norm(psi)
end

function compute_binding_energy(psi::Vector, masses::Vector)::Float64
    return 0.0
end

end
