#ifndef TZ10_AUTOTUNE_H
#define TZ10_AUTOTUNE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* ТЗ-10: рэлейная аўтонастройка і ацэнка FOPDT, чыстая логіка без HAL.
   Тэмпература — дзесятыя градуса, выхад — праміле 0..1000.
   Autotune намеренно гайдае аб'ект: выклікаючы пласт абавязаны да старту
   праверыць FAULT датчыкаў, ручны рэжым, ліміты працэса і даць чалавеку
   адмену. Гэтая логіка сама спыняецца па тэмпературы, часе,
   ліку цыклаў і нестабільнасці перыяду. */

typedef enum {
    AUTOTUNE_IDLE = 0,
    AUTOTUNE_RUNNING,
    AUTOTUNE_DONE,
    AUTOTUNE_ABORTED_LIMIT,
    AUTOTUNE_ABORTED_TIMEOUT,
    AUTOTUNE_ABORTED_UNSTABLE,
    AUTOTUNE_CANCELLED
} autotune_state_t;

typedef struct {
    int16_t setpoint_x10;
    int16_t hysteresis_x10;     /* > шуму, інакш рэле дребезжыт */
    uint16_t output_high;       /* праміле */
    uint16_t output_low;
    int16_t temp_min_x10;       /* жёсткія мяжы опыта */
    int16_t temp_max_x10;
    uint32_t max_duration_ms;
    uint8_t required_cycles;    /* поўных перыядаў, звычайна 3..5 */
} autotune_cfg_t;

typedef struct {
    autotune_state_t state;
    autotune_cfg_t cfg;
    uint32_t start_ms;
    uint32_t last_switch_ms;
    uint32_t period_sum_ms;
    uint32_t period_min_ms;
    uint32_t period_max_ms;
    uint8_t cycles;
    bool output_high_now;
    bool have_peak;
    bool have_trough;
    int16_t peak_x10;
    int16_t trough_x10;
    int16_t cycle_peak_x10;
    int16_t cycle_trough_x10;
    uint16_t output_permille;
    float ku_permille_per_deg; /* межьнае ўсіленне */
    float tu_s;                /* межьны перыяд */
    float amplitude_deg;
} autotune_t;

typedef struct {
    float kp; /* праміле/градус */
    float ki; /* праміле/(градус*секунда) */
    float kd; /* праміле/(градус/секунда) */
} pid_gains_t;

bool autotune_start(autotune_t *s, const autotune_cfg_t *cfg, uint32_t now_ms);
/* Адзін крок па свежаму дакладнаму PV. Вяртае выхад рэле.
   Пры FAULT датчыка выклікаючы пласт выклікае autotune_cancel(). */
uint16_t autotune_step(autotune_t *s, int16_t pv_x10, uint32_t now_ms);
void autotune_cancel(autotune_t *s);

/* conservative=true: Tyreus-Luyben, мягче. false: Ziegler-Nichols,
   агрэсіўны, часта дае вялікі пералёт на цеплавых аб'ектах.
   Вынік усё роўна валідзіруюць лімітамі праекта і прабным пускам. */
bool autotune_suggest_pid(const autotune_t *s, bool conservative,
                          pid_gains_t *out);

/* FOPDT па step-тэсту: K=dy/du, чыстая затрымка L і пастаянная T.
   samples: час мс і PV x10, step_time_ms — момант скачка выхаду,
   du_permille — велічыня скачка, baseline/final — усталяваныя PV.
   uncertain=true, калі фінал не дасягнуць ці парогі шумяць: ацэнка
   годзіцца толькі як старт, не як паспорт аб'екта. */
typedef struct {
    uint32_t t_ms;
    int16_t pv_x10;
} fopdt_sample_t;

typedef struct {
    float gain_deg_per_permille;
    float dead_time_s;
    float tau_s;
    bool uncertain;
} fopdt_t;

bool fopdt_estimate(const fopdt_sample_t *samples, size_t count,
                    uint32_t step_time_ms, int32_t du_permille,
                    int16_t baseline_x10, int16_t final_x10,
                    fopdt_t *out);
#endif
