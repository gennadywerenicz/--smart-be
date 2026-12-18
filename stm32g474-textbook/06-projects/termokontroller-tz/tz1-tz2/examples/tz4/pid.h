#ifndef TZ4_PID_H
#define TZ4_PID_H
#include <stdbool.h>
#include <stdint.h>

/* Чысты fixed-point PID ТЗ-4.
   PV/SP — дзесятыя градуса C (600 = 60,0 C), выхад — праміле 0..1000,
   dt перадаётся відавочна ў міллісекундах на кожным кроку.
   Знак ахалоджвання: error = PV - SP, гарачае задання -> выхад расце.
   Знак нагрэву зваротны: error = SP - PV.
   Каэфіцыенты захоўваюцца ўмноженнымі на 1000:
     kp_x1000: (праміле / градус) * 1000
     ki_x1000: (праміле / (градус*секунда)) * 1000
     kd_x1000: (праміле / (градус/секунда)) * 1000
   Унутраныя сумы — тысячныя праміле ў int64_t, рэшта не губляецца. */

typedef enum {
    PID_COOLING = 1,   /* вентылятар: PV вышэй SP -> выхад болей */
    PID_HEATING = -1   /* награвальнік: PV вышэй SP -> выхад меней */
} pid_direction_t;

typedef enum {
    PID_AW_CONDITIONAL = 0, /* не інтэграваць глубже ў насычэнне */
    PID_AW_BACK_CALCULATION,
    PID_AW_BOTH
} pid_anti_windup_t;

typedef struct {
    pid_direction_t direction;
    int32_t kp_x1000;
    int32_t ki_x1000;
    int32_t kd_x1000;
    int16_t setpoint_x10;
    uint16_t out_min_permille;
    uint16_t out_max_permille;
    uint16_t output_bias_permille; /* працоўная кропка/перадкоррекцыя */
    uint16_t d_alpha_q15;          /* EMA вытворнай, 0..32768 */
    uint16_t aw_gain_q15;          /* back-calculation, 0..32768 */
    pid_anti_windup_t anti_windup;
    uint32_t max_dt_ms;            /* болей: крок адхіляецца як недастоверны */
} pid_cfg_t;

typedef struct {
    bool ready;
    int64_t integral_milli_permille;
    int32_t prev_pv_x10;
    int64_t d_filt_milli_deg_per_s;
    uint16_t output_permille;
} pid_t;

typedef struct {
    uint16_t output_permille;
    int32_t p_milli_permille;
    int32_t i_milli_permille;
    int32_t d_milli_permille;
    bool saturated;
    bool dt_error;
} pid_out_t;

void pid_init(pid_t *s);
/* Адзін крок PID. D лічыцца па вымярэнню PV, не па памылцы: скачок задання
   вытворную не торгае. Пры dt=0 ці dt>max_dt_ms стан не мяняецца. */
bool pid_step(pid_t *s, const pid_cfg_t *cfg, int16_t pv_x10,
              uint32_t dt_ms, pid_out_t *out);
/* Bumpless tracking: пакуль выхад задае forced/ручны рэжым, інтэграл
   падстраіваецца так, каб PID пры вяртанні ў auto пачаткаў з фактычнага
   выхаду, а не скокнуў да старому значэнню. */
bool pid_track_output(pid_t *s, const pid_cfg_t *cfg, int16_t pv_x10,
                      uint16_t actual_output_permille, uint32_t dt_ms);
#endif
