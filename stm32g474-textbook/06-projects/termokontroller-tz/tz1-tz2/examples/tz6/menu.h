#ifndef TZ6_MENU_H
#define TZ6_MENU_H
#include <stdbool.h>
#include <stdint.h>

/* ТЗ-6: чыстае меню OLED + 3 кнопкі. Апытанне raw-узроўняў кожныя 5..10 мс з
   галоўнага цыкла; debounce, доўгія націскання і комбінацыі тут, не ў ISR.
   Дысплей і NVS сюды не ўваходзяць: меню аддаёт падзеі save/manual і мадэль
   экрана, драйвер SSD1306 і захоўванне — асобныя пласты дадатка. */

typedef enum {
    MENU_BTN_UP = 0,
    MENU_BTN_DOWN,
    MENU_BTN_OK,
    MENU_BTN_COUNT
} menu_button_t;
#define MENU_MASK(btn) (1U << (btn))

typedef enum {
    MENU_VIEW = 0,
    MENU_EDIT_SETPOINT,
    MENU_MANUAL
} menu_state_t;

typedef enum {
    MENU_ITEM_SETPOINT = 0,
    MENU_ITEM_MANUAL,
    MENU_ITEM_COUNT
} menu_item_t;

typedef struct {
    uint32_t debounce_ms;       /* устойчывы ўзровень перад падзеяй */
    uint32_t long_press_ms;
    uint32_t repeat_ms;         /* паўтор UP/DOWN пры ўтрыманні ў edit */
    uint32_t edit_timeout_ms;   /* бездзействіе ў edit = cancel */
    uint32_t manual_duration_ms;
    int16_t setpoint_min_x10;
    int16_t setpoint_max_x10;
    int16_t setpoint_step_x10;       /* кароткае націсканне */
    int16_t setpoint_long_step_x10;  /* паўтор пры ўтрыманні */
} menu_cfg_t;

typedef struct {
    bool candidate_pressed;
    bool stable_pressed;
    bool long_fired;
    uint32_t candidate_since_ms;
    uint32_t pressed_since_ms;
    uint32_t last_repeat_ms;
} menu_button_state_t;

typedef struct {
    menu_state_t state;
    menu_item_t selected;
    int16_t setpoint_x10; /* сахранённае значэнне */
    int16_t draft_x10;    /* рэдагаванае, да save не прымяняецца */
    bool manual_active;
    uint32_t manual_until_ms;
    uint32_t last_action_ms;
    bool combo_fired;
    bool suppress_ok_release; /* адпусканне OK, якім увайшлі ў edit */
    menu_button_state_t button[MENU_BTN_COUNT];
    bool seen;
} menu_t;

typedef struct {
    menu_state_t state;
    menu_item_t selected;
    int16_t setpoint_x10;
    int16_t draft_x10;
    bool manual_active;    /* запыт manual; абароны перакрывае app-пласт */
    bool save_event;       /* у гэтым цыкле: запісаць setpoint у NVS/Flash */
    bool manual_event;     /* manual уключыўся/выключыўся ў гэтым цыкле */
    bool redraw_needed;
    bool fault_visible;    /* FAULT паказываецца ў любым стане меню */
} menu_out_t;

void menu_init(menu_t *s, int16_t saved_setpoint_x10);
/* raw_mask: біты MENU_MASK(...), 1 = кнопка націснутая пасля прыведзення палярнасці
   выклікаючым кодам. fault толькі адображаецца і manual не хавае. */
bool menu_poll(menu_t *s, const menu_cfg_t *cfg, uint32_t raw_mask,
               bool fault, uint32_t now_ms, menu_out_t *out);
#endif
