#include "pid.h"
#include <stddef.h>

static int64_t round_div_i64(int64_t num, int64_t den)
{
    /* den > 0. Акругленне да бліжэйшаму, палова ад нуля; прыведзення тыпаў
       робяцца да ўмноження выклікаючым кодам праз int64_t. */
    return num >= 0 ? (num + den / 2) / den : -((-num + den / 2) / den);
}

static int64_t clamp_i64(int64_t v, int64_t lo, int64_t hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static bool cfg_ok(const pid_cfg_t *cfg)
{
    return cfg && (cfg->direction == PID_COOLING ||
                   cfg->direction == PID_HEATING) &&
           cfg->out_min_permille <= cfg->out_max_permille &&
           cfg->out_max_permille <= 1000 && cfg->d_alpha_q15 <= 32768 &&
           cfg->aw_gain_q15 <= 32768 && cfg->max_dt_ms > 0;
}

void pid_init(pid_t *s)
{
    if (s) *s = (pid_t){0};
}

/* P і D пры бягучым PV. Інтэграл сюды не ўваходзіць: яго лічыць крок/tracking. */
static void pid_pd(const pid_t *s, const pid_cfg_t *cfg, int16_t pv_x10,
                   uint32_t dt_ms, int64_t *p_milli, int64_t *d_milli,
                   int64_t *d_filt_next)
{
    int64_t sign = (int64_t)cfg->direction;
    int64_t error_x10 = sign * ((int64_t)pv_x10 - cfg->setpoint_x10);
    /* kp_x1000 — тысячныя праміле на градус, error_x10 — дзесятыя градуса:
       P[тысячныя праміле] = kp_x1000 * error_x10 / 10. */
    *p_milli = round_div_i64((int64_t)cfg->kp_x1000 * error_x10, 10);

    int64_t d_filt = s->ready ? s->d_filt_milli_deg_per_s : 0;
    if (s->ready && dt_ms > 0) {
        /* dPV/dt у тысячных градуса/з:
           (delta_x10/10 град) / (dt_ms/1000 с) * 1000
           = delta_x10 * 100000 / dt_ms. */
        int64_t d_raw = round_div_i64(
            ((int64_t)pv_x10 - s->prev_pv_x10) * 100000, (int64_t)dt_ms);
        int64_t alpha = cfg->d_alpha_q15;
        d_filt += round_div_i64((d_raw - d_filt) * alpha, 32768);
    }
    *d_filt_next = d_filt;
    /* kd_x1000 — тысячныя праміле на (градус/з), d_filt — тысячныя град/з:
       D[тысячныя праміле] = sign * kd_x1000 * d_filt / 1000.
       Для ахалоджвання рост PV дадае выхад, для нагрэву ўбаўляе. */
    *d_milli = round_div_i64(sign * (int64_t)cfg->kd_x1000 * d_filt, 1000);
}

bool pid_step(pid_t *s, const pid_cfg_t *cfg, int16_t pv_x10,
              uint32_t dt_ms, pid_out_t *out)
{
    if (!out) return false;
    *out = (pid_out_t){0};
    if (!s || !cfg_ok(cfg)) return false;
    if (dt_ms == 0 || dt_ms > cfg->max_dt_ms) {
        out->dt_error = true;
        out->output_permille = s->output_permille;
        return false; /* недастоверны dt не інтэгруем і D не лічым */
    }

    int64_t sign = (int64_t)cfg->direction;
    int64_t error_x10 = sign * ((int64_t)pv_x10 - cfg->setpoint_x10);
    int64_t p_milli, d_milli, d_filt_next;
    pid_pd(s, cfg, pv_x10, dt_ms, &p_milli, &d_milli, &d_filt_next);

    /* Прырашченне інтэграла за крок:
       ki_x1000[тысячныя праміле/(град*з)] * error_x10/10[град]
       * dt_ms/1000[з] = ki_x1000 * error_x10 * dt_ms / 10000
       у тысячных праміле. dt тут обязацелен: без яго Ki залежыць ад
       частаты выкліку, а не ад часе. */
    int64_t i_delta = round_div_i64(
        (int64_t)cfg->ki_x1000 * error_x10 * (int64_t)dt_ms, 10000);
    int64_t integral = s->integral_milli_permille + i_delta;
    int64_t bias_milli = (int64_t)cfg->output_bias_permille * 1000;
    int64_t lo_milli = (int64_t)cfg->out_min_permille * 1000;
    int64_t hi_milli = (int64_t)cfg->out_max_permille * 1000;
    int64_t unsat = bias_milli + p_milli + integral + d_milli;
    int64_t sat = clamp_i64(unsat, lo_milli, hi_milli);

    if ((cfg->anti_windup == PID_AW_CONDITIONAL ||
         cfg->anti_windup == PID_AW_BOTH) &&
        unsat != sat &&
        ((unsat > hi_milli && i_delta > 0) ||
         (unsat < lo_milli && i_delta < 0))) {
        /* Умоўнае інтэграванне: памылка толкае яшчэ глубже за межа —
           гэта прырашченне не прымаем. Інтэграл у зваротную бок дазволены. */
        integral = s->integral_milli_permille;
        unsat = bias_milli + p_milli + integral + d_milli;
        sat = clamp_i64(unsat, lo_milli, hi_milli);
    }
    if (cfg->anti_windup == PID_AW_BACK_CALCULATION ||
        cfg->anti_windup == PID_AW_BOTH) {
        /* Back-calculation: інтэграл цянецца да значэнню, пры якім
           ненасышченны выхад роўны фактычнаму насышченнаму. */
        integral += round_div_i64((sat - unsat) * cfg->aw_gain_q15, 32768);
        unsat = bias_milli + p_milli + integral + d_milli;
        sat = clamp_i64(unsat, lo_milli, hi_milli);
    }
    /* Жёсткі межа інтэграла як апошняя страхоўка ад перапаўнення і
       доўгага выхаду з насычэння. */
    integral = clamp_i64(integral, lo_milli - bias_milli - p_milli - d_milli,
                         hi_milli - bias_milli - p_milli - d_milli);
    unsat = bias_milli + p_milli + integral + d_milli;
    sat = clamp_i64(unsat, lo_milli, hi_milli);

    s->integral_milli_permille = integral;
    s->d_filt_milli_deg_per_s = d_filt_next;
    s->prev_pv_x10 = pv_x10;
    s->ready = true;
    s->output_permille = (uint16_t)round_div_i64(sat, 1000);

    out->output_permille = s->output_permille;
    out->p_milli_permille = (int32_t)p_milli;
    out->i_milli_permille = (int32_t)integral;
    out->d_milli_permille = (int32_t)d_milli;
    out->saturated = unsat != sat;
    return true;
}

bool pid_track_output(pid_t *s, const pid_cfg_t *cfg, int16_t pv_x10,
                      uint16_t actual_output_permille, uint32_t dt_ms)
{
    if (!s || !cfg_ok(cfg) || dt_ms == 0 || dt_ms > cfg->max_dt_ms)
        return false;
    int64_t p_milli, d_milli, d_filt_next;
    pid_pd(s, cfg, pv_x10, dt_ms, &p_milli, &d_milli, &d_filt_next);
    int64_t actual_milli =
        clamp_i64((int64_t)actual_output_permille * 1000,
                  (int64_t)cfg->out_min_permille * 1000,
                  (int64_t)cfg->out_max_permille * 1000);
    /* Інтэграл выбіраецца з роўнасці actual = bias + P + I + D. */
    s->integral_milli_permille = actual_milli -
                                 (int64_t)cfg->output_bias_permille * 1000 -
                                 p_milli - d_milli;
    s->d_filt_milli_deg_per_s = d_filt_next;
    s->prev_pv_x10 = pv_x10;
    s->ready = true;
    s->output_permille = (uint16_t)round_div_i64(actual_milli, 1000);
    return true;
}
