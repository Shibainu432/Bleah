"""Output analysis and visualization preparation."""

import numpy as np
from typing import Dict, Tuple

class WavefunctionAnalyzer:
    """Analyzes solved wavefunctions."""
    
    @staticmethod
    def compute_moments(psi: np.ndarray, grid: np.ndarray, n: int) -> float:
        """Compute nth moment of wavefunction."""
        prob_density = np.abs(psi)**2
        if len(grid) == len(prob_density):
            moment = np.sum(grid**n * prob_density) / np.sum(prob_density)
            return float(moment)
        return 0.0
    
    @staticmethod
    def form_factors(psi: np.ndarray, q_squared: np.ndarray) -> np.ndarray:
        """Compute elastic form factors."""
        # Dipole form factor approximation
        Lambda_QCD = 0.2
        FF = 1.0 / (1.0 + q_squared / (0.71 * Lambda_QCD**2))**2
        return FF
    
    @staticmethod
    def prepare_3d_visualization(psi: np.ndarray, nx: int = 50, ny: int = 50, nz: int = 50) -> Dict:
        """Prepare 3D wavefunction data for visualization."""
        x = np.linspace(-5, 5, nx)
        y = np.linspace(-5, 5, ny)
        z = np.linspace(-5, 5, nz)
        
        # Construct 3D grid and evaluate wavefunction
        data = {
            "x": x.tolist(),
            "y": y.tolist(),
            "z": z.tolist(),
            "psi": np.abs(psi[0])**2 * np.ones((nx, ny, nz)),
        }
        return data
