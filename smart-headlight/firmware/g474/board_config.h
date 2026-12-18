#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

/* Піны Nucleo-G474RE:
 * PA0 TIM2_CH1 (AF1) серва X, PA1 TIM2_CH2 (AF1) серва Y
 * PA2 USART2_TX (AF7), PA3 USART2_RX (AF7) сувязь з Pi
 * PA5 святлодыёд статусу, PA6 дазвол накіраванага прамяня,
 * PA7 дазвол ІЧ-падсвятлення (MOSFET), абодва па змаўчанні выключаныя
 * Сілкаванне сервы - асобны BEC, не ад Nucleo. Землі агульныя.
 * PA2/PA3 на Nucleo звязаныя са ST-LINK VCP: для Pi праверыць перамычкі
 * платы, інакш два перадатчыкі на адной лініі. */

#define SERVO_X_MIN_MDEG   (-40000)
#define SERVO_X_MAX_MDEG   ( 40000)
#define SERVO_Y_MIN_MDEG   (-15000)
#define SERVO_Y_MAX_MDEG   ( 15000)

/* Каліброўка імпульсаў пад канкрэтную серву, правяраць на стэндзе. */
#define SERVO_CENTER_US    1500
#define SERVO_US_PER_DEG_X100 1111   /* 11.11 мкс/град для 500..2500 мкс / 180 град */
#define SERVO_MIN_US       700
#define SERVO_MAX_US       2300

#define SLEW_MDEG_PER_SEC  120000    /* мяжа хуткасці дапавароту */
#define COMM_TIMEOUT_MS    300       /* няма валідных каманд -> прамень выкл, цэнтр */
#define UART_BAUD          115200u
#define SYSCLK_HZ          16000000u /* HSI, сервам і UART больш не трэба */

#endif
