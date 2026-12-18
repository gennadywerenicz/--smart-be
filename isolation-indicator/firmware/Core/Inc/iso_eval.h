#ifndef ISO_EVAL_H
#define ISO_EVAL_H
#include <stdint.h>
#include <stdbool.h>

/* Чыстая логіка ацэнкі ізаляцыі метадам патэнцыялу. Без жалеза:
 * гэты файл можна тэставаць на камп'ютары. */

typedef enum {
    ISO_EXCELLENT = 0,  /* выдатна, як новая */
    ISO_GOOD,           /* добра */
    ISO_MARGINAL,       /* здавальняюча, але на мяжы */
    ISO_NO_MEASURE,     /* не мераецца: няма напружання шын або канал мёртвы */
    ISO_BREAKDOWN       /* прабой */
} iso_state_t;

typedef struct {
    iso_state_t state;
    int32_t  u_plus_mv;     /* плюс шыны да кузава, мВ (знак +) */
    int32_t  u_minus_mv;    /* мінус шыны да кузава, мВ (знак -) */
    int32_t  bus_mv;        /* U+ - U- */
    int32_t  shift_permille;/* D*1000 са знакам: + уцечка з боку плюса */
    uint32_t r_iso_kohm;    /* ацэнка супраціўлення ізаляцыі, кОм; 0 = не ацэнена */
    bool     channel_fault; /* абрыў/насычэнне канала */
} iso_result_t;

/* prev_state патрэбен для гістэрэзісу. adc_ok=false пры збоі самаправеркі АЦП. */
iso_result_t iso_evaluate(int32_t u_plus_mv, int32_t u_minus_mv,
                          bool adc_ok, iso_state_t prev_state);
const char *iso_state_name(iso_state_t s); /* кароткае імя для пратакола */
#endif
