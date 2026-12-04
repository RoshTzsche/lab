"""Validación de I(tau) contra señales con solución analítica conocida."""

import numpy as np
import pytest

from labbio import ami, first_minimum, lorenz, sine


def test_sine_first_minimum_at_quarter_period():
    # Una senoide perfecta llena el histograma 2D con una curva de medida cero
    # y I(tau) sale ruidosa; se agrega ruido leve (SNR ~ 26 dB) como en una
    # medición real. Para (sin, cos) el plano de fase es un círculo: mínimo en T/4.
    fs, f = 1000.0, 5.0            # T = 200 muestras -> T/4 = 50
    rng = np.random.default_rng(0)
    x = sine(f, fs, duration=20.0) + 0.05 * rng.normal(size=20_000)
    period = int(fs / f)
    tau = first_minimum(ami(x, max_lag=period, bins=16), order=period // 8)
    assert tau == pytest.approx(period / 4, abs=period // 40)  # ±5 muestras


def test_ami_at_zero_lag_is_entropy_and_maximal():
    x = np.random.default_rng(0).normal(size=5000)
    curve = ami(x, max_lag=10)
    assert curve[0] == curve.max()


def test_white_noise_has_near_zero_mi():
    x = np.random.default_rng(1).normal(size=20_000)
    assert ami(x, max_lag=5, bins=16)[1:].max() < 0.05


def test_lorenz_has_finite_first_minimum():
    x = lorenz(n=8000)[:, 0]
    tau = first_minimum(ami(x, max_lag=60))
    assert 5 <= tau <= 30          # típico ~16-18 muestras con dt = 0.01
