"""Галоўны цыкл фінальнай версіі на Pi 5.

Камера -> дэтэктар -> Калман/PID -> G474, каманды і heartbeat
25 Гц. Адмова дэтэктара ці камеры: прамень не ўключаем, G474 па
watchdog сам гасіць прамень/ІЧ і цэнтруе сервы.
"""
import sys
import time

from smart_headlight import config as C
from smart_headlight.control import HeadlightControl
from smart_headlight.detector_adapter import DetectorUnavailable, PiDetector
from smart_headlight.g474_link import G474Link


def open_uart():
    import serial
    return serial.Serial(C.UART_PORT, C.UART_BAUD, timeout=0.02)


def main():
    detector = PiDetector()
    try:
        detector.load()
    except DetectorUnavailable as exc:
        print(f"СТОП: {exc}", file=sys.stderr)
        return 2
    try:
        transport = open_uart()
    except Exception as exc:
        print(f"СТОП: UART {C.UART_PORT} недаступны: {exc}", file=sys.stderr)
        detector.close()
        return 2

    ctl = HeadlightControl()
    link = G474Link(transport=transport)
    period = 1.0 / C.COMMAND_HZ
    try:
        while True:
            start = time.monotonic()
            try:
                detections = detector.detect(start)
            except Exception as exc:
                print(f"дэтэктар адмовіў: {exc}", file=sys.stderr)
                detections = []
                # Пусты спіс тут не «чыста»: контур цэнтруе і
                # гасіць прамень, а пры маўчанні спрацуе watchdog G474.
            cmd = ctl.step(detections, now=time.monotonic())
            link.send(cmd)
            elapsed = time.monotonic() - start
            time.sleep(max(0.0, period - elapsed))
    except KeyboardInterrupt:
        pass
    finally:
        detector.close()
        transport.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
