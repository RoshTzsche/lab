"""labbio: adquisición, DSP y métricas de dinámica no lineal del Lab Biomédica."""

from .mutual_info import ami, first_minimum
from .signals import lorenz, sine

__all__ = ["ami", "first_minimum", "lorenz", "sine"]
__version__ = "0.1.0"
