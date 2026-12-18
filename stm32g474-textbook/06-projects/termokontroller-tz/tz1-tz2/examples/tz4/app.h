#ifndef TZ4_APP_H
#define TZ4_APP_H
#include <stdbool.h>
#include <stdint.h>
#include "../thermo_logic.h" /* датчыкі ТЗ-3 і рампа вентылятара ТЗ-2 */
#include "pid.h"

/* App-пласт ТЗ-4: связывае sensors (tz3_step), pid і fan (tz2_ramp_step).
   Рэжым кіравання і дыягностыка — розныя палі: forced не хавае FAULT,
   degraded і disagreement, а абарона па максімуму не адменяецца forced. */

typedef enum {
    APP_MODE_AUTO = 0,
    APP_MODE_FORCED,
    APP_MODE_PROTECTIVE
} app_mode_t;

typedef struct {
    pid_cfg_t pid;
    tz2_cfg_t fan;
    int16_t hard_max_x10;        /* PV не ніжэй: ахоўныя 100% */
    uint16_t forced_permille;    /* мэта ручнога тэсту */
    uint32_t forced_duration_ms; /* forced сам заканчваецца па часе */
    uint32_t debounce_ms;
    bool button_active_high;
} app_cfg_t;

typedef struct {
    pid_t pid;
    tz2_t fan;
    bool forced_active;
    uint32_t forced_until_ms;
    bool button_stable_pressed;
    bool button_candidate_pressed;
    uint32_t button_candidate_since_ms;
    bool button_seen;
} app_t;

typedef struct {
    app_mode_t mode;
    uint16_t target_permille; /* мэта да рампы вентылятара */
    uint16_t duty_permille;   /* фактычны выхад пасля рампы */
    bool fault;               /* хоць б адзін датчык у FAULT */
    bool fault_both;
    bool degraded;
    bool disagreement;
    bool protective;          /* абарона актыўная ў гэтым цыкле */
    bool forced_active;       /* ручны тэст актыўны, нават калі абарона вышэй */
    bool pid_dt_error;
} app_out_t;

void app_init(app_t *s);
/* Кнопка: ISR толькі кладзёт падзея/узровень з пазнакай часе ў чарга.
   Сюды галоўны цыкл перадае бягучы ўзровень; debounce і пераключэнне
   forced выконваюцца тут, па-за ISR. Вяртае true на прынятае націсканне. */
bool app_button_poll(app_t *s, const app_cfg_t *cfg, bool raw_high,
                     uint32_t now_ms);
/* Адзін цыкл дадатка. sensors — вынік tz3_step гэтага ж цыкла. */
bool app_step(app_t *s, const app_cfg_t *cfg, const tz3_out_t *sensors,
              uint32_t now_ms, uint32_t dt_ms, app_out_t *out);
#endif
