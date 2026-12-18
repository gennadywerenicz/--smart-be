#ifndef TZ5_SPLIT_RANGE_H
#define TZ5_SPLIT_RANGE_H
#include <stdbool.h>
#include <stdint.h>

/* ТЗ-5: адзін знаковы кіруючы сігнал split-range.
   u < 0: нагрэў, u > 0: ахалоджванне вентылятарам, каля нуля: deadband.
   Выхады — праміле 0..1000. Награвальнік і вентылятар адначасова не
   ўключаюцца: змена боку праходзіць праз выдзержку з абодвума выхадамі 0.
   FAULT: награвальнік адразу 0, вентылятар — па зададзенай бяспечнай мэты,
   клапан — у зададзенае аварыйнае становішча. */

typedef enum {
    SPLIT_IDLE = 0,
    SPLIT_HEATING,
    SPLIT_COOLING,
    SPLIT_SWITCHING, /* абодва выхаду 0, чакаем interlock_dwell_ms */
    SPLIT_FAULT
} split_state_t;

typedef struct {
    uint16_t deadband_enter_permille; /* |u| не вышэй: сысці ў idle */
    uint16_t deadband_exit_permille;  /* з idle старт толькі ад гэтага |u| */
    uint16_t heater_min_permille;
    uint16_t heater_max_permille;
    uint16_t fan_min_permille;
    uint16_t fan_max_permille;
    uint16_t heater_ramp_up_permille_per_s;
    uint16_t heater_ramp_down_permille_per_s;
    uint16_t fan_ramp_up_permille_per_s;
    uint16_t fan_ramp_down_permille_per_s;
    uint32_t interlock_dwell_ms;
    bool valve_enabled;               /* false: клапана ў аб'екце няма */
    uint16_t valve_on_fan_permille;   /* парог адкрыцця па мэты вентылятара */
    uint16_t valve_off_fan_permille;  /* парог закрыція, ніжэй парога адкрыцця */
    bool valve_fault_open;            /* аварыйнае становішча па працэсу */
    uint16_t fault_fan_permille;      /* бяспечная мэта вентылятара пры FAULT */
    uint16_t fault_fan_ramp_permille_per_s; /* 0 = адразу */
} split_cfg_t;

typedef struct {
    split_state_t state;
    split_state_t pending_state; /* HEATING ці COOLING пасля выдзержкі */
    uint32_t dwell_remaining_ms;
    uint32_t heater_milli_permille;
    uint32_t fan_milli_permille;
    bool valve_open;
} split_t;

typedef struct {
    split_state_t state;
    uint16_t heater_permille;
    uint16_t fan_permille;
    bool valve_open;
    bool fault;
    bool interlocked; /* ідзе выдзержка змены боку, абодва выхаду 0 */
} split_out_t;

void split_init(split_t *s);
/* control_permille: -1000..1000. fault=true перакрывае кіруючы сігнал. */
bool split_step(split_t *s, const split_cfg_t *cfg,
                int16_t control_permille, bool fault, uint32_t dt_ms,
                split_out_t *out);
#endif
