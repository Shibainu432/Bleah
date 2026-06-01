"""Input preprocessing and validation."""

import numpy as np
from typing import Dict, List

class ParameterValidator:
    """Validates and prepares solver parameters."""
    
    @staticmethod
    def validate(params: Dict) -> bool:
        """Validate parameter dictionary."""
        required_keys = [
            "constituent_u_mass",
            "constituent_d_mass",
            "alpha_s",
            "mu_R"
        ]
        
        for key in required_keys:
            if key not in params:
                raise ValueError(f"Missing required parameter: {key}")
            
            if params[key] <= 0:
                raise ValueError(f"Parameter {key} must be positive: {params[key]}")
        
        return True
    
    @staticmethod
    def prepare_grid(grid_points: int, grid_max: float) -> np.ndarray:
        """Prepare spatial grid."""
        return np.linspace(0, grid_max, grid_points)
    
    @staticmethod
    def construct_spinor_basis(n_quarks: int) -> List[np.ndarray]:
        """Construct spinor basis states."""
        basis = []
        for i in range(4):
            spinor = np.zeros(4, dtype=complex)
            spinor[i] = 1.0
            basis.append(spinor)
        return basis
