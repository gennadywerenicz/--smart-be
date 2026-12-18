# Усе налады фінальнай версіі ў адным месцы.
# Вуглы ў градусах, час у секундах, дыстанцыі ў метрах.

# Camera Module 3 NoIR стандартная: уваход дэтэктара 1280 па шырыні,
# інакш арматура 12 мм на 5 м менш за два пікселі.
CAM_WIDTH = 1280
CAM_HEIGHT = 720
CAM_FOV_X_DEG = 66.0   # удакладніць каліброўкай канкрэтнай камеры
CAM_FOV_Y_DEG = 41.0

# Каліброўка плямы прамяня ў пікселях на дзвюх дыстанцыях (паралакс).
# Значэнні ніжэй заглушкі цэнтра; запоўніць на стэндзе 2 м і 5 м.
BEAM_SPOT_PX_NEAR = (640.0, 360.0)
BEAM_SPOT_PX_FAR = (640.0, 360.0)
DIST_NEAR_M = 2.0
DIST_FAR_M = 8.0

SERVO_X_LIMIT_DEG = 40.0
SERVO_Y_LIMIT_DEG = 15.0
BEAM_Y_MAX_DEG = 2.0    # прамень не вышэй за гарызонт дарогі

PIPELINE_LATENCY_S = 0.09  # мераецца на стэндзе, не ўгадваецца
TRACK_LOST_S = 0.25
STALE_FRAME_S = 0.20
CORRIDOR_HALF_DEG = 12.0

# Дэтэктар: вагі навучанай мадэлі, пакуль адсутнічаюць.
MODEL_PATH = "models/headlight.pt"
MODEL_CONF = 0.45
TARGET_LABELS = ("armatura", "luke", "yama", "stolb", "chelovek")
# Грубая зона дыстанцыі па вышыні рамкі: толькі зона з
# нявызначанасцю для выбару мэты, не дальнамер і не абяцанне.
DIST_ZONE_BY_BBOX_H = ((0.30, 2.5), (0.15, 4.0), (0.07, 6.0), (0.0, 9.0))

UART_PORT = "/dev/serial0"
UART_BAUD = 115200
COMMAND_HZ = 25.0       # heartbeat і каманды G474, watchdog 300 мс
