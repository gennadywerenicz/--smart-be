"""Трэкінг каляровай плямы без ШІ: HSV + маска + кампаненты.

Верхні ўзровень (ПК/аднаплатнік). Той жа алгарытм на G474 - blob_tracker.c
побач. Чыстая логіка станаў вынесена з OpenCV, каб тэсціровалась без
камеры і без cv2: test_opencv_logic.py.

Запуск з камерай: python3 opencv_hsv_tracker.py
Патрэбны opencv-python. Парогі калібруюцца пад сваю камеру і свет, см. README
модуля: аўтоэкспозіцыю і баланс белага пасля каліброўкі зафіксаваць.
"""

# Дыяпазоны краснага ў HSV OpenCV: H 0..179, красны на абодвух канцах шкалы.
# S і V знізу адрезаюць серое і цёмнае, дзе адценок шуміць.
RED_RANGES = (
    ((0, 90, 60), (10, 255, 255)),
    ((170, 90, 60), (179, 255, 255)),
)


class TrackState:
    """Захоп/страта з гістэрэзісам па плошчадзі і пацвярджэннем кадрамі.

    Тая ж логіка, што ў blob_tracker.c: acquire строже keep, страта пасля
    lost_frames прапускаў, стан LOST - адзін кадр, далей NO_TARGET.
    """

    NO_TARGET = "no_target"
    ACQUIRING = "acquiring"
    TRACKING = "tracking"
    LOST = "lost"

    def __init__(self, min_area_acquire=500, min_area_keep=250,
                 acquire_frames=2, lost_frames=5):
        self.min_area_acquire = min_area_acquire
        self.min_area_keep = min_area_keep
        self.acquire_frames = acquire_frames
        self.lost_frames = lost_frames
        self.state = self.NO_TARGET
        self.hit_streak = 0
        self.miss_count = 0

    @property
    def min_area(self):
        if self.state in (self.TRACKING, self.ACQUIRING):
            return self.min_area_keep
        return self.min_area_acquire

    def update(self, found):
        if found:
            self.miss_count = 0
            if self.state == self.TRACKING:
                pass
            else:
                self.hit_streak += 1
                self.state = (self.TRACKING
                              if self.hit_streak >= self.acquire_frames
                              else self.ACQUIRING)
        else:
            self.hit_streak = 0
            if self.state in (self.TRACKING, self.ACQUIRING):
                self.miss_count += 1
                if self.miss_count >= self.lost_frames:
                    self.state = self.LOST
                    self.miss_count = 0
            elif self.state == self.LOST:
                self.state = self.NO_TARGET
        return self.state


def choose_component(components, last_center=None, gate_radius=None):
    """Выбраць кампаненту: спіс слоўнікаў area/cx/cy.

    Без прошлага цэнтра - самая большая. З цэнтрам і варотамі кандзідаты па-за
    варот адбрасываюцца, унутры бліжэй да цэнтру - лепей: чужое вялікае пляма
    збоку не ўводзіць трек. Вяртае кампаненту ці None.
    """
    best = None
    best_score = None
    for comp in components:
        score = float(comp["area"])
        if last_center is not None and gate_radius:
            dx = comp["cx"] - last_center[0]
            dy = comp["cy"] - last_center[1]
            dist2 = dx * dx + dy * dy
            if dist2 > gate_radius * gate_radius:
                continue
            score /= 1.0 + dist2 / (gate_radius * gate_radius)
        if best is None or score > best_score:
            best, best_score = comp, score
    return best


def ema(y, x, alpha):
    """Экспоненцыальнае згладжванне. Гэта не Калман: няма хуткасці і
    прадказання, ёсць запаздыванне ~(1-alpha)/alpha кадраў на рампе.
    Патрэбны прогноз на затрымку - модуль 08."""
    return y + alpha * (x - y)


def find_red_components(frame_bgr):
    """Кадр BGR -> спіс кампанент краснага: area/cx/cy/bbox.

    Маскі двух дыяпазонаў об'едзіняюцца bitwise_or, НЕ сложеннем: 255+255 В
    uint8 пераполняецца ў 254, і піксель на стыке дыяпазонаў выпадае.
    Цэнтр - моманты маскі кампаненты (connectedComponentsWithStats дае
    цэнтроід па пікселях), а не моманты контура: контурныя моманты лічаць
    плошчадь палігона мяжы, для рванай плямы гэта іншы цэнтр.
    """
    import cv2
    import numpy as np

    hsv = cv2.cvtColor(frame_bgr, cv2.COLOR_BGR2HSV)
    mask = None
    for lower, upper in RED_RANGES:
        part = cv2.inRange(hsv, np.array(lower), np.array(upper))
        mask = part if mask is None else cv2.bitwise_or(mask, part)
    # Морфологія: ядро падбіраецца пад памер плямы і шум. Занадта вялікае
    # ядро с'ест тонкі аб'ект; OPEN супраць крошек, CLOSE супраць дырок.
    kernel = cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (5, 5))
    mask = cv2.morphologyEx(mask, cv2.MORPH_OPEN, kernel)
    mask = cv2.morphologyEx(mask, cv2.MORPH_CLOSE, kernel)

    count, _labels, stats, centroids = cv2.connectedComponentsWithStats(
        mask, connectivity=8)
    components = []
    for i in range(1, count):  # 0 - фон
        x, y, w, h, area = stats[i]
        components.append({
            "area": int(area),
            "cx": float(centroids[i][0]),
            "cy": float(centroids[i][1]),
            "bbox": (int(x), int(y), int(w), int(h)),
        })
    return components, mask


def main():
    import cv2

    cap = cv2.VideoCapture(0)
    cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
    cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)
    # Пасля каліброўкі парогаў зафіксаваць экспозіцыю і баланс белага,
    # інакш камера сама ўведзёт колеры з дыяпазонаў. Значэння і паддзержка
    # залежаць ад камеры: правяраць, што set рэальна прыменілся.
    # cap.set(cv2.CAP_PROP_AUTO_EXPOSURE, 0.25)  # ручны рэжым, залежыць ад драйвера
    # cap.set(cv2.CAP_PROP_AUTO_WB, 0)

    state = TrackState()
    last_center = None
    smooth = None
    while True:
        ok, frame = cap.read()
        if not ok:
            break
        components, mask = find_red_components(frame)
        components = [c for c in components if c["area"] >= state.min_area]
        gate = 120 if state.state == TrackState.TRACKING else None
        comp = choose_component(components, last_center, gate)
        state.update(comp is not None)
        if comp is not None:
            last_center = (comp["cx"], comp["cy"])
            smooth = last_center if smooth is None else (
                ema(smooth[0], comp["cx"], 0.4),
                ema(smooth[1], comp["cy"], 0.4))
            cv2.circle(frame, (int(smooth[0]), int(smooth[1])), 8, (0, 255, 0), 2)
            err_x = smooth[0] - frame.shape[1] / 2
            err_y = smooth[1] - frame.shape[0] / 2
            print(f"{state.state} err_x={err_x:.0f} err_y={err_y:.0f} "
                  f"area={comp['area']}")
        elif state.state in (TrackState.LOST, TrackState.NO_TARGET):
            last_center = None
            smooth = None
            print(state.state)
        cv2.imshow("frame", frame)
        cv2.imshow("mask", mask)
        if cv2.waitKey(1) & 0xFF == ord("q"):
            break
    cap.release()
    cv2.destroyAllWindows()


if __name__ == "__main__":
    main()
