r"""Información Mutua promedio (AMI) para elegir el retardo de embebimiento.

I(\tau) = \sum_{i,j} p_{ij}(\tau) \log_2 \frac{p_{ij}(\tau)}{p_i p_j}

estimada con histogramas de `bins` celdas (Fraser & Swinney, 1986).
"""

import numpy as np


def _mi(a: np.ndarray, b: np.ndarray, bins: int) -> float:
    pxy, _, _ = np.histogram2d(a, b, bins=bins)
    pxy /= pxy.sum()
    px = pxy.sum(axis=1, keepdims=True)
    py = pxy.sum(axis=0, keepdims=True)
    nz = pxy > 0
    return float(np.sum(pxy[nz] * np.log2(pxy[nz] / (px @ py)[nz])))


def ami(x, max_lag: int, bins: int = 32) -> np.ndarray:
    """Devuelve I(tau) para tau = 0, 1, ..., max_lag (en muestras), en bits."""
    x = np.asarray(x, dtype=float).ravel()
    if max_lag >= x.size:
        raise ValueError("max_lag debe ser menor que la longitud de la señal")
    return np.array([_mi(x[: x.size - k], x[k:], bins) for k in range(max_lag + 1)])


def first_minimum(curve, order: int = 1) -> int:
    """Índice del primer mínimo local de la curva (o -1 si no existe).

    `order` = número de vecinos a cada lado que deben ser >= al punto.
    Con histogramas finitos I(tau) tiene rizo; un `order` > 1 ignora
    mínimos espurios de ese rizo (equivale a scipy.signal.argrelmin).
    """
    c = np.asarray(curve)
    for k in range(1, c.size - 1):
        lo, hi = max(0, k - order), min(c.size, k + order + 1)
        if c[k] < c[k - 1] and c[k] <= c[lo:hi].min():
            return k
    return -1
