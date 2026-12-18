#ifndef PRIEMY_LOGIC_H
#define PRIEMY_LOGIC_H
#include <stdbool.h>
#include <stdint.h>
/* Чыстыя прыёмы з ТЗ-1..6. Адзінкі задае выклікаючы код. */
typedef struct { int32_t x, y; } priemy_point_t;
/* Кусочно-лінейная інтэрпаляцыя, x страга вазрастае, без экстраполяцыі. */
bool interp_i32(int32_t x, const priemy_point_t *p, uint32_t n, int32_t *out);
/* EMA y += (x-y)/K, стан x16 (Q4), рэшта не губляецца. */
typedef struct { bool ready; int32_t y_x16; } ema_q4_t;
bool ema_q4_step(ema_q4_t *s, int32_t x, uint16_t k, int32_t *out);
/* Сярэдняе пачкі кодаў АЛП, count 1..256. */
bool oversample_mean_u16(const uint16_t *v, uint32_t count, uint32_t *out);
/* Гістэрэзіс: on пры >= on_at, off пры <= off_at (on_at > off_at). */
bool hyst_step(bool state, int32_t value, int32_t on_at, int32_t off_at);
/* Лічыльнік FAULT: уваход па bad_needed дрэнным, выхад па good_needed добрым. */
typedef struct { bool fault; uint8_t bad, good; } fault_counter_t;
bool fault_counter_step(fault_counter_t *s, bool sample_ok,
                        uint8_t bad_needed, uint8_t good_needed);
/* Лінейная рампа: хуткасць у адзінках выхаду ў секунду. */
int32_t slew_step(int32_t current, int32_t target,
                  uint32_t rate_per_s, uint32_t dt_ms);
/* PID у цэлых: каэфіцыенты x1000, dt_ms відавочны, anti-windup умоўны. */
typedef struct {
    int32_t kp_x1000, ki_x1000, kd_x1000;
    int32_t out_min, out_max;
} pid_cfg_t;
typedef struct { int64_t integral; int32_t prev_meas; bool ready; } pid_t;
int32_t pid_step(pid_t *s, const pid_cfg_t *cfg,
                 int32_t setpoint, int32_t meas, uint32_t dt_ms);
/* Debounce: устойчывы стан needed апытанняў запар = падзея. */
typedef struct { bool stable, candidate; uint8_t count; } debounce_t;
bool debounce_step(debounce_t *s, bool raw, uint8_t needed, bool *pressed_edge);
#endif
