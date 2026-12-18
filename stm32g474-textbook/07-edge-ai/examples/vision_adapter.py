"""Vision-адаптар: спіс аб'ектаў і пеленг з геометріі, а не канстанта.

Дэтэктар падстаўляецца callable: frame -> iterable of dict з ключамі
label, score, bbox_xyxy (пікселі) і неабавязкова track_id. Так каркас
працуе і тэсціруецца без вагаў. Ultralytics падключаецца опцыонально
ў load_ultralytics() і толькі калі пакет рэальна ўстаноўлен.
"""
from __future__ import annotations

from typing import Any, Callable, Iterable, Mapping

from edge_ai_base import Detection, ModelAdapter, Observation, Status

Detector = Callable[[Any], Iterable[Mapping[str, Any]]]


class VisionAdapter(ModelAdapter):
    def __init__(
        self,
        detector: Detector,
        *,
        source: str = "camera_front",
        model: str = "vision@dev",
        image_width_px: float,
        horizontal_fov_deg: float,
        min_score: float = 0.0,
    ) -> None:
        super().__init__(source, model)
        if image_width_px <= 0 or not 0 < horizontal_fov_deg < 180:
            raise ValueError("патрэбныя шырыня кадра і FOV камеры з каліброўкі")
        self._detector = detector
        self._width = image_width_px
        self._fov = horizontal_fov_deg
        self._min_score = min_score

    def load(self) -> None:
        # Вагі грузіць той, хто стварыў detector; тут толькі гатоўнасць.
        self.is_loaded = True

    def sector_from_bbox(self, bbox: tuple[float, float, float, float]) -> float:
        """Пеленг цэнтра рамкі: 0 = опцічная вось, плюс = управо.

        Лінейная ацэнка па FOV годзіцца як сектор, не як дакладны вугал:
        для дакладнага патрэбная каліброўка дзісторсіі канкрэтнай камеры.
        """
        center_x = (bbox[0] + bbox[2]) / 2.0
        return (center_x / self._width - 0.5) * self._fov

    def predict(self, data: Any, captured_at_ns: int) -> Observation:
        detections = []
        for item in self._detector(data):
            score = float(item["score"])
            if score < self._min_score:
                continue
            bbox = tuple(float(v) for v in item["bbox_xyxy"])
            if len(bbox) != 4:
                raise ValueError("bbox_xyxy павінен быць з 4 лікаў")
            detections.append(Detection(
                label=str(item["label"]),
                score=score,
                bbox_xyxy=bbox,  # type: ignore[arg-type]
                sector_deg=self.sector_from_bbox(bbox),  # type: ignore[arg-type]
                track_id=item.get("track_id"),
            ))
        # Усе аб'екты, а не boxes[0]: парадак выхаду не азначае небяспека.
        return Observation(
            source=self.source, model=self.model,
            captured_at_ns=captured_at_ns, status=Status.OK,
            detections=tuple(detections),
        )


def load_ultralytics(weights_path: str) -> Detector:
    """Опцыональны дэтэктар на Ultralytics YOLO.

    Імпорт унутры функцыі: без пакета астатняй каркас працуе.
    Вяртае ўсе рамкі кадра; сегментаціонныя маскі, калі патрэбныя,
    разбіраюцца тут ж і кладуцца ў Detection асобным полем праекта.
    """
    try:
        from ultralytics import YOLO  # type: ignore[import-not-found]
    except ImportError as exc:
        raise RuntimeError(
            "ultralytics не ўстаноўлен; падставьце свой detector callable"
        ) from exc

    model = YOLO(weights_path)

    def detect(frame: Any) -> list[dict[str, Any]]:
        result = model(frame, verbose=False)[0]
        out: list[dict[str, Any]] = []
        for box in result.boxes:
            xyxy = [float(v) for v in box.xyxy[0].tolist()]
            out.append({
                "label": str(model.names[int(box.cls[0])]),
                "score": float(box.conf[0]),
                "bbox_xyxy": xyxy,
            })
        return out

    return detect
