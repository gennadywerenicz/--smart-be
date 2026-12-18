#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

/* Сачыльная камера без ШІ: Nucleo-G474RE + OV7670 з FIFO AL422B + 2 сервы.
 *
 * Піны (праверыць па схеме канкрэтнага модуля камеры, модулі адрозніваюцца):
 *   PA0  TIM2_CH1 AF1  серва pan (гарызанталь)
 *   PA1  TIM2_CH2 AF1  серва tilt (вертыкаль)
 *   PA2/PA3 USART2 AF7 лог у ST-LINK VCP (115200)
 *   PA5  святлодыёд статусу Nucleo
 *   PA8  TIM1_CH1 AF6  XCLK камеры (калі ў модуля няма свайго генератара)
 *   PA9  выхад         RCLK FIFO
 *   PA10 выхад         RRST FIFO
 *   PB0  выхад         WRST FIFO
 *   PB1  выхад         WEN FIFO
 *   PB2  выхад         OE FIFO
 *   PB3  уваход          VSYNC камеры
 *   PB6/PB7 open-drain SCCB (праграмны I2C): SIOC/SIOD
 *   PC0..PC7 уваходы     D0..D7 FIFO
 * PB8 не выкарыстоўваем: на Nucleo-G474RE гэта BOOT0.
 * Сілкаванне сервы - асобны BEC 5 В, не ад Nucleo. Землі агульныя.
 * Камера 3,3 В. 5 В на ўваходы камеры нельга без праверкі схемы модуля. */

/* Кадр: 160x120 RGB565 = 38400 байт. Больш у RAM G474 сумленна не ўлазіць
 * разам з праграмай (96 КБ звычайнай RAM, CCM звычайнаму DMA недаступная). */
#define CAM_W 160
#define CAM_H 120

/* 1 - G474 дае XCLK на PA8; 0 - у модуля свой генератар, PA8 не чапаем. */
#define CAMERA_XCLK_FROM_G474 1
/* Частата XCLK з datasheet модуля. 12 МГц - прыклад, не догма. */
#define CAMERA_XCLK_HZ 12000000u

/* SCCB: 7-бітны адрас OV7670. Праверыць па datasheet модуля. */
#define CAMERA_SCCB_ADDR 0x21u

/* Палярнасці сігналаў FIFO. У модуляў розных прадаўцоў сустракаюцца
 * інверсіі: звяраць са схемай і datasheet AL422B, мяняць тут. */
#define FIFO_WEN_ACTIVE_HIGH 1
#define FIFO_OE_ACTIVE_LOW   1
#define FIFO_VSYNC_ACTIVE_HIGH 1

/* Серва: вуглы ад цэнтра, міліградусы. Ліміты механікі, не сервы. */
#define PAN_MIN_MDEG   (-70000)
#define PAN_MAX_MDEG   ( 70000)
#define TILT_MIN_MDEG  (-40000)
#define TILT_MAX_MDEG  ( 40000)
/* Знакі мантажу: калі камера з'язджае ад мэты, перавярнуць знак восі. */
#define PAN_SIGN  ( 1)
#define TILT_SIGN ( 1)

/* Каліброўка імпульсаў пад канкрэтную серву, правяраць на стэндзе.
 * MG90S: цэнтр каля 1500 мкс, ход абмежаваны SERVO_MIN/MAX_US. */
#define SERVO_CENTER_US       1500
#define SERVO_US_PER_DEG_X100 1111  /* 11,11 мкс/град: 500..2500 мкс / 180 град */
#define SERVO_MIN_US          700
#define SERVO_MAX_US          2300
#define SLEW_MDEG_PER_SEC     180000 /* мяжа хуткасці дапавароту галавы */

/* Оптыка: гарызантальны вугал зроку аб'ектыва, градусы. Вымераць па
 * факце (дзве меткі на вядомай дыстанцыі), не верыць надпісу прадаўца. */
#define CAMERA_FOV_X_DEG 55.0f

/* Контур: Калман па цэнтроідзе + P-рэгулятар. Інтэграла няма свядома:
 * пастаянны перакос лечыцца каліброўкай цэнтра, а інтэграл пры страце
 * мэты толькі назапашвае вецер. */
#define CONTROL_KP        0.55f  /* доля памылкі пеленга за кадр */
#define CONTROL_DEADBAND_PX 1.5f
#define CONTROL_MAX_STEP_MDEG 12000 /* не больш за 12 град за адзін кадр */
#define CONTROL_PREDICT_MS 60    /* прадказанне Калмана на затрымку контуру */

/* Страта мэты: трымаць пазіцыю LOST_HOLD_MS, потым плаўна ў цэнтр.
 * Пошукавы свіп выключаны па змаўчанні: галава, якая сама шукае,
 * на стэндзе выглядае жывой, а ў працы ўводзіць камеру ад сцэны. */
#define LOST_HOLD_MS 1000u
#define SEARCH_SWEEP 0

#define UART_BAUD 115200u
#define SYSCLK_HZ 170000000u /* HSI16 -> PLL, гл. clock_init у main.c */

#endif
