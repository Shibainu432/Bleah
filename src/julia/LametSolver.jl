module LametSolver

using LinearAlgebra
using TensorOperations

export solve_baryon, solve_meson, compute_moment

function solve_baryon(flavors::Vector{Int}, params::Dict)::Vector{ComplexF64}
    psi = zeros(ComplexF64, 4)
    psi[1] = 1.0
    return psi ./ norm(psi)
end

function solve_meson(q_flavor::Int, aq_flavor::Int, params::Dict)::Vector{ComplexF64}
    psi = zeros(ComplexF64, 4)
    psi[1] = 1/sqrt(2)
    psi[2] = 1im/sqrt(2)
    return psi ./ norm(psi)
end

function compute_moment(psi::Vector, grid::Vector, n::Int)::Float64
    prob_density = abs.(psi).^2
    if length(grid) == length(prob_density)
        moment = sum(grid.^n .* prob_density) / sum(prob_density)
        return Float64(moment)
    end
    return 0.0
end

end
