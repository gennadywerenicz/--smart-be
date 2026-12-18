#ifndef THERMO_LOGIC_H
#define THERMO_LOGIC_H
#include <stdbool.h>
#include <stdint.h>
/* Чыстая логіка ТЗ-1…ТЗ-3. Тэмпература — дзесятыя градуса C: 600 = 60.0 C. */
typedef struct { uint16_t adc; int16_t temp_x10; } ntc_point_t;
typedef struct {
    int16_t on_x10, off_x10;
    uint8_t fault_bad_needed, fault_good_needed;
    uint16_t ema_alpha_q15; /* 0..32768 */
} tz1_cfg_t;
typedef struct {
    bool fan_on, fault, filter_ready, manual_active;
    uint8_t bad_count, good_count;
    int32_t temp_filt_x100; /* сатые градуса: EMA не заліпае каля парога */
    uint32_t manual_until_ms;
} tz1_t;
typedef struct {
    int16_t start_x10, full_x10;
    uint16_t min_permille;       /* мінімум вузей урашчаюшчегося вентылятара */
    uint16_t start_permille;     /* скважнасьць стартавага імпульса, 0 = min */
    uint16_t start_kick_ms;      /* дліцельносць імпульса, калі start > target */
    uint16_t ramp_up_permille_per_s;
    uint16_t ramp_down_permille_per_s;
    uint16_t fault_ramp_permille_per_s; /* 0 = аварыйны пад'ём без рампы */
} tz2_cfg_t;
typedef struct {
    uint16_t duty_permille;      /* округлённы выхад для CCR/лога */
    uint32_t duty_milli_permille;/* дакладны стан: 1000000 = 1000 праміле */
    uint16_t kick_remaining_ms;
} tz2_t;

/* EMA y += (x-y)/K. Стан захоўваецца ў Q8 (значэнне*256), каб малыя
   розніцы не захрасалі ў целочысленнам дзяленні. Адзінкі x і out задае
   выклікаючы код, напрыклад сатые градуса. */
typedef struct { bool ready; int64_t y_q8; } ema_i32_t;
bool ema_i32_step(ema_i32_t *s, int32_t x, uint16_t k, int32_t *out);

/* Тая ж EMA у маштабе x16 (Q4): стан y_x16 захоўвае рэшта, выхад
   акругляецца да бліжэйшай адзінцы ўваходу, палова — ад нуля. Стан і
   розніца signed: адмоўныя тэмпературы дапушчальныя. Уваход, які пасля
   x16 не ўлезе ў int32_t, адхіляецца без змянення стану. */
typedef struct { bool ready; int32_t y_x16; } ema_q4_t;
bool ema_q4_step(ema_q4_t *s, int32_t x, uint16_t k, int32_t *out);

/* Блочнае сярэдняе кодаў ADC: count — сцепень двойкі 1..256, сума ў uint32_t,
   вынік (sum + акругленне) >> shift, shift 0..8. Напрыклад count=16,
   shift=2 дае шкалу прыкладна 14 біт для 12-бітнага ADC, shift=4 — звычайнае
   сярэдняе ў зыходнай шкале. */
bool oversample_sum_shift_u16(const uint16_t *samples, uint32_t count,
                              uint8_t shift, uint32_t *out);

typedef struct { int32_t x, y; } interp_point_t;
/* Кусочно-лінейная шкала: x страга вазрастае, экстраполяцыі няма.
   y можа вазрастаць ці ўбываць. Вынік акругляецца да бліжэйшаму,
   палова — ад нуля. Праізведзенне лічыцца ў int64_t. */
bool interp_piecewise_i32(int32_t x, const interp_point_t *points,
                          uint32_t count, int32_t *out_y);
bool ntc_temp_x10(uint16_t adc, const ntc_point_t *table, uint32_t count,
                  int16_t *out_x10);
void tz1_init(tz1_t *s);
void tz1_manual_test(tz1_t *s, uint32_t now_ms, uint32_t duration_ms);
/* valid=false: абрыў/КЗ/па-за табліцы. Вяртае патрабаваны стан вентылятара. */
bool tz1_step(tz1_t *s, const tz1_cfg_t *cfg, bool valid, int16_t temp_x10,
              uint32_t now_ms);
uint16_t tz2_target_permille(const tz2_cfg_t *cfg, int16_t temp_x10,
                             bool fault, bool manual);
/* Лінейны slew-rate, а не EMA diff/K: крок прапорцыонален dt і зададзенай
   хуткасці ў праміле/з. Разгон, тармажэнне і аварыйны пад'ём раздзелены.
   Пры fault мэта прынудзіцельно 1000; fault_ramp=0 азначае адразу 1000.
   Старт з нуля не палзёт праз нерабочые малыя скважнасьці: спачатку
   start_permille (ці min_permille), пры неабходнасці з выдзержкой kick. */
uint16_t tz2_ramp_step(tz2_t *s, const tz2_cfg_t *cfg, uint16_t target,
                       bool fault, uint32_t dt_ms);
/* CCR для PWM mode 1: перыяд роўны ARR+1 тыкаў, таму 1000 праміле дае
   CCR=ARR+1, а не ARR. Вынік акругляецца да бліжэйшаму тыку. */
uint32_t tz2_ccr_from_permille(uint32_t arr, uint16_t duty_permille);

/* ТЗ-3: два NTC. У кожнага свая табліца і папраўка offset: аднолькавы код ADC
   на розных дзельніках/датчыках не абавязаны азначаць аднолькавую тэмпературу. */
typedef enum {
    TZ3_COMBINE_MAX = 0,      /* абарона: гарачая кропка не ўсярэдняецца ўніз */
    TZ3_COMBINE_AVERAGE,      /* толькі саізмерімыя/сіметрычныя кропкі */
    TZ3_COMBINE_WEIGHTED      /* вагі цеплавай важнасьці, сума норміруецца */
} tz3_combine_mode_t;

typedef struct {
    const ntc_point_t *table[2];
    uint32_t table_count[2];
    int16_t offset_x10[2];          /* індзівідуальная калібровочная папраўка */
    uint16_t weight_permille[2];    /* толькі для TZ3_COMBINE_WEIGHTED */
    tz3_combine_mode_t combine_mode;
    int16_t disagreement_warn_x10;  /* вышэй: адразу максімум, не ціхое сярэдняе */
    int16_t disagreement_clear_x10; /* ніжэй: можна здымаць дыягностыку */
    uint8_t fault_bad_needed;       /* дрэнных замераў запар да FAULT датчыка */
    uint8_t fault_good_needed;      /* добрых запар да аднаўлення */
    uint8_t disagreement_bad_needed;
    uint8_t disagreement_good_needed;
    uint16_t ema_alpha_q15;         /* 0..32768, асобна прымяняецца да кожнага */
    int16_t max_jump_x10;           /* 0 = праверка скачка выключаная */
} tz3_cfg_t;

typedef struct {
    bool fault;
    bool filter_ready;
    uint8_t bad_count;
    uint8_t good_count;
    int32_t temp_filt_x100;
    int32_t last_temp_x10;
} tz3_sensor_t;

typedef struct {
    tz3_sensor_t sensor[2];
    bool disagreement;
    uint8_t disagreement_bad_count;
    uint8_t disagreement_good_count;
} tz3_t;

typedef struct {
    bool control_valid;       /* ёсць тэмпература для звычайнай карты ШІМ */
    int16_t control_temp_x10;
    bool protective_100;      /* няма дакладнага датчыка: вентылятар 100% */
    bool degraded;            /* кіраванне толькі па адным датчыку */
    bool fault_both;          /* FAULT зафіксаваны ў абодвух */
    bool disagreement;        /* разыходжанне пацверджана лічыльнікам */
    bool disagreement_now;    /* у гэтым цыкле розніца вышэй парога */
    bool config_error;
    bool sensor_usable[2];
    bool sensor_fault[2];
    int16_t sensor_temp_x10[2]; /* фільтрованныя, дзействіцельны пры usable */
} tz3_out_t;

void tz3_init(tz3_t *s);
/* adc[0] і adc[1] — здымак аднаго scan-цыкла ў парадку каналаў. Дрэнны замер
   не ідзе ў EMA свайго датчыка. Адзін usable: дзеградацыя на ім. Ні аднаго:
   protective_100. Разыходжанне вышэй парога адразу пераводзіць об'едзіненне на
   максімум, нават калі рэжым зададзены сярэднім/узвешенным. */
bool tz3_step(tz3_t *s, const tz3_cfg_t *cfg, const uint16_t adc[2],
              tz3_out_t *out);
#endif
