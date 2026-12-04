"""Señales sintéticas con solución conocida para validar algoritmos."""

import numpy as np
from scipy.integrate import solve_ivp


def sine(f: float, fs: float, duration: float, phase: float = 0.0) -> np.ndarray:
    """Senoide pura de frecuencia f (Hz) muestreada a fs (Hz)."""
    t = np.arange(int(duration * fs)) / fs
    return np.sin(2 * np.pi * f * t + phase)


def lorenz(n: int = 10_000, dt: float = 0.01, sigma: float = 10.0,
           rho: float = 28.0, beta: float = 8 / 3, transient: int = 1_000,
           x0=(1.0, 1.0, 1.0)) -> np.ndarray:
    """Trayectoria del sistema de Lorenz, forma (n, 3), sin el transitorio."""
    def f(_, s):
        x, y, z = s
        return [sigma * (y - x), x * (rho - z) - y, x * y - beta * z]

    total = n + transient
    t_eval = np.arange(total) * dt
    sol = solve_ivp(f, (0, t_eval[-1]), x0, t_eval=t_eval, rtol=1e-9, atol=1e-9)
    return sol.y.T[transient:]
