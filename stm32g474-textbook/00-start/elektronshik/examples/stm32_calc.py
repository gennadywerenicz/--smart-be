"""Правяраемыя разлікі для раздзела 00-start/elektronshik.

Гэта навучальны калькулятар, а не генератар прашыўкі: ён правярае дыяпазоны
PLL G474, ШІМ, кодзіроўку DTG, маштаб ADC/ACS712 і тайм-аут IWDG.
"""

from __future__ import annotations


def pll_g474(source_hz: float, m: int, n: int, r: int) -> dict[str, float]:
    """Вярнуць частаты PLL G474 ці падняць ValueError па-за дыяпазонаў."""
    if not 1 <= m <= 16:
        raise ValueError("PLLM павінен быць 1..16")
    if not 8 <= n <= 127:
        raise ValueError("PLLN павінен быць 8..127")
    if r not in (2, 4, 6, 8):
        raise ValueError("PLLR для SYSCLK павінен быць 2, 4, 6 ці 8")

    pll_in = source_hz / m
    vco = pll_in * n
    sysclk = vco / r

    if not 2_660_000 <= pll_in <= 16_000_000:
        raise ValueError(f"уваход PLL па-за 2.66..16 МГц: {pll_in:.0f} Гц")
    if not 64_000_000 <= vco <= 344_000_000:
        raise ValueError(f"VCO па-за 64..344 МГц: {vco:.0f} Гц")
    if sysclk > 170_000_000:
        raise ValueError(f"SYSCLK вышэй 170 МГц: {sysclk:.0f} Гц")

    return {"pll_in_hz": pll_in, "vco_hz": vco, "sysclk_hz": sysclk}


def pwm(timer_clk_hz: float, psc: int, arr: int, ccr: int | None = None) -> dict[str, float]:
    """Частата і duty edge-aligned PWM mode 1 с актыўным высокім узроўнем."""
    if psc < 0 or arr < 0:
        raise ValueError("PSC і ARR не могуць быць адмоўнымі")
    result = {
        "timer_hz": timer_clk_hz / (psc + 1),
        "pwm_hz": timer_clk_hz / (psc + 1) / (arr + 1),
    }
    if ccr is not None:
        if not 0 <= ccr <= arr + 1:
            raise ValueError("CCR па-за 0..ARR+1")
        result["duty"] = ccr / (arr + 1)
    return result


def dtg_decode_ticks(dtg: int) -> int:
    """Дзекодзіроваць BDTR.DTG у лік tDTS па нелінейной табліцы STM32."""
    if not 0 <= dtg <= 255:
        raise ValueError("DTG павінен быць 0..255")
    if dtg < 128:  # 0xxxxxxx
        return dtg
    if dtg < 192:  # 10xxxxxx
        return (64 + (dtg & 0x3F)) * 2
    if dtg < 224:  # 110xxxxx
        return (32 + (dtg & 0x1F)) * 8
    return (32 + (dtg & 0x1F)) * 16  # 111xxxxx


def dead_time_ns(timer_clk_hz: float, dtg: int, ckd_div: int = 1) -> float:
    """Dead time у нс пры зададзеным дзельніку CKD таймера."""
    if ckd_div not in (1, 2, 4):
        raise ValueError("CKD divider павінен быць 1, 2 ці 4")
    t_dts_ns = ckd_div * 1_000_000_000 / timer_clk_hz
    return dtg_decode_ticks(dtg) * t_dts_ns


def adc_code(voltage: float, vref: float = 3.3, bits: int = 12) -> float:
    """Ідзеальны код ADC без уліку памылак, шуму і насычэння ўваходу."""
    return voltage * ((1 << bits) - 1) / vref


def acs712_20a_voltage(current_a: float, vcc: float = 5.0) -> float:
    """Выхад ACS712-20A: VCC/2 + 100 мВ/А пры VCC=5 В, рацыямэтрычна."""
    sensitivity = 0.100 * vcc / 5.0
    return vcc / 2.0 + sensitivity * current_a


def iwdg_timeout_s(prescaler: int, reload_value: int, lsi_hz: float = 32_000) -> float:
    """Номінальны тайм-аут IWDG з абавязковым RLR + 1."""
    if prescaler not in (4, 8, 16, 32, 64, 128, 256):
        raise ValueError("неверны prescaler IWDG")
    if not 0 <= reload_value <= 0xFFF:
        raise ValueError("RLR павінен быць 0..4095")
    return prescaler * (reload_value + 1) / lsi_hz
