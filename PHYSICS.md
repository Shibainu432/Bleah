# Physics Background

## Large-Momentum Effective Theory (LaMET)

LaMET is a theoretical framework developed by Xiangdong Ji that enables the extraction of parton distributions and other light-cone quantities from lattice QCD computations.

### Key Concepts

**Quasi-Parton Distribution Function (Quasi-PDF):**
Relates Euclidean lattice calculations to light-cone physics through:
$$q(x, \mu) = \int \frac{dz}{2\pi} e^{ixz} \langle P| \bar{\psi}(z) \gamma^0 \mathcal{W}(z) \psi(0) |P \rangle$$

where:
- $\mathcal{W}(z)$ is the Wilson line (gauge link)
- $\mu$ is the renormalization scale
- $\gamma^0$ is the Dirac matrix

**Wilson Line Operator:**
Ensures gauge invariance through:
$$\mathcal{W}(z) = \text{exp}\left(ig \int_0^z A^z(\zeta) d\zeta\right)$$

The displacement parameter controls the rapidity region of the quasi-PDF.

## Relativistic Dirac Equation

The solver implements the relativistic quantum mechanics of quarks:
$$(i\gamma^\mu \partial_\mu - m) \psi = 0$$

Where:
- $\gamma^\mu$ are the Dirac gamma matrices
- $m$ is the quark mass
- $\psi$ is the 4-component spinor wavefunction

### Dirac Matrices

In the Weyl representation:
$$\gamma^0 = \begin{pmatrix} 0 & \mathbb{I} \\ \mathbb{I} & 0 \end{pmatrix}, \quad \gamma^i = \begin{pmatrix} 0 & \sigma^i \\ -\sigma^i & 0 \end{pmatrix}$$

$$\gamma^5 = i\gamma^0 \gamma^1 \gamma^2 \gamma^3 = \begin{pmatrix} -\mathbb{I} & 0 \\ 0 & \mathbb{I} \end{pmatrix}$$

## Spinor Structure

A 4-component Dirac spinor:
$$\psi = \begin{pmatrix} \psi_1 \\ \psi_2 \\ \psi_3 \\ \psi_4 \end{pmatrix} = \begin{pmatrix} \chi_{\text{upper}} \\ \phi_{\text{lower}} \end{pmatrix}$$

The upper two components ($\psi_1, \psi_2$) are particle states, lower two ($\psi_3, \psi_4$) are antiparticle states.

### Helicity States

For momentum in +z direction:
$$u(p, +) = \begin{pmatrix} 1 \\ 0 \\ p_z/(E+m) \\ 0 \end{pmatrix}, \quad u(p, -) = \begin{pmatrix} 0 \\ 1 \\ 0 \\ p_z/(E+m) \end{pmatrix}$$

## Flavor and Color Structure

### Flavor SU(3)

Three light quark flavors: up (u), down (d), strange (s)

Flavor matrices (Gell-Mann matrices):
- $\lambda_1, \lambda_2$: off-diagonal u-d mixing
- $\lambda_3, \lambda_8$: diagonal flavor differences
- Others: higher order mixing

### Spin SU(2)

Two spin states:
- Spin up: $|\uparrow\rangle = \begin{pmatrix} 1 \\ 0 \end{pmatrix}$
- Spin down: $|\downarrow\rangle = \begin{pmatrix} 0 \\ 1 \end{pmatrix}$

Pauli matrices for spin:
$$\sigma^x = \begin{pmatrix} 0 & 1 \\ 1 & 0 \end{pmatrix}, \quad \sigma^z = \begin{pmatrix} 1 & 0 \\ 0 & -1 \end{pmatrix}$$

## Bound State Systems

### Baryons (3-Quark Systems)

**Proton (uud):**
- Quark composition: 2 up, 1 down
- Total spin: 1/2
- Electric charge: +1e
- Baryon number: +1

**Neutron (udd):**
- Quark composition: 1 up, 2 down
- Total spin: 1/2
- Electric charge: 0
- Baryon number: +1

### Mesons (Quark-Antiquark Systems)

**Pion ($\pi$):**
- Composition: $u\bar{d}$ or $d\bar{u}$
- Spin: 0 (pseudoscalar)
- Mass: ~140 MeV

**Kaon (K):**
- Composition: $u\bar{s}$ or $d\bar{s}$
- Spin: 0 (pseudoscalar)
- Mass: ~500 MeV

## Quark Mass Schemes

### Constituent Quark Masses

Effective masses that account for the gluonic binding:
- u, d: ~363 MeV (up/down)
- s: ~563 MeV (strange)

### Current Quark Masses

Bare masses from QCD Lagrangian:
- u: ~2.2 MeV
- d: ~4.7 MeV
- s: ~95 MeV

## QCD Evolution

### Running Coupling Constant

The strong coupling $\alpha_s$ runs with scale according to:
$$\alpha_s(Q) = \frac{\alpha_s(Q_0)}{1 + \frac{\alpha_s(Q_0)}{\pi} \beta_0 \ln(Q/Q_0)}$$

where $\beta_0 = 11$ for QCD with 3 colors.

At $M_Z = 91.2$ GeV: $\alpha_s(M_Z) \approx 0.118$

### Renormalization Scales

Common choices:
- $\mu = 2$ GeV: Standard choice for nucleon structure
- $\mu = M_Z = 91.2$ GeV: Electroweak scale
- $\mu = M_{\text{hadron}}$: Hadronic scale

## Form Factors

### Electromagnetic Form Factors

Electric form factor (charge):
$$F_1(q^2) = \langle p'| \gamma^0 |p \rangle$$

Magnetic form factor (anomalous moment):
$$F_2(q^2) = \frac{\kappa}{2m} \langle p'| \sigma^{0i} |p \rangle$$

Dipole approximation:
$$F(q^2) = \frac{1}{(1 + q^2/\Lambda^2)^2}$$

where $\Lambda \approx 0.71 \times \Lambda_{\text{QCD}}$

## Numerical Discretization

### Finite Difference Method

Spatial derivatives discretized on grid:
$$\psi'(x_i) \approx \frac{\psi(x_{i+1}) - \psi(x_{i-1})}{2\Delta x}$$

$$\psi''(x_i) \approx \frac{\psi(x_{i+1}) - 2\psi(x_i) + \psi(x_{i-1})}{\Delta x^2}$$

### Eigenvalue Problem

Discretized Hamiltonian:
$$H = m \gamma^0 + \frac{i}{2\Delta x} \gamma^i (\psi_{i+1} - \psi_{i-1})$$

Ground state found via eigenvalue decomposition:
$$H \psi = E \psi$$

## References

1. Ji, X. (2013). "Parton Physics from Large-Momentum Effective Theory". Physical Review Letters, 110(26), 262002.
2. Jimenez-Delgado, P., & Reya, E. (2013). "Delineating parton distributions and the strong coupling". Physical Review D, 89(7), 074049.
3. Detmold, W., & Lin, C.-J. D. (2006). "The electromagnetic structure of the proton from lattice QCD". Nuclear Physics B, 763(1-2), 147-169.
4. Large Momentum Effective Theory Collaboration website

## Further Reading

- QCD Fundamentals: Peskin & Schroeder, "An Introduction to Quantum Field Theory"
- Lattice QCD: Rothe, "Lattice Gauge Theories: An Introduction"
- Parton Distributions: Sterman, "An Introduction to Quantum Field Theory"
