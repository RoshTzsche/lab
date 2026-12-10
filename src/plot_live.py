import sys
import re
import threading
from collections import deque
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

VREF = 3.3
MAX_ADC = 16383  # 14 bits: 2^14 - 1
VENTANA = 150    # Muestras visibles en pantalla (~30 s a 5 Hz)

muestras = deque([0.0] * VENTANA, maxlen=VENTANA)
ansi_escape = re.compile(r"\x1B\[[0-?]*[ -/]*[@-~]")


def leer_stdin():
    for linea in sys.stdin:
        limpia = ansi_escape.sub("", linea).strip()
        if limpia.isdigit():
            raw = int(limpia)
            if 0 <= raw <= MAX_ADC:
                muestras.append(raw * VREF / MAX_ADC)


# Hilo en segundo plano para no congelar la ventana X11 mientras espera datos
threading.Thread(target=leer_stdin, daemon=True).start()

fig, ax = plt.subplots()
linea_grafica, = ax.plot(list(muestras), color="tab:cyan", lw=1.5)
ax.set_ylim(-0.2, 3.5)
ax.set_xlim(0, VENTANA - 1)
ax.set_title("Arduino UNO Q - A0 en tiempo real")
ax.set_xlabel("Muestras (ventana deslizante)")
ax.set_ylabel("Voltaje (V)")
ax.grid(True, alpha=0.3)


def actualizar(_frame):
    linea_grafica.set_ydata(list(muestras))
    return (linea_grafica,)


ani = FuncAnimation(fig, actualizar, interval=50, blit=True, cache_frame_data=False)
plt.show()
