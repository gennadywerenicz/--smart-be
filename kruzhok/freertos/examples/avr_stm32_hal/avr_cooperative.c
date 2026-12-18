/* АВР (аўтаматычны ўвод рэзерву): кааператыўны планавальнік на STM32.
 *
 * Ідэя першай прыступкі лесвіцы: не блакуй, правярай час.
 * Замест delay-затрымак кожная работа запускаецца па мілісекундным
 * тыку HAL_GetTick() (SysTick), а галоўны цыкл ніколі не чакае.
 *
 * Гэта вучэбны каркас канчатковага аўтамата, а не гатовы кантролер АВР:
 * вымярэнне напружання/частаты, драйверы кантактараў, апаратная
 * узаемная блакіроўка, абароны і нормы бяруцца з канкрэтнага праекта.
 * Праграмная блакіроўка ніжэй не замяняе апаратную.
 */
#include "board_config.h"
#include <stddef.h>

typedef enum {
    AVR_STATE_INIT = 0,        /* абодва кантактары выключаны, чакаем валідных дадзеных */
    AVR_STATE_ON_MAIN,         /* нагрузка на асноўным уводзе */
    AVR_STATE_WAIT_RESERVE,    /* асноўны страчаны, чакаем гатовасць рэзерву */
    AVR_STATE_ON_RESERVE,      /* нагрузка на рэзерве */
    AVR_STATE_WAIT_MAIN_RETURN,/* асноўны вярнуўся, чакаем стабільнасць */
    AVR_STATE_SWITCHING,       /* паўза пераключэння: абодва выключаны */
    AVR_STATE_FAULT            /* аварыя: абодва выключаны, патрэбны ручны скід */
} avr_state_t;

typedef struct {
    uint32_t main_voltage_mv;
    uint32_t main_freq_mhz;
    bool reserve_ready;        /* рэзерв запушчаны і гатовы прыняць нагрузку */
    bool main_contactor_closed;    /* зваротная сувязь кантактараў */
    bool reserve_contactor_closed;
    bool manual_stop;
} avr_inputs_t;

static const avr_config_t *cfg;
static avr_inputs_t inputs;
static avr_state_t state = AVR_STATE_INIT;
static avr_state_t state_after_switch = AVR_STATE_INIT;
static uint32_t state_since_ms;
static uint32_t main_bad_since_ms;
static uint32_t main_good_since_ms;
static uint32_t reserve_ready_since_ms;
static bool main_bad_timing;
static bool main_good_timing;
static bool reserve_ready_timing;

/* Рэалізуецца ў праекце: АЦП/захоп частаты/уваходы зваротнай сувязі.
 * Павінна быць кароткай і неблакуючай. */
extern void board_read_inputs(avr_inputs_t *out);

static bool elapsed(uint32_t now, uint32_t since, uint32_t period_ms)
{
    /* Адніманне uint32_t карэктна перажывае перапаўненне HAL_GetTick(),
     * пакуль перыяд меншы за дыяпазон тыпу. */
    return (uint32_t)(now - since) >= period_ms;
}

static bool config_valid(void)
{
    return cfg != NULL && cfg->main_voltage_min_mv > 0U &&
           cfg->main_freq_min_mhz > 0U && cfg->switch_dead_time_ms > 0U &&
           cfg->feedback_timeout_ms > 0U;
}

static void contactors_off(void)
{
    /* Спачатку выключыць абодва, толькі потым уключаць патрэбны:
     * праграмная ўзаемная блакіроўка. Апаратная абавязковая асобна. */
    HAL_GPIO_WritePin(AVR_MAIN_CONTACTOR_PORT, AVR_MAIN_CONTACTOR_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(AVR_RESERVE_CONTACTOR_PORT, AVR_RESERVE_CONTACTOR_PIN, GPIO_PIN_RESET);
}

static void enter_state(avr_state_t next, uint32_t now)
{
    state = next;
    state_since_ms = now;
}

static void enter_fault(uint32_t now)
{
    contactors_off();
    enter_state(AVR_STATE_FAULT, now);
}

static void start_switch(avr_state_t target, uint32_t now)
{
    contactors_off();                 /* ніколі не ўключаем другі паверх першага */
    state_after_switch = target;
    enter_state(AVR_STATE_SWITCHING, now);
}

static bool main_is_bad(void)
{
    return inputs.main_voltage_mv < cfg->main_voltage_min_mv ||
           inputs.main_freq_mhz < cfg->main_freq_min_mhz;
}

static bool main_is_good(void)
{
    /* Гістэрэзіс: вяртанне толькі вышэй за парог плюс запас,
     * інакш на мяжы будзе дрыжанне пераключэнняў. */
    return inputs.main_voltage_mv >= cfg->main_voltage_min_mv + cfg->main_voltage_hyst_mv &&
           inputs.main_freq_mhz >= cfg->main_freq_min_mhz + cfg->main_freq_hyst_mhz;
}

/* Задача 1: апытанне ўваходаў. */
static void task_sample(uint32_t now)
{
    static uint32_t last;
    if (!elapsed(now, last, AVR_SAMPLE_PERIOD_MS)) {
        return;
    }
    last = now; /* для апытання дапушчальны дрэйф на час выканання */
    board_read_inputs(&inputs);
    inputs.manual_stop =
        HAL_GPIO_ReadPin(AVR_MANUAL_STOP_PORT, AVR_MANUAL_STOP_PIN) == GPIO_PIN_RESET;
}

/* Задача 2: канчатковы аўтамат АВР. */
static void task_state(uint32_t now)
{
    static uint32_t last;
    if (!elapsed(now, last, AVR_STATE_PERIOD_MS)) {
        return;
    }
    last = now;

    if (!config_valid() || inputs.manual_stop) {
        if (state != AVR_STATE_FAULT) {
            enter_fault(now);
        }
        return;
    }
    /* Абодва кантактары замкнуты адначасова - аварыя, а не рабочы рэжым. */
    if (inputs.main_contactor_closed && inputs.reserve_contactor_closed) {
        enter_fault(now);
        return;
    }

    if (main_is_bad()) {
        if (!main_bad_timing) {
            main_bad_timing = true;
            main_bad_since_ms = now;
        }
        main_good_timing = false;
    } else if (main_is_good()) {
        if (!main_good_timing) {
            main_good_timing = true;
            main_good_since_ms = now;
        }
        main_bad_timing = false;
    }
    if (inputs.reserve_ready) {
        if (!reserve_ready_timing) {
            reserve_ready_timing = true;
            reserve_ready_since_ms = now;
        }
    } else {
        reserve_ready_timing = false;
    }

    switch (state) {
    case AVR_STATE_INIT:
        contactors_off();
        if (main_good_timing && elapsed(now, main_good_since_ms, cfg->return_delay_ms)) {
            start_switch(AVR_STATE_ON_MAIN, now);
        } else if (main_bad_timing && elapsed(now, main_bad_since_ms, cfg->loss_confirm_ms)) {
            enter_state(AVR_STATE_WAIT_RESERVE, now);
        }
        break;

    case AVR_STATE_ON_MAIN:
        if (!inputs.main_contactor_closed &&
            elapsed(now, state_since_ms, cfg->feedback_timeout_ms)) {
            enter_fault(now); /* каманда была, пацвярджэння няма */
        } else if (main_bad_timing &&
                   elapsed(now, main_bad_since_ms, cfg->loss_confirm_ms)) {
            contactors_off();
            enter_state(AVR_STATE_WAIT_RESERVE, now);
        }
        break;

    case AVR_STATE_WAIT_RESERVE:
        contactors_off();
        if (reserve_ready_timing &&
            elapsed(now, reserve_ready_since_ms, cfg->reserve_ready_delay_ms)) {
            start_switch(AVR_STATE_ON_RESERVE, now);
        } else if (main_good_timing &&
                   elapsed(now, main_good_since_ms, cfg->return_delay_ms)) {
            start_switch(AVR_STATE_ON_MAIN, now);
        }
        break;

    case AVR_STATE_ON_RESERVE:
        if (!inputs.reserve_contactor_closed &&
            elapsed(now, state_since_ms, cfg->feedback_timeout_ms)) {
            enter_fault(now);
        } else if (main_good_timing &&
                   elapsed(now, main_good_since_ms, cfg->return_delay_ms)) {
            enter_state(AVR_STATE_WAIT_MAIN_RETURN, now);
        }
        break;

    case AVR_STATE_WAIT_MAIN_RETURN:
        if (main_bad_timing) {
            enter_state(AVR_STATE_ON_RESERVE, now); /* асноўны зноў знік */
        } else if (elapsed(now, state_since_ms, cfg->return_delay_ms)) {
            start_switch(AVR_STATE_ON_MAIN, now);
        }
        break;

    case AVR_STATE_SWITCHING:
        contactors_off(); /* паўза: дуга пагасла, механіка адпусціла */
        if (elapsed(now, state_since_ms, cfg->switch_dead_time_ms)) {
            if (state_after_switch == AVR_STATE_ON_MAIN) {
                HAL_GPIO_WritePin(AVR_MAIN_CONTACTOR_PORT, AVR_MAIN_CONTACTOR_PIN,
                                  GPIO_PIN_SET);
            } else if (state_after_switch == AVR_STATE_ON_RESERVE) {
                HAL_GPIO_WritePin(AVR_RESERVE_CONTACTOR_PORT, AVR_RESERVE_CONTACTOR_PIN,
                                  GPIO_PIN_SET);
            }
            enter_state(state_after_switch, now);
        }
        break;

    case AVR_STATE_FAULT:
    default:
        contactors_off(); /* выхад з аварыі толькі ручным скідам у праекце */
        break;
    }
}

/* Задача 3: індыкацыя. Павольная, нікому не перашкаджае. */
static void task_indication(uint32_t now)
{
    static uint32_t last;
    if (!elapsed(now, last, AVR_INDICATION_PERIOD_MS)) {
        return;
    }
    last = now;
    HAL_GPIO_WritePin(AVR_LED_MAIN_PORT, AVR_LED_MAIN_PIN,
                      state == AVR_STATE_ON_MAIN ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(AVR_LED_RESERVE_PORT, AVR_LED_RESERVE_PIN,
                      state == AVR_STATE_ON_RESERVE ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(AVR_LED_FAULT_PORT, AVR_LED_FAULT_PIN,
                      state == AVR_STATE_FAULT ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void avr_init(const avr_config_t *config)
{
    cfg = config;
    contactors_off(); /* бяспечны стан да любых рашэнняў */
    state = AVR_STATE_INIT;
    state_since_ms = HAL_GetTick();
}

/* Выклікаць з галоўнага цыкла. Ніякіх блакуючых затрымак унутры:
 * кожная задача сама вырашае па тыку, пара ёй працаваць ці не. */
void avr_poll(void)
{
    uint32_t now = HAL_GetTick();
    task_sample(now);
    task_state(now);
    task_indication(now);
}
