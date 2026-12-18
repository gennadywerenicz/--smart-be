#ifndef PID_TAU_LOGIC_H
#define PID_TAU_LOGIC_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Чыстая логіка падрабязнага раздзела PID/ТАК: без HAL, рэгістраў і глобальных
 * станаў. Адзінкі задае выклікаючы код, але яны абавязаныя быць сагласованы:
 * PV/SP у адной шкале, выхад у сваёй, час у секундах.
 *
 * Абозначення раздзела: tau — пастаянная часе аб'екта, L — чыстая затрымка.
 * Не блытаць з часткай ліцературы, дзе tau абозначае менавіта затрымку.
 */

/* ---------- Формы PID: parallel, ISA/ideal, series/interacting ---------- */

/* Parallel: u = Kp*e + Ki*integral(e dt) + Kd*de/dt. */
typedef struct {
    float kp; /* выхад / адзінка памылкі */
    float ki; /* выхад / (адзінка памылкі * секунда) */
    float kd; /* выхад / (адзінка памылкі / секунда) */
} pid_parallel_t;

/* ISA/ideal: u = Kp*(e + integral(e dt)/Ti + Td*de/dt). Ti/Td у секундах.
 * Ti <= 0 азначае выключаны інтэграл, Td <= 0 — выключенную D-частка. */
typedef struct {
    float kp;
    float ti_s;
    float td_s;
} pid_isa_t;

/* Series/interacting: Kp'*(1 + 1/(Ti'*s))*(1 + Td'*s).
 * Гэта не тая ж запіс з іншымі імёнамі: Ti' і Td' узаімодзействуюць. */
typedef struct {
    float kp;
    float ti_s;
    float td_s;
} pid_series_t;

bool pid_isa_to_parallel(const pid_isa_t *in, pid_parallel_t *out);
bool pid_parallel_to_isa(const pid_parallel_t *in, pid_isa_t *out);
bool pid_series_to_parallel(const pid_series_t *in, pid_parallel_t *out);
/* Зваротны пераход існуе ў вешчественных Ti'/Td' толькі пры Ti >= 4*Td. */
bool pid_parallel_to_series(const pid_parallel_t *in, pid_series_t *out);

/* ---------- Дыскрэтны PID з практычнымі прыёмамі ---------- */

typedef enum {
    PID_AW_BACK_CALCULATION = 0, /* інтэграл цянецца да насышченнаму выхаду */
    PID_AW_CONDITIONAL,          /* не інтэграваць далей у насычэнне */
    PID_AW_CLAMP_ONLY            /* толькі абмежаванне I; слабы варыянт */
} pid_anti_windup_t;

typedef struct {
    pid_parallel_t gains;
    float out_min;
    float out_max;
    float bias;              /* працоўная кропка/feedforward, дадаецца аддзіціўно */
    float setpoint_weight_b; /* P: Kp*(b*SP - PV), звычайна 0..1 */
    float derivative_weight_c;/* D па PV-c*SP: 0=па вымярэнню, 1=па памылцы */
    float derivative_filter_tau_s; /* Tf фільтра D; 0 = без фільтра */
    float tracking_time_s;   /* Tt back-calculation; <=0 -> аўтооценка */
    float integral_min;      /* мяжы I-састаўляюшчей у адзінках выхаду */
    float integral_max;
    float error_deadband;    /* непрерыўная мёртвая зона памылкі, >=0 */
    bool freeze_integral_in_deadband;
    pid_anti_windup_t anti_windup;
} pid_controller_cfg_t;

typedef struct {
    float integral_out;      /* I-састаўляюшчая адразу ў адзінках выхаду */
    float derivative_out;    /* адфільтрованная D-састаўляюшчая выхаду */
    float prev_derivative_input; /* PV - c*SP на прошлам кроку */
    bool ready;
    bool saturated;
    float last_unsaturated;
    float last_output;
} pid_controller_t;

bool pid_controller_init(pid_controller_t *s);
/* Bumpless: падобраць I так, каб пры бягучых SP/PV выхад быў target_out.
 * D пры гэтым скідаецца; выклікаючы код перадае фактычны выхад. */
bool pid_controller_bumpless(pid_controller_t *s,
                             const pid_controller_cfg_t *cfg,
                             float setpoint, float pv, float target_out);
bool pid_controller_step(pid_controller_t *s,
                         const pid_controller_cfg_t *cfg,
                         float setpoint, float pv, float dt_s,
                         float *out);

/* Непрерыўная мёртвая зона: унутры 0, звонку e-sign(e)*deadband.
 * У адрозненне ад жёсткага if, на мяжы няма скачка памылкі. */
float pid_error_deadband(float error, float deadband);

/* Рампа задання: хуткасць у адзінках SP/секунду, асобна ўверх і ўніз. */
typedef struct {
    float value;
    bool ready;
} setpoint_ramp_t;

bool setpoint_ramp_init(setpoint_ramp_t *s, float initial);
bool setpoint_ramp_step(setpoint_ramp_t *s, float target,
                        float rate_up_per_s, float rate_down_per_s,
                        float dt_s, float *out);

/* ---------- Мадэль FOPDT, ідэнтыфікацыя і Smith ---------- */

/* tau*dPV/dt + PV = ambient + K*u(t-L). Затрымка — кальцавы буфер уваходу. */
#define FOPDT_MAX_DELAY_STEPS 512U
typedef struct {
    float ambient;
    float gain;       /* K: адзінка PV / адзінка выхаду */
    float tau_s;
    float pv;
    float delay_buf[FOPDT_MAX_DELAY_STEPS];
    size_t delay_steps;
    size_t head;
    bool ready;
} fopdt_delay_model_t;

bool fopdt_delay_init(fopdt_delay_model_t *m, float ambient, float gain,
                      float tau_s, size_t delay_steps,
                      float initial_pv, float initial_output);
bool fopdt_delay_step(fopdt_delay_model_t *m, float output, float dt_s,
                      float *pv_out);

/* Smith: хуткая мадэль без L і тая ж мадэль, задзержанная па выхаду.
 * Парадак: predict па замеру -> PID -> update фактычным выхадам. */
typedef struct {
    float ambient;
    float gain;
    float tau_s;
    float model_fast;
    float delay_buf[FOPDT_MAX_DELAY_STEPS];
    size_t delay_steps;
    size_t head;
    float model_delayed;
    bool ready;
} smith_predictor_t;

bool smith_predictor_init(smith_predictor_t *s, float ambient, float gain,
                          float tau_s, size_t delay_steps, float initial_pv);
bool smith_predictor_predict(const smith_predictor_t *s, float measured_pv,
                             float *predicted_pv);
bool smith_predictor_update(smith_predictor_t *s, float output, float dt_s);
/* Разыходжанне задзержанной мадэлі і замеру: кантроль, што Smith не хлусіць. */
bool smith_predictor_model_error(const smith_predictor_t *s,
                                 float measured_pv, float *error);

/* Ацэнка FOPDT па лозе step-тэсту. Час монотонно, секунды.
 * baseline/final задае выклікаючы код па ўсталяваным участкам;
 * функцыя не выдумывае фінал, калі аб'ект яго не дасягнуў. */
typedef struct {
    float t_s;
    float pv;
} step_sample_t;

typedef struct {
    float gain;
    float tau_s;
    float dead_time_s;
    float response_start_s;
    float t63_s;
    bool uncertain;
} fopdt_estimate_t;

bool fopdt_estimate_step(const step_sample_t *samples, size_t count,
                         float step_time_s, float du,
                         float baseline, float final_value,
                         float noise_band, fopdt_estimate_t *out);

/* ---------- Feedforward, gain scheduling, каскад ---------- */

/* Статычны feedforward працоўнай кропкі: u=(SP-ambient)/K. */
bool feedforward_static(float setpoint, float ambient, float gain,
                        float out_min, float out_max, float *out);

/* Дзінамічны feedforward lead-lag па вымеранаму ўзбурэнню:
 * Uff(s)/D(s) = Kff*(Tlead*s+1)/(Tlag*s+1), дыскрэтызацыя Tustin. */
typedef struct {
    float gain;
    float lead_tau_s;
    float lag_tau_s;
    float out_min;
    float out_max;
} feedforward_leadlag_cfg_t;

typedef struct {
    float prev_disturbance;
    float output;
    bool ready;
} feedforward_leadlag_t;

bool feedforward_leadlag_init(feedforward_leadlag_t *s);
bool feedforward_leadlag_step(feedforward_leadlag_t *s,
                              const feedforward_leadlag_cfg_t *cfg,
                              float disturbance, float dt_s, float *out);

/* Gain scheduling: табліца па працоўнай кропцы, лінейная інтэрпаляцыя.
 * Кропкі x страга вазрастаюць; за краямі — крайні набор, без экстраполяцыі. */
typedef struct {
    float x;
    pid_parallel_t gains;
} gain_schedule_point_t;

bool gain_schedule_lookup(const gain_schedule_point_t *points, size_t count,
                          float x, pid_parallel_t *out);

/* Каскад: знешні PID выдае заданне ўнутранаму, унутраны — выхад.
 * Заданне ўнутранага абмяжоўваецца; пры насычэнні ўнутранага знешні
 * інтэграл не накручываецца далей у тую ж бок. Гэта абарона ад windup
 * знешняга контура, а не замена anti-windup кожнага PID. */
typedef struct {
    pid_controller_cfg_t outer_cfg;
    pid_controller_cfg_t inner_cfg;
    float inner_setpoint_min;
    float inner_setpoint_max;
} cascade_cfg_t;

typedef struct {
    pid_controller_t outer;
    pid_controller_t inner;
    float inner_setpoint;
    bool inner_saturated;
} cascade_t;

bool cascade_init(cascade_t *s);
bool cascade_step(cascade_t *s, const cascade_cfg_t *cfg,
                  float outer_setpoint, float outer_pv, float inner_pv,
                  float dt_s, float *out);

/* Split-range: адзін знаковы сігнал -> два выхаду з мёртвай зоной.
 * Дадатны сігнал — канал A, адмоўны — канал B. Функцыя толькі
 * раскладывае сігнал; узаемная блакіроўка/выдзержка — пласт дадатка. */
bool split_range_map(float signal, float deadband, float out_max,
                     float *channel_a, float *channel_b);

/* ---------- Фільтры вымярэння і аўтонастройка ---------- */

bool median_filter_3(float a, float b, float c, float *out);
bool median_filter_5(const float v[5], float *out);

/* Скалярны Kalman случайнага блуждання. Q/R — дзісперсіі на крок/замер.
 * Для стану са хуткасцю патрэбны іншы фільтр; тут чэсна толькі PV. */
typedef struct {
    float value;
    float covariance;
    bool ready;
} kalman_scalar_t;

bool kalman_scalar_init(kalman_scalar_t *s);
bool kalman_scalar_step(kalman_scalar_t *s, float measurement,
                        float process_variance_q,
                        float measurement_variance_r, float *out);

typedef enum {
    AUTOTUNE_RULE_ZIEGLER_NICHOLS = 0, /* агрэсіўны */
    AUTOTUNE_RULE_TYREUS_LUYBEN,       /* мягче для цеплавых аб'ектаў */
    AUTOTUNE_RULE_SIMC_FOPDT           /* PI па мадэлі FOPDT */
} autotune_rule_t;

/* Рэлейны опыт: d — палова размаха рэле, a — амплітуда PV, Tu — перыяд.
 * Гістэрэзіс рэле ў формулу Ku наўпрост не ўваходзіць, але іскажае опыт:
 * амплітуда павінна быць заўважна болей гістэрэзісу і шуму. */
bool autotune_relay_gains(float relay_half_amplitude_d,
                          float pv_amplitude_a, float period_tu_s,
                          autotune_rule_t rule, pid_parallel_t *out,
                          float *ku_out);
/* SIMC PI: Kp=(1/K)*tau/(lambda+L), Ti=min(tau,4*(lambda+L)).
 * lambda_s <= 0 азначае lambda=L; пры L=0 патрэбны відавочны lambda > 0. */
bool autotune_simc_pi(float plant_gain_k, float tau_s, float dead_time_l_s,
                      float lambda_s, pid_parallel_t *out);

/* ---------- Устойчывосць і дыягностыка лога ---------- */

typedef struct {
    float gain_crossover_rad_s;  /* |L(jw)|=1 */
    float phase_margin_deg;      /* 180 + phase на gain crossover */
    float phase_crossover_rad_s; /* phase=-180 градусаў */
    float gain_margin_db;        /* -20log10|L| на phase crossover */
    bool have_gain_crossover;
    bool have_phase_crossover;
} stability_margins_t;

/* Запасы разомкнутага контура ISA PID + FOPDT. D-фільтр: Td/(1+Td*s/N).
 * Setpoint weighting на запасы не ўліяе і тут не ўлічваецца. */
bool stability_margins_fopdt_pid(float plant_gain_k, float tau_s,
                                 float dead_time_l_s,
                                 const pid_isa_t *pid,
                                 float derivative_filter_n,
                                 stability_margins_t *out);

typedef struct {
    float iae;              /* integral |e| dt */
    float ise;              /* integral e^2 dt */
    float max_abs_error;
    float overshoot;        /* у адзінках PV, знак па напрамку скачка */
    float settling_time_s;  /* ад першага адшчёта; -1, калі не ўстановілся */
    float saturation_fraction; /* доля адшчётаў на межах выхаду */
    size_t error_zero_crossings;
} log_metrics_t;

/* Метрыкі пераходнага працэса. tolerance — паласа ўстаноўлення вакол SP.
 * step_direction: +1 рост да заданню, -1 сніженне; 0 — overshoot не лічыць. */
bool log_metrics_compute(const step_sample_t *samples, size_t count,
                         float setpoint, float tolerance,
                         const float *outputs, float out_min, float out_max,
                         int step_direction, log_metrics_t *out);

#endif
