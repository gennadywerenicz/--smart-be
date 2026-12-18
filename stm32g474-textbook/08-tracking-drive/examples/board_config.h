#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

/* Піны Nucleo-G474RE:
 * PA0 TIM2_CH1 (AF1) серва X, PA1 TIM2_CH2 (AF1) серва Y
 * PA2 USART2_TX (AF7), PA3 USART2_RX (AF7) сувязь з верхнім узроўнем
 * PA5 святлодыёд статуса, PA6 дапаможны выхад дазволу
 * (напрыклад праз MOSFET), па змаўчанні выключаны
 * Жыўленне серва - асобны BEC, не ад Nucleo. Зямлі агульныя.
 * PA2/PA3 на Nucleo связаны са ST-LINK VCP: для знешняга UART праверыць перамычкі
 * платы, інакш два перадатчыка на адной лініі. */

#define SERVO_X_MIN_MDEG   (-40000)
#define SERVO_X_MAX_MDEG   ( 40000)
#define SERVO_Y_MIN_MDEG   (-15000)
#define SERVO_Y_MAX_MDEG   ( 15000)

/* Каліброўка імпульсаў пад канкрэтнае серва, правяраць на стэндзе. */
#define SERVO_CENTER_US    1500
#define SERVO_US_PER_DEG_X100 1111   /* 11.11 мкс/град для 500..2500 мкс / 180 град */
#define SERVO_MIN_US       700
#define SERVO_MAX_US       2300

#define SLEW_MDEG_PER_SEC  120000    /* межа хуткасці даворота */
#define COMM_TIMEOUT_MS    300       /* няма валідных каманд -> выхад выкл, цэнтр */
#define UART_BAUD          115200u
#define SYSCLK_HZ          16000000u /* HSI, серва і UART болей не трэба */

#endif
