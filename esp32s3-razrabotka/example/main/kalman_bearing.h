#pragma once

#include <stdbool.h>

/* Калман па пеленгу, а не выдуманая пазіцыя 3D.
 * Стан кожнай восі: [вугал мэты адносна камеры, град;
 * вуглавая хуткасць мэты, град/с]. Гіраскоп дае вуглавую хуткасць
 * падставы: камера павярнулася на +w*dt, пеленг мэты ў кадры
 * паменшыўся на w*dt. Дыстанцыя сюды не ўваходзіць: яе дае дальнамер,
 * а не плошча плямы. */

typedef struct {
    float angle_deg;
    float rate_deg_s;
    float p[2][2]; /* каварыяцыя, сувязі вугал-хуткасць захоўваюцца */
    bool initialized;
} kalman_axis_t;

typedef struct {
    kalman_axis_t pan;
    kalman_axis_t tilt;
    float process_noise;     /* рост нявызначанасці хуткасці */
    float measurement_noise; /* шум пеленга з камеры, град^2 */
} kalman_bearing_t;

void kalman_bearing_init(kalman_bearing_t *k, float process_noise,
                         float measurement_noise);
/* gyro_*_deg_s: хуткасць павароту падставы, знак па мантажы IMU. */
void kalman_bearing_predict(kalman_bearing_t *k, float dt_s,
                            float gyro_pan_deg_s, float gyro_tilt_deg_s);
void kalman_bearing_update(kalman_bearing_t *k, float pan_deg, float tilt_deg);
