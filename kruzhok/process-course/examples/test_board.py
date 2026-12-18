"""Hardware-тэсты платы. Матор не запускаюць, магутнасць не падаюць.

Запуск на стэндзе:  pytest -m hardware -v
Без платы:         тэсты прапускаюцца.
"""
import pytest

from conftest import send_cmd

pytestmark = pytest.mark.hardware


def test_led(board):
    ans = send_cmd(board, {"cmd": "led", "val": 1})
    assert "OK" in ans, f"LED не адказаў OK, адказ: {ans!r}"


def test_adc_range(board):
    ans = send_cmd(board, {"cmd": "adc"})
    try:
        val = int(ans.strip())
    except ValueError:
        raise AssertionError(f"ADC вярнуў не лік: {ans!r}")
    assert 0 <= val < 4095, f"ADC па-за дыяпазонам 0..4094: {val}"


def test_no_fault_on_start(board):
    ans = send_cmd(board, {"cmd": "status"})
    assert "FAULT" not in ans, f"FAULT адразу пасля старту: {ans!r}"
