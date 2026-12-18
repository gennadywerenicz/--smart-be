#!/usr/bin/env python3
"""Бяспечны HIL-стэнд нізкага напружання.

Правілы: чалавек побач увесь тэст, абмежаванне току блока сілкавання,
апаратная кнопка стопу пад рукой, прашыўка спыняе матор пры
страце heartbeat і па FAULT/Break сама. Без нагляду не запускаць.

Запуск: python3 hil_safe.py --i-am-present --port /dev/ttyACM0
"""
import argparse
import json
import sys
import time

MAX_DURATION_S = 600
MAX_SPEED_RPM = 2000
HEARTBEAT_S = 1.0


def send(ser, cmd):
    ser.write((json.dumps(cmd) + "\n").encode())


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--port", default="/dev/ttyACM0")
    ap.add_argument("--duration", type=int, default=120,
                    help=f"секунд, максімум {MAX_DURATION_S}")
    ap.add_argument("--i-am-present", action="store_true",
                    help="пацвярджэнне: чалавек ля стэнда і кнопкі стопу")
    args = ap.parse_args()

    if not args.i_am_present:
        sys.exit("Адмова: HIL толькі з чалавекам ля стэнда. "
                 "Дадай --i-am-present, калі будзеш побач.")
    duration = min(args.duration, MAX_DURATION_S)

    import serial
    ser = serial.Serial(args.port, 115200, timeout=0.2)
    # Ступені хуткасці: адна каманда на ступень, па раскладзе.
    steps = [(0, 500), (30, 1000), (60, 1500)]
    steps = [(t, min(rpm, MAX_SPEED_RPM)) for t, rpm in steps if t < duration]

    print("Старт HIL. Стоп: Ctrl+C, кнопка стопу на стэндзе, FAULT, таймаўт.")
    start = time.monotonic()
    next_step = 0
    last_heartbeat = 0.0
    last_line_at = start
    try:
        while time.monotonic() - start < duration:
            now = time.monotonic() - start
            if next_step < len(steps) and now >= steps[next_step][0]:
                rpm = steps[next_step][1]
                send(ser, {"cmd": "speed", "val": rpm})
                print(f"{now:.0f} с: хуткасць {rpm} аб/хв")
                next_step += 1
            if now - last_heartbeat >= HEARTBEAT_S:
                send(ser, {"cmd": "heartbeat"})
                last_heartbeat = now
            line = ser.readline().decode(errors="replace").strip()
            if line:
                last_line_at = time.monotonic()
                print(line)
                if "FAULT" in line:
                    print("FAULT ад платы, стоп і канец тэсту.")
                    break
            elif time.monotonic() - last_line_at > 5.0:
                print("Няма радкоў лога 5 с: сувязь або плата мёртвыя, стоп.")
                break
    except KeyboardInterrupt:
        print("Стоп па Ctrl+C.")
    finally:
        try:
            send(ser, {"cmd": "stop"})
        finally:
            ser.close()
    print("HIL скончаны, разбяры лог тэсту.")


if __name__ == "__main__":
    main()
