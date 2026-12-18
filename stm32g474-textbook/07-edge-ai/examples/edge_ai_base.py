"""Базавы кантракт Edge AI: мадэль вяртае назіранні, не загады.

Адзін інтэрфейс для vision, audio і датчыкаў. Небяспека і дзеянне лічыць
асобны пласт рашэння (control.py) па дальнасці, TTC і свежасці даных.
"""
from __future__ import annotations

import time
from abc import ABC, abstractmethod
from dataclasses import dataclass, replace
from enum import Enum
from typing import Any

SCHEMA = "edge-ai/1"


class Status(Enum):
    OK = "ok"                    # уваход быў, мадэль адработала
    NO_DATA = "no_data"          # уваход не прыйшоў; гэта НЕ "чыста"
    BAD_INPUT = "bad_input"      # темно, шум, перагруз, расфокус
    MODEL_ERROR = "model_error"  # ісключенне, бітая мадэль, няма памяці


@dataclass(frozen=True)
class Detection:
    label: str
    score: float  # ацэнка мадэлі; не імавернасць небяспекі
    bbox_xyxy: tuple[float, float, float, float] | None = None
    sector_deg: float | None = None       # пеленг, толькі калі вымераны
    range_m: float | None = None          # толькі ад дальномера/трэкінгу
    range_sigma_m: float | None = None    # нявызначанасць дальнасці
    track_id: int | None = None


@dataclass(frozen=True)
class Observation:
    source: str                  # "camera_front", "mic", "ultrasound"
    model: str                   # імя і версія: "yolo-seg@2026-12-17"
    captured_at_ns: int          # час захопу ўваходу, монотонныя часы
    status: Status
    detections: tuple[Detection, ...] = ()
    schema: str = SCHEMA
    input_quality: float | None = None   # 0..1, калі вымяраецца чэсна
    latency_ms: float | None = None
    detail: str = ""             # прычына адмовы, без персональных даных

    def age_ms(self, now_ns: int) -> float:
        return (now_ns - self.captured_at_ns) / 1e6

    def is_fresh(self, now_ns: int, max_age_ms: float) -> bool:
        return 0 <= self.age_ms(now_ns) <= max_age_ms


class ModelAdapter(ABC):
    """Адаптар адной мадэлі. Падкласс реалізуе load() і predict()."""

    def __init__(self, source: str, model: str) -> None:
        self.source = source
        self.model = model
        self.is_loaded = False

    @abstractmethod
    def load(self) -> None:
        """Загрузіць вагі/runtime. Вызываецца адзін раз пры старце."""

    @abstractmethod
    def predict(self, data: Any, captured_at_ns: int) -> Observation:
        """Апрацаваць адзін уваход, захваченны ў captured_at_ns."""

    def predict_timed(self, data: Any, captured_at_ns: int) -> Observation:
        """predict з замерам latency і перахватам ісключені ў статус.

        Ісключенне мадэлі не павінна роняць галоўны цыкл і не павінна
        выглядаць як "нічога не знайдзена": гэта MODEL_ERROR.
        """
        start = time.monotonic_ns()
        try:
            if data is None:
                return Observation(
                    source=self.source, model=self.model,
                    captured_at_ns=captured_at_ns, status=Status.NO_DATA,
                    detail="input is None",
                )
            obs = self.predict(data, captured_at_ns)
        except Exception as exc:  # мяжа адаптара: статус, а не падзенне
            return Observation(
                source=self.source, model=self.model,
                captured_at_ns=captured_at_ns, status=Status.MODEL_ERROR,
                latency_ms=(time.monotonic_ns() - start) / 1e6,
                detail=f"{type(exc).__name__}: {exc}",
            )
        return replace(obs, latency_ms=(time.monotonic_ns() - start) / 1e6)

    def health_check(self, probe_data: Any) -> bool:
        """Праверка тэстовым выводам, а не флагам is_loaded."""
        if not self.is_loaded:
            return False
        obs = self.predict_timed(probe_data, time.monotonic_ns())
        return obs.status is Status.OK
