# Lab Biomédica · Instrumentación, Linux Embebido y Dinámica No Lineal

Repositorio central del laboratorio portátil de ingeniería biomédica, adquisición bioeléctrica y análisis de sistemas dinámicos no lineales (Plan Maestro de 20 semanas: noviembre 2026 – abril 2027).

## Arquitectura del Sistema

* **Estación Base:** Laptop Honor (Intel Core i5, 8 GB RAM) con Debian 13 (Trixie) mínimo en TTY, Neovim y entorno virtual Python (`~/venvs/lab`).
* **Nodo Embebido:** Arduino UNO Q (MPU Qualcomm Dragonwing QRB2210 con Debian Linux vía SSH + MCU STM32U585 en tiempo real para adquisición determinista).
* **Ruta Bioeléctrica en Dos Etapas:**
  1. **Etapa 1 (Validación y BCI por turnos):** `AD8232` + `ADS1115` (I2C, `ALERT/RDY`) + electrodos Ag/AgCl para validación de pipeline con **ECG**, seguido de control discreto por **EOG** ($F_{p1}$) y **SSVEP** ($O_z$ a $12\text{ Hz}$).
  2. **Etapa 2 (Front-end EEG monocanal propio):** Amplificador de instrumentación discreto (`INA128`/`AD620` + `TL072`, pasa-banda $0.5\text{–}40\text{ Hz}$, DRL, alimentación simétrica $\pm 9\text{ V}$) y métricas de complejidad neuronal (Entropía Permutacional y Dimensión Fractal de Higuchi en $F_{p2}$).

## Protocolo de Seguridad Eléctrica Biomédica

Toda adquisición sobre sujeto humano exige cumplir sin excepción:

1. **Alimentación aislada exclusiva por batería** (power bank USB-C PD `5V/3A`, pilas $\pm 9\text{ V}$ y laptop desconectada de la red eléctrica).
2. **Desconexión total** de Hub USB-C, HDMI, Ethernet y osciloscopios de banco durante el contacto con electrodos.
3. **Aislamiento galvánico** en comunicaciones (Wi-Fi/SSH o aislador USB `ADuM3160`/`ADuM4160`).
4. **Limitación de corriente:** resistencias de protección de $100\text{ k}\Omega$ en serie con cada electrodo y compatibilidad electroquímica (sin mezclar metales distintos en un mismo canal), acotando la fuga capacitiva a $I = 2\pi f C V \approx 0.5\ \mu\text{A}$.

## Estructura del Repositorio

```text
lab/
├── README.md          # Arquitectura, seguridad y guía del laboratorio
├── pyproject.toml     # Paquete instalable `labbio` + configuración de pytest
├── requirements.txt   # Dependencias del entorno ~/venvs/lab
├── notes/             # Bitácoras semanales (notes/YYYY-Sxx.md)
├── docs/figs/         # Gráficas, capturas de PulseView, esquemáticos KiCad, .gif
├── src/
│   ├── labbio/        # Código Python importable (señales, DSP, métricas no lineales)
│   └── firmware/      # Firmware C/C++ del STM32U585
├── tests/             # Validación contra señales sintéticas con solución conocida
└── data/              # Solo señales sintéticas o muestras ligeras (CSV)
```

## Aprovisionamiento Base (Debian 13)

```bash
python3 -m venv ~/venvs/lab
source ~/venvs/lab/bin/activate
pip install -r requirements.txt
pip install -e .          # instala src/labbio en modo editable
pytest                    # corre la validación sintética
```

## Flujo de trabajo semanal

1. Copia `notes/_plantilla.md` a `notes/2026-Sxx.md` y registra la sesión.
2. Escribe el algoritmo en `src/labbio/` y su prueba en `tests/`.
3. `pytest` debe pasar **antes** de tocar una bioseñal real.
4. Exporta figuras a `docs/figs/` y enlázalas con rutas relativas: `![escalón RC](docs/figs/rc_step.png)`.
5. `git add -A && git commit -m "S0x: ..." && git push`.
