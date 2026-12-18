"""Тэсты без жалеза: мок порта, ганяюцца ў CI.

Правяраюць логіку send_cmd: чыстка буфера, чаканне да \\n, таймаўт.
"""
import pytest

from conftest import send_cmd


class FakeSerial:
    def __init__(self, reply=b"OK\n"):
        self.reply = reply
        self.written = b""
        self.reset_done = False

    def reset_input_buffer(self):
        self.reset_done = True

    def write(self, data):
        self.written += data

    def read(self, _n):
        reply, self.reply = self.reply, b""
        return reply


def test_send_cmd_ok():
    fake = FakeSerial(b"OK\n")
    assert send_cmd(fake, {"cmd": "led", "val": 1}, timeout=1.0) == "OK"
    assert fake.reset_done
    assert fake.written.endswith(b"\n")


def test_send_cmd_timeout():
    fake = FakeSerial(b"")
    with pytest.raises(TimeoutError):
        send_cmd(fake, {"cmd": "led", "val": 1}, timeout=0.2)
