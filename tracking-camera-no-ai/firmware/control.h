#ifndef CONTROL_H
#define CONTROL_H

#include <stdbool.h>
#include <stdint.h>

/* Контур сачэння: Калман па цэнтроідзе плямы + P-рэгулятар па пеленгу.
 *
 * Чаму Калман, а не EMA: EMA толькі згладжвае і спазняецца на
 * (1-alpha)/alpha кадраў. Тут затрымка захопу і сервы параўнальная з
 * перыядам кадра, таму патрэбная хуткасць плямы і прадказанне, дзе
 * пляма будзе, калі галава даедзе. Калман дае і тое і другое.
 * Чаму без інтэграла: пастаянны перакос - гэта каліброўка цэнтра
 * кадра і механікі, а не памылка контуру; інтэграл пры страце мэты
 * назапашваецца і потым смычэць галаву.
 *
 * Чысты C без рэгістраў: правяраецца хост-тэстамі (tests/test_control.c).
 */

typedef struct {
    float pos;      /* пазіцыя цэнтроіда, пікселі */
    float vel;      /* хуткасць, пікселі/с */
    float p00, p01, p11; /* каварыяцыя (сіметрычная 2x2) */
    bool init;
} KalmanAxis;

typedef struct {
    KalmanAxis x, y;
    int32_t pan_mdeg, tilt_mdeg; /* бягучая мэта сервы ад цэнтра */
    uint32_t last_seen_ms;
    bool have_target;
} TrackControl;

void control_init(TrackControl *c);

/* Адзін кадр са знойдзенай мэтай. cx, cy - цэнтроід у пікселях кадра
 * cam_w x cam_h, now_ms - метка часу кадра, dt_s - перыяд кадра.
 * Вяртае true, калі мэта прынятая і вуглы абноўленыя. */
bool control_update(TrackControl *c, float cx, float cy,
                    uint16_t cam_w, uint16_t cam_h,
                    float fov_x_deg, float dt_s, uint32_t now_ms);

/* Кадр без мэты ці няма кадра: трымаць пазіцыю, пасля LOST_HOLD_MS
 * плаўна вяртацца ў цэнтр. Выклікаць перыядычна. */
void control_no_target(TrackControl *c, uint32_t now_ms);

#endif
