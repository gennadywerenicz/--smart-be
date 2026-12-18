#ifndef TZ10_PID_ADVANCED_H
#define TZ10_PID_ADVANCED_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* ТЗ-10: прасунутыя прыёмы паверх PID, чыстая логіка без HAL.
   Тэмпература ў градусах float толькі ўнутры мадэлі/ацэнкі; на межах
   праекта застаюцца x10 і праміле. Усе каэфіцыенты — навучальныя параметры
   мадэлі, не вымераны аб'ект пальзовацеля. */

/* Мадэль першага парадку з ambient offset:
     tau*dT/dt + T = ambient + K*u
   Без ambient мадэль хлусіць на працоўнай кропцы: пры u=0 прадказвае 0 C
   замест тэмпературы окружаюшчей асяроддзя. */
typedef struct {
    float ambient_deg;
    float gain_deg_per_permille; /* K */
    float tau_s;
    float temp_deg;
} fopdt_model_t;

bool fopdt_model_init(fopdt_model_t *m, float ambient_deg,
                      float gain_deg_per_permille, float tau_s,
                      float initial_deg);
bool fopdt_model_step(fopdt_model_t *m, float output_permille, float dt_s);

/* Feedforward па заданню: u_ff = (SP-ambient)/K.
   Ітог: u = clamp(u_ff + u_pid_correction). PID пры гэтым наладжваецца
   як корректор вакол працоўнай кропкі. Умножаць гатовы PID на 0,2 без
   перашчёта Kp/Ki/Kd, anti-windup і bias нельга: гэта проста іншыя,
   у 5 раз меншыя каэфіцыенты і іншая дынаміка. */
bool feedforward_permille(float setpoint_deg, float ambient_deg,
                          float gain_deg_per_permille,
                          float out_min, float out_max, float *out);

/* Smith predictor: хуткая мадэль без затрымкі мінус тая ж мадэль,
   задзержанная кальцавым буферам на delay_steps крокаў.
     predicted = measured + (model_fast - model_delayed)
   Буфер пры ініцыялізацыі заполняецца пачатковай тэмпературай, інакш
   першыя крокі даюць ілжывы скачок прадказання. Парадак кроку:
   1) predicted па бягучаму замеру; 2) PID лічыць u;
   3) smith_update(u,dt) рухае мадэль і буфер. */
#define SMITH_MAX_DELAY_STEPS 256U
typedef struct {
    fopdt_model_t model;
    float delay_buf[SMITH_MAX_DELAY_STEPS];
    size_t delay_steps;
    size_t head;
    float delayed_deg;
    bool ready;
} smith_t;

bool smith_init(smith_t *s, float ambient_deg, float gain_deg_per_permille,
                float tau_s, size_t delay_steps, float initial_deg);
bool smith_predict(const smith_t *s, float measured_deg, float *predicted_deg);
bool smith_update(smith_t *s, float output_permille, float dt_s);

/* Kalman [тэмпература, хуткасць], замер толькі тэмпературы.
   Размернасці: P00/R/Q_temp — град^2; P11/Q_rate — (град/з)^2;
   P01 — град^2/з. Q — каварыяцыя шуму працэса за адзін крок пры дадзеным dt,
   не ўніверсальная канстанта: пры змене dt Q перашчытываюць.
   Ініцыялізацыя першым дакладным замерам: T=z, хуткасць=0. */
typedef struct {
    float temp_deg;
    float rate_deg_s;
    float p00, p01, p11;
    float q_temp; /* град^2 на крок */
    float q_rate; /* (град/з)^2 на крок */
    float r;      /* град^2 */
    bool ready;
} kalman_temp_t;

bool kalman_temp_init(kalman_temp_t *k, float q_temp, float q_rate, float r);
bool kalman_temp_step(kalman_temp_t *k, float measured_deg, float dt_s);
#endif
