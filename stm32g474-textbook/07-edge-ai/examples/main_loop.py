"""Галоўны цыкл на фейковых крыніцах: timestamp, статусы, свежасць.

У рэальным праекце крыніцы — камера, мікрафон і дальномер са сваімі
патокамі/чэргамі; цыкл бярэ апошняе назіранне кожнага канала і
не чакае павольную мадэль, а памечае састарэлы канал як DEGRADED.
"""
from __future__ import annotations

import time

from control import DecisionLayer
from edge_ai_base import Detection, ModelAdapter, Observation, Status


class FakeRangeAdapter(ModelAdapter):
    """Фейковы дальномер: паслядоўнасць дальнасцяў па кадрах."""

    def __init__(self, ranges_m: list[float | None]) -> None:
        super().__init__("ultrasound", "fake-range@dev")
        self._ranges = ranges_m
        self._i = 0

    def load(self) -> None:
        self.is_loaded = True

    def predict(self, data, captured_at_ns: int) -> Observation:
        range_m = self._ranges[min(self._i, len(self._ranges) - 1)]
        self._i += 1
        if range_m is None:  # датчык маўчыць: не "чыста", а NO_DATA
            return Observation(
                source=self.source, model=self.model,
                captured_at_ns=captured_at_ns, status=Status.NO_DATA,
                detail="echo timeout",
            )
        return Observation(
            source=self.source, model=self.model,
            captured_at_ns=captured_at_ns, status=Status.OK,
            detections=(Detection(
                label="obstacle", score=1.0,
                range_m=range_m, range_sigma_m=0.05,
            ),),
        )


def run_demo() -> None:
    sensor = FakeRangeAdapter([3.0, 1.5, 0.4, None, 3.0, 3.0, 3.0, 3.0])
    sensor.load()
    layer = DecisionLayer()
    for frame in range(8):
        captured = time.monotonic_ns()
        obs = sensor.predict_timed(object(), captured)
        decision = layer.decide([obs], now_ns=time.monotonic_ns())
        print(
            f"кадр {frame}: статус={obs.status.value} "
            f"небяспека={decision.danger.name} дзеянне={decision.action} "
            f"прычына={decision.reason}"
        )


if __name__ == "__main__":
    run_demo()
