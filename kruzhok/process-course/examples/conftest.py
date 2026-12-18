"""Фікстура платы для hardware-тэстаў.

Без платы hardware-тэсты прапускаюцца (skip), CI застаецца зялёным.
Порт задаецца пераменнай асяроддзя BOARD_PORT, па змаўчанні ttyACM0.
"""
import json
import os
import time

import pytest


def send_cmd(ser, cmd, timeout=2.0):
    """Каманда JSON адным радком, адказ чакаем да \\n з таймаўтам, без sleep."""
    ser.reset_input_buffer()  # чысцім ДА каманды, не пасля
    ser.write((json.dumps(cmd) + "\n").encode())
    deadline = time.monotonic() + timeout
    buf = b""
    while time.monotonic() < deadline:
        chunk = ser.read(64)
        if chunk:
            buf += chunk
            if b"\n" in buf:
                return buf.split(b"\n", 1)[0].decode(errors="replace").strip()
    raise TimeoutError(f"Няма адказу за {timeout} с на каманду {cmd}, "
                       f"прыйшло: {buf!r}")


@pytest.fixture(scope="session")
def board():
    port = os.environ.get("BOARD_PORT", "/dev/ttyACM0")
    try:
        import serial
        ser = serial.Serial(port, 115200, timeout=0.1)
    except Exception as exc:  # няма платы/порта/правоў — skip, не fail
        pytest.skip(f"Плата недаступная на {port}: {exc}")
    time.sleep(0.5)  # даць плаце прачнуцца пасля адкрыцця порта
    ser.reset_input_buffer()
    yield ser
    ser.close()
