"""Абагульнены сачыльны прывад: верхні ўзровень.

Уваход - назірання мэты з пеленгам у градусах і пазнакай часе кадра.
Выхад - абсолютны вугал прывада і дазвол дапаможнага выхаду.
Адмова ці старэнне даных не роўныя "мэты няма": прывад сыходзіць у цэнтр,
дапаможны выхад выключаецца.
"""
from dataclasses import dataclass

from kalman import BearingKalman
from pid import PID

# Налады прыкладу. У праекце ўсе лікі - у адным канфігу і па замерах.
PIPELINE_LATENCY_S = 0.09   # затрымка ад кадра да ісполнення, вымяраецца
TRACK_LOST_S = 0.25         # кароткая страта трека
STALE_FRAME_S = 0.20        # старше - даныя не выкарыстоўваем
CORRIDOR_HALF_DEG = 12.0    # корідор выбару новай мэты
SERVO_X_LIMIT_DEG = 40.0
SERVO_Y_LIMIT_DEG = 15.0


@dataclass
class Detection:
    track_id: int
    bearing_x_deg: float    # пеленг адносна восі датчыка
    bearing_y_deg: float
    dist_zone_m: float      # грубая зона з нявызначанасцю, не дальномер
    t_frame: float          # пазнака часу кадра, секунды


@dataclass
class Command:
    angle_x_deg: float
    angle_y_deg: float
    aux_on: bool
    state: str              # track / lost / stale / no_target


def choose_target(detections, current_id):
    """Трымаем бягучы трек; новы выбіраем у корідоре, бліжэй - важнае."""
    if current_id is not None:
        for d in detections:
            if d.track_id == current_id:
                return d
    in_corridor = [d for d in detections
                   if abs(d.bearing_x_deg) <= CORRIDOR_HALF_DEG]
    if not in_corridor:
        return None
    return min(in_corridor, key=lambda d: d.dist_zone_m)


class TrackingDrive:
    def __init__(self):
        self.kx, self.ky = BearingKalman(), BearingKalman()
        self.px, self.py = PID(), PID()
        self.target_id = None
        self.last_seen_t = None
        self.servo_x = 0.0
        self.servo_y = 0.0

    def _center(self, state):
        self.target_id = None
        self.kx.reset(); self.ky.reset(); self.px.reset(); self.py.reset()
        self.servo_x = self.servo_y = 0.0
        return Command(0.0, 0.0, False, state)

    def step(self, detections, now):
        target = choose_target(detections, self.target_id)
        if target is None:
            if (self.last_seen_t is not None
                    and now - self.last_seen_t <= TRACK_LOST_S
                    and self.target_id is not None):
                # Кароткая страта: трымаем апошняе становішча нядоўга.
                if self.kx.predict(now + PIPELINE_LATENCY_S) is not None:
                    return Command(self.servo_x, self.servo_y, True, "lost")
            return self._center("no_target")
        if now - target.t_frame > STALE_FRAME_S:
            return self._center("stale")
        if target.track_id != self.target_id:
            self.target_id = target.track_id
            self.kx.reset(); self.ky.reset(); self.px.reset(); self.py.reset()
        self.last_seen_t = now
        self.kx.update(target.bearing_x_deg, target.t_frame)
        self.ky.update(target.bearing_y_deg, target.t_frame)
        # Прадказанне на момант ісполнення, а не на момант кадра:
        # прывад сустрэне мэта, а не дагоніт яе прошлае становішча.
        t_exec = now + PIPELINE_LATENCY_S
        pred_x = self.kx.predict(t_exec)
        pred_y = self.ky.predict(t_exec)
        err_x = pred_x[0] - self.servo_x
        err_y = pred_y[0] - self.servo_y
        self.servo_x += self.px.compute(err_x, now)
        self.servo_y += self.py.compute(err_y, now)
        self.servo_x = max(-SERVO_X_LIMIT_DEG,
                           min(SERVO_X_LIMIT_DEG, self.servo_x))
        self.servo_y = max(-SERVO_Y_LIMIT_DEG,
                           min(SERVO_Y_LIMIT_DEG, self.servo_y))
        return Command(self.servo_x, self.servo_y, True, "track")
