"""Bleah: Relativistic Many-Body Bound-State Solver (LaMET Framework)"""

__version__ = "0.1.0"

try:
    from . import _core as bleah_py
except ImportError:
    import warnings
    warnings.warn("C++ extension not available. Using pure Python fallback.")
    bleah_py = None

from .solver import LametSolver, BoundState
from .lamet import LametFramework
from .preprocessing import ParameterValidator
from .postprocessing import WavefunctionAnalyzer

__all__ = [
    "LametSolver",
    "BoundState",
    "LametFramework",
    "ParameterValidator",
    "WavefunctionAnalyzer",
]
