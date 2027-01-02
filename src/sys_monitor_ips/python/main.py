import glob
import os
import socket
import time
from arduino.app_utils import App, Bridge

_prev_idle = 0
_prev_total = 0


def read_cpu_percent() -> int:
    global _prev_idle, _prev_total
    try:
        with open("/proc/stat", "r", encoding="utf-8") as f:
            parts = f.readline().split()
        vals = [int(x) for x in parts[1:]]
        idle = vals[3] + (vals[4] if len(vals) > 4 else 0)  # idle + iowait
        total = sum(vals)

        d_idle = idle - _prev_idle
        d_total = total - _prev_total
        _prev_idle, _prev_total = idle, total

        if d_total <= 0:
            return 0
        return max(0, min(100, int(round(100.0 * (1.0 - d_idle / d_total)))))
    except OSError:
        return 0


def read_ram_percent() -> int:
    meminfo = {}
    try:
        with open("/proc/meminfo", "r", encoding="utf-8") as f:
            for line in f:
                key, rest = line.split(":", 1)
                meminfo[key] = int(rest.strip().split()[0])
        total = meminfo.get("MemTotal", 0)
        avail = meminfo.get("MemAvailable", meminfo.get("MemFree", 0))
        if total <= 0:
            return 0
        return max(0, min(100, int(round(100.0 * (total - avail) / total))))
    except OSError:
        return 0


def read_soc_temp_c() -> int:
    preferred = []
    fallback = []
    for zone in sorted(glob.glob("/sys/class/thermal/thermal_zone*")):
        temp_path = os.path.join(zone, "temp")
        type_path = os.path.join(zone, "type")
        try:
            with open(temp_path, "r", encoding="utf-8") as f:
                raw = int(f.read().strip())
            temp_c = raw / 1000.0 if raw > 200 else float(raw)
            if not (10.0 <= temp_c <= 115.0):
                continue

            ztype = ""
            if os.path.exists(type_path):
                with open(type_path, "r", encoding="utf-8") as f:
                    ztype = f.read().strip().lower()

            if any(k in ztype for k in ("cpu", "soc", "tsens", "qcom", "core")):
                preferred.append(temp_c)
            else:
                fallback.append(temp_c)
        except (OSError, ValueError):
            continue

    pool = preferred if preferred else fallback
    return int(round(max(pool))) if pool else 0


def read_network() -> tuple[int, str]:
    # UDP connect no envia paquetes; solo consulta la ruta saliente en el kernel
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    try:
        sock.connect(("8.8.8.8", 80))
        ip = sock.getsockname()[0]
        return 1, ip
    except OSError:
        return 0, "OFFLINE"
    finally:
        sock.close()


# Lectura semilla para que el primer delta de CPU sea valido
read_cpu_percent()


def loop():
    net_ok, ip = read_network()
    cpu = read_cpu_percent()
    ram = read_ram_percent()
    temp = read_soc_temp_c()

    payload = f"{net_ok}|{ip}|{cpu}|{ram}|{temp}"
    Bridge.notify("set_telemetry", payload)
    print(f"[sysmon] {payload}")
    time.sleep(1.5)


App.run(user_loop=loop)
