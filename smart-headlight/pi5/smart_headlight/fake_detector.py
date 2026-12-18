"""Фэйкавы дэтэктар для тэстаў і сімуляцыі без камеры і мадэлі.
Сапраўдны дэтэктар абавязаны вяртаць тыя ж Detection з меткай часу кадра
і сумленным статусам канала; пусты спіс пры адмове камеры забаронены -
адмова павінна быць асобным станам у выклікаючым кодзе."""
import math

from .control import Detection


def moving_target(t, speed_m_s=5.5, lateral_m=0.6, start_z_m=12.0):
    """Перашкода з бакавым зрушэннем, ровар набліжаецца."""
    z = start_z_m - speed_m_s * t
    if z < 1.0:
        return []
    bearing = math.degrees(math.atan2(lateral_m, z))
    return [Detection(track_id=1, label="armatura",
                      bearing_x_deg=bearing, bearing_y_deg=-3.0,
                      dist_zone_m=z, t_frame=t)]
