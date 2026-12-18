#pragma once

/*
 * Мозг: ESP32-S3 N16R8.
 * Панэль на двух PCF8574 па I2C: экономім піны і ўпрошчаем провадку.
 * Сірэна - асобны GPIO праз MOSFET, не праз PCF8574:
 * сірэна павінна кіравацца нават калі I2C-шына завісла.
 */
#define BRAIN_I2C_SDA_GPIO   GPIO_NUM_8
#define BRAIN_I2C_SCL_GPIO   GPIO_NUM_9
#define BRAIN_SIREN_GPIO     GPIO_NUM_10
#define BRAIN_STATUS_LED_GPIO GPIO_NUM_21

#define BRAIN_PCF_BUTTONS_ADDR 0x20
#define BRAIN_PCF_LEDS_ADDR    0x21

/* Біты PCF8574 кнопак/тумблераў. 0 = актыўна (кантакт на GND). */
#define PANEL_BIT_GUARD      0  /* тумблер ОХРАНА */
#define PANEL_BIT_SIREN      1  /* тумблер СІРЕНА дазволеная */
#define PANEL_BIT_LIGHT      2  /* тумблер СВЕТ */
#define PANEL_BIT_PUMP       3  /* тумблер ПОМПА */
#define PANEL_BIT_GATES_BTN  4  /* кнопка ВАРОТЫ */
#define PANEL_BIT_HEATER_BTN 5  /* кнопка ТЭН */
#define PANEL_BIT_PHOTO_BTN  6  /* кнопка ФОТА (запыт у Вока - у распрацоўцы пратакола) */
#define PANEL_BIT_BIND_BTN   7  /* кнопка ПРЫВЯЗКА, трымаць 3 секунды */

/* Біты PCF8574 светодзіодаў. PCF8574 топіць ток: 0 = святлодыёд гарыць. */
#define LED_BIT_WIFI   0
#define LED_BIT_GUARD  1
#define LED_BIT_SIREN  2
#define LED_BIT_EYE1   3
#define LED_BIT_EYE2   4
#define LED_BIT_EYE3   5
#define LED_BIT_NODES  6
#define LED_BIT_ALARM  7

#define BRAIN_PAIRING_WINDOW_MS 60000
#define BRAIN_SIREN_TRIGGER_MS  10000
#define BRAIN_SIREN_TAMPER_MS   30000
#define BRAIN_EYE_LOST_S        (18 * 3600)
#define BRAIN_NODE_LOST_S       300
