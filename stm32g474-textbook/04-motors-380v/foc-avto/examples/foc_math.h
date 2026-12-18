#ifndef FOC_MATH_H
#define FOC_MATH_H

#include <stdbool.h>

/*
 * Чыстая матэматыка FOC без HAL, ADC і таймераў.
 * Саглашення: амплітудны маштаб Clarke, токі/напружання — амплітуды
 * фаз, theta — электрычны вугал восі d адносна alpha, радзіаны.
 */

typedef struct {
    float alpha;
    float beta;
} foc_ab_t;

typedef struct {
    float d;
    float q;
} foc_dq_t;

typedef struct {
    float kp;
    float ki;       /* 1/з: інтэграл умножаецца на dt унутры кроку */
    float integral; /* У, уклад інцегратора ў выхад */
} foc_pi_t;

typedef struct {
    foc_pi_t pi_d;
    foc_pi_t pi_q;
    float rs_ohm;
    float ld_h;
    float lq_h;
    float psi_f_wb; /* паток магнітаў PMSM, Вб */
} foc_current_loop_t;

/* Clarke: Ia+Ib+Ic=0, Ic аднаўляецца выклікаючым кодам. */
foc_ab_t foc_clarke(float ia, float ib);
/* Park пры theta восі d. */
foc_dq_t foc_park(foc_ab_t ab, float theta_rad);
/* Зваротны Park: Vd/Vq -> Valpha/Vbeta. */
foc_ab_t foc_inv_park(foc_dq_t dq, float theta_rad);

/* Абмежаваць вектар напружання; true, калі было масштабірованне. */
bool foc_limit_voltage_vector(foc_dq_t *v, float vmax);
/* Абмежаваць заданне току кругам Imax; true, калі резалі. */
bool foc_limit_current_ref(foc_dq_t *i_ref, float imax);

/*
 * SVPWM праз min-max injection. Уваход спачатку абмяжоўваецца
 * Vdc/sqrt(3). duty[3] у дыяпазоне 0..1. false пры Vdc<=0.
 */
bool foc_svpwm_duty(foc_ab_t v_ab, float vdc, float duty[3]);

/* Стартавая налада PI па паласе wb, рад/з. */
void foc_pi_tune(foc_current_loop_t *loop, float bandwidth_rad_s);

/*
 * Адзін крок токовага контура PMSM.
 * omega_e — электрычная хуткасць, рад/з, не абароты/хв.
 * Вяртае Vd/Vq пасля векторнага ліміту; інцеграторы адкатываюцца
 * back-calculation да фактычна выданнаму напружанню.
 */
foc_dq_t foc_current_step(foc_current_loop_t *loop,
                          foc_dq_t i_ref,
                          foc_dq_t i_meas,
                          float omega_e_rad_s,
                          float vdc,
                          float dt_s);

/* Ацэнкі для аўтаідэнтыфікацыі: чыстыя формулы, вымярэнне звонку. */
/* Rs лініі па нахілу V(I) паміж двума кропкамі; NaN пры вырождзенні. */
float foc_estimate_rs_line(float v1, float i1, float v2, float i2);
/* L па імпульсу з папраўкой на Rs*Iavg; NaN пры dI каля нуля. */
float foc_estimate_inductance(float v_applied, float rs_ohm,
                              float i_avg, float dt_s, float di);
/* Паток PMSM па фазной амплітудзе BEMF і электрычнай хуткасці. */
float foc_estimate_flux(float v_phase_peak, float omega_e_rad_s);

#endif
