#include "app.h"
#include <stddef.h>

void app_init(app_t *s)
{
    if (!s) return;
    *s = (app_t){0};
    pid_init(&s->pid);
}

bool app_button_poll(app_t *s, const app_cfg_t *cfg, bool raw_high,
                     uint32_t now_ms)
{
    if (!s || !cfg) return false;
    bool pressed = cfg->button_active_high ? raw_high : !raw_high;
    if (!s->button_seen) {
        s->button_seen = true;
        s->button_candidate_pressed = pressed;
        s->button_candidate_since_ms = now_ms;
        s->button_stable_pressed = pressed;
        return false;
    }
    if (pressed != s->button_candidate_pressed) {
        s->button_candidate_pressed = pressed;
        s->button_candidate_since_ms = now_ms;
        return false;
    }
    if (pressed == s->button_stable_pressed) return false;
    /* Параўнанне праз разносць корректно пры перапаўненні uint32_t часе. */
    if ((uint32_t)(now_ms - s->button_candidate_since_ms) < cfg->debounce_ms)
        return false;
    s->button_stable_pressed = pressed;
    if (!pressed) return false; /* дзеянне толькі па ўстойчываму націсканню */

    s->forced_active = !s->forced_active;
    s->forced_until_ms = now_ms + cfg->forced_duration_ms;
    return true;
}

bool app_step(app_t *s, const app_cfg_t *cfg, const tz3_out_t *sensors,
              uint32_t now_ms, uint32_t dt_ms, app_out_t *out)
{
    if (!out) return false;
    *out = (app_out_t){0};
    if (!s || !cfg || !sensors) {
        out->mode = APP_MODE_PROTECTIVE;
        out->target_permille = 1000;
        out->duty_permille = 1000;
        out->protective = true;
        return false;
    }

    if (s->forced_active &&
        (int32_t)(now_ms - s->forced_until_ms) >= 0)
        s->forced_active = false;

    /* Дыягностыка капіруецца заўсёды, незавісімо ад рэжыму: стан
       forced/protective не павінна хаваць FAULT і дзеградацыю. */
    out->fault = sensors->sensor_fault[0] || sensors->sensor_fault[1];
    out->fault_both = sensors->fault_both;
    out->degraded = sensors->degraded;
    out->disagreement = sensors->disagreement;
    out->forced_active = s->forced_active;

    bool hard_max = sensors->control_valid &&
                    sensors->control_temp_x10 >= cfg->hard_max_x10;
    out->protective = sensors->protective_100 || !sensors->control_valid ||
                      hard_max;

    if (out->protective) {
        /* Абарона па максімуму/адсутствію датчыка галоўнае forced: ручны тэст
           на 20% не можа ўтрымаць вентылятар нізкім пры гарачай кропцы. */
        out->mode = APP_MODE_PROTECTIVE;
        out->target_permille = 1000;
        if (sensors->control_valid)
            pid_track_output(&s->pid, &cfg->pid, sensors->control_temp_x10,
                             1000, dt_ms);
    } else if (s->forced_active) {
        out->mode = APP_MODE_FORCED;
        out->target_permille = cfg->forced_permille > 1000
                                   ? 1000
                                   : cfg->forced_permille;
        /* Bumpless: PID следзіць за фактычнай мэтай forced, інтэграл не
           прадолжае круціцца па старой памылцы. */
        pid_track_output(&s->pid, &cfg->pid, sensors->control_temp_x10,
                         out->target_permille, dt_ms);
    } else {
        pid_out_t pid_out;
        out->mode = APP_MODE_AUTO;
        if (pid_step(&s->pid, &cfg->pid, sensors->control_temp_x10, dt_ms,
                     &pid_out)) {
            out->target_permille = pid_out.output_permille;
        } else {
            out->pid_dt_error = pid_out.dt_error;
            out->target_permille = pid_out.output_permille;
        }
    }

    /* Fan-пласт ТЗ-2: звычайная мэта ідзе лінейнай рампай, protective — па
       аварыйнай хуткасці ці адразу, як зададзена ў канфігу вентылятара. */
    out->duty_permille = tz2_ramp_step(&s->fan, &cfg->fan,
                                       out->target_permille,
                                       out->protective, dt_ms);
    return true;
}
