# lab

Personal biomedical instrumentation, embedded Linux, and nonlinear dynamics lab (Nov 2026 – Apr 2027).

## Hardware & Pipeline

* **Host:** Debian 13 (TTY), Neovim, Python (`~/venvs/lab`).
* **Node:** Arduino UNO Q (QRB2210 Debian Linux over SSH + STM32U585 for deterministic acquisition).
* **Stage 1 (ECG / EOG / SSVEP):** `AD8232` + `ADS1115` (I2C, `ALERT/RDY`) + Ag/AgCl electrodes. Pipeline validation via ECG, followed by EOG (Fp1) and 12 Hz SSVEP (Oz).
* **Stage 2 (Custom EEG):** Single-channel discrete front-end (`INA128`/`AD620` + `TL072`, 0.5–40 Hz bandpass, DRL, ±9 V) for Permutation Entropy and Higuchi Fractal Dimension (Fp2).

## Electrical Safety

Required for all human-subject acquisition:

* **Battery power only:** USB-C PD power bank (5 V / 3 A), ±9 V batteries, and laptop unplugged from mains.
* **No mains-referenced gear:** Disconnect USB-C hubs, HDMI, Ethernet, and bench oscilloscopes before attaching electrodes.
* **Isolation:** Wi-Fi/SSH or USB isolator (`ADuM3160`/`ADuM4160`).
* **Current limiting:** 100 kΩ series resistors per electrode and matched metals per channel (capacitive leakage ≈ 0.5 µA).

## Layout

```text
lab/
├── src/labbio/      # Signal processing, DSP, nonlinear metrics
├── src/firmware/    # STM32U585 C/C++ firmware
├── tests/           # Synthetic signal validation
├── data/            # Synthetic data and small CSV samples
├── notes/           # Weekly logs (YYYY-Sxx.md)
└── docs/figs/       # Plots, PulseView captures, KiCad schematics
