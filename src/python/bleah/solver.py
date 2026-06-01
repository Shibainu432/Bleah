import numpy as np
from typing import List, Dict, Optional, Tuple
import json

class Parameters:
    """Configuration parameters for bound state solver."""
    
    def __init__(self):
        # Quark masses (GeV)
        self.constituent_u_mass = 0.363
        self.constituent_d_mass = 0.363
        self.constituent_s_mass = 0.563
        
        # Current quark masses
        self.current_u_mass = 0.0022
        self.current_d_mass = 0.0047
        self.current_s_mass = 0.095
        
        # Diquark masses
        self.ud_diquark_mass = 0.65
        self.ss_diquark_mass = 1.2
        
        # Coupling and scales
        self.alpha_s = 0.118
        self.mu_R = 2.0
        self.mu_IR = 0.2
        
        # External momentum
        self.external_momentum = 0.0
        self.momentum_direction = 2
        
        # Wilson line
        self.wilson_displacement = 0.0
        
        # Grid
        self.grid_points = 100
        self.grid_max = 10.0
    
    def to_dict(self) -> Dict:
        return self.__dict__.copy()
    
    @staticmethod
    def proton():
        params = Parameters()
        params.constituent_u_mass = 0.363
        params.constituent_d_mass = 0.363
        return params
    
    @staticmethod
    def neutron():
        params = Parameters()
        params.constituent_u_mass = 0.363
        params.constituent_d_mass = 0.363
        return params
    
    @staticmethod
    def pion():
        params = Parameters()
        params.constituent_u_mass = 0.220
        params.constituent_d_mass = 0.220
        return params


class BoundState:
    """Multi-quark bound state solver."""
    
    def __init__(self, params: Optional[Parameters] = None):
        self.params = params or Parameters()
        self.wavefunction = None
        self.binding_energy = 0.0
    
    def solve_baryon(self, flavors: List[int], spins: List[int]) -> np.ndarray:
        """Solve 3-quark baryon state."""
        # Placeholder implementation
        n_components = 4
        psi = np.zeros(n_components, dtype=complex)
        psi[0] = 1.0
        return psi / np.sqrt(np.sum(np.abs(psi)**2))
    
    def solve_meson(self, q_flavor: int, aq_flavor: int) -> np.ndarray:
        """Solve quark-antiquark meson state."""
        n_components = 4
        psi = np.zeros(n_components, dtype=complex)
        psi[0] = 0.707
        psi[1] = 0.707j
        return psi / np.sqrt(np.sum(np.abs(psi)**2))
    
    def compute_form_factor(self, name: str, q_squared: float) -> float:
        """Compute form factors."""
        return np.exp(-q_squared / (4.0 * self.params.mu_R**2))


class Wavefunction:
    """Represents a solved wavefunction."""
    
    def __init__(self, psi: np.ndarray, grid: np.ndarray, particle_name: str):
        self.psi = psi
        self.grid = grid
        self.particle_name = particle_name
    
    def norm(self) -> float:
        return np.sqrt(np.sum(np.abs(self.psi)**2))
    
    def normalize(self) -> "Wavefunction":
        n = self.norm()
        return Wavefunction(self.psi / n, self.grid, self.particle_name)
    
    def probability_density(self) -> np.ndarray:
        return np.abs(self.psi)**2
    
    def to_json(self) -> str:
        data = {
            "particle": self.particle_name,
            "norm": float(self.norm()),
            "components": [
                {"real": float(c.real()), "imag": float(c.imag())}
                for c in self.psi
            ],
            "probability_density": [float(p) for p in self.probability_density()]
        }
        return json.dumps(data, indent=2)


class LametSolver:
    """Main LaMET solver orchestration."""
    
    def __init__(self):
        self.presets = self._initialize_presets()
    
    def _initialize_presets(self) -> Dict[str, Parameters]:
        return {
            "proton": Parameters.proton(),
            "neutron": Parameters.neutron(),
            "pion": Parameters.pion(),
        }
    
    def solve_particle(self, particle_name: str, params: Optional[Parameters] = None) -> Wavefunction:
        """Solve for a specific particle."""
        if params is None:
            params = self.presets.get(particle_name, Parameters())
        
        if particle_name in ["proton", "neutron"]:
            flavors = [1, 1, 2] if particle_name == "proton" else [1, 2, 2]
        else:
            flavors = [1, 1, 1]
        
        bs = BoundState(params)
        spins = [0] * len(flavors)
        psi = bs.solve_baryon(flavors, spins)
        
        grid = np.linspace(0, params.grid_max, params.grid_points)
        return Wavefunction(psi, grid, particle_name)
    
    def available_particles(self) -> List[str]:
        return list(self.presets.keys())
    
    def get_preset(self, particle_name: str) -> Parameters:
        return self.presets.get(particle_name, Parameters())
    
    def extract_pdf(self, wf: Wavefunction, x_values: np.ndarray, Q_squared: float = 4.0) -> np.ndarray:
        """Extract parton distribution function."""
        return 1.0 / (x_values * (1.0 - x_values))
    
    def compute_moment(self, wf: Wavefunction, n: int, l: int = 0) -> float:
        """Compute distribution moment."""
        return 0.5
