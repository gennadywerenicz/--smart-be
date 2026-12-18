"""Агульныя памочнікі прыкладаў гуртка."""
import argparse, os, sys
import serial
from serial.tools import list_ports

def add_port_args(p: argparse.ArgumentParser) -> None:
    p.add_argument("--port", default=os.environ.get("KRUZHOK_PORT"),
                   help="Порт, напрыклад /dev/ttyACM0 (Nucleo) або /dev/ttyUSB0; "
                        "можна задаць KRUZHOK_PORT")
    p.add_argument("--baud", type=int, default=115200)

def open_serial(args) -> serial.Serial:
    port = args.port
    if not port:
        ports = [x.device for x in list_ports.comports()]
        print("Порт не заданы. Знойдзена:", ", ".join(ports) or "нічога", file=sys.stderr)
        print("Запуск: python3 script.py --port /dev/ttyACM0", file=sys.stderr)
        raise SystemExit(2)
    try:
        return serial.Serial(port, args.baud, timeout=1)
    except serial.SerialException as e:
        print(f"Не адкрыўся {port}: {e}", file=sys.stderr)
        print("Правер: плата падключана, порт правільны, карыстальнік у групе dialout "
              "(id; sudo usermod -aG dialout $USER, потым пералагініцца).", file=sys.stderr)
        raise SystemExit(1)

def read_line(ser: serial.Serial) -> str | None:
    """Адзін радок цалкам; None пры таймаўце або смецці. Частковыя радкі не аддаём."""
    raw = ser.readline()
    if not raw or not raw.endswith(b"\n"):
        return None
    return raw.decode("utf-8", errors="replace").strip()
