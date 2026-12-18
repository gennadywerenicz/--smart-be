#pragma once

/*
 * Вока: ESP32-S3 с PSRAM + камера OV2640/OV5640.
 *
 * Фотапастка як асобная прылада прыбраная: чужая пастка фізічна
 * не можа пісаць у PSRAM нашага S3. Таму камера свая, і JPEG
 * кладацца наўпрост у frame buffer у PSRAM. Ніякай SD-карты,
 * ніякага пераключэння шыны і кражы файлаў у чужой прашыўкі.
 *
 * Піны камеры - распространённая разводка плат ESP32-S3-CAM
 * (Freenove і клоны). Пад сваю плату сверься са схемай і паправь тут.
 *
 * Піны прабуждзення абавязаныя быць RTC GPIO (0..21 на S3).
 * PIR і тампер абодва актыўныя высокім узроўнем: ext1 умее будзіць
 * па некалькім пінам толькі ў адной палярнасці.
 */
#define EYE_PIR_GPIO        GPIO_NUM_1
#define EYE_TAMPER_GPIO     GPIO_NUM_2
#define EYE_BIND_GPIO       GPIO_NUM_21
#define EYE_LED_GPIO        GPIO_NUM_47
#define EYE_IR_LED_GPIO     GPIO_NUM_48  /* ІК-падсветка праз MOSFET, калі ёсць */

/* Камера: параллельны DVP-інтэрфейс + SCCB (I2C-падобная шына сенсора). */
#define EYE_CAM_XCLK_GPIO   GPIO_NUM_15
#define EYE_CAM_SIOD_GPIO   GPIO_NUM_4
#define EYE_CAM_SIOC_GPIO   GPIO_NUM_5
#define EYE_CAM_Y9_GPIO     GPIO_NUM_16
#define EYE_CAM_Y8_GPIO     GPIO_NUM_17
#define EYE_CAM_Y7_GPIO     GPIO_NUM_18
#define EYE_CAM_Y6_GPIO     GPIO_NUM_12
#define EYE_CAM_Y5_GPIO     GPIO_NUM_10
#define EYE_CAM_Y4_GPIO     GPIO_NUM_8
#define EYE_CAM_Y3_GPIO     GPIO_NUM_9
#define EYE_CAM_Y2_GPIO     GPIO_NUM_11
#define EYE_CAM_VSYNC_GPIO  GPIO_NUM_6
#define EYE_CAM_HREF_GPIO   GPIO_NUM_7
#define EYE_CAM_PCLK_GPIO   GPIO_NUM_13
#define EYE_CAM_PWDN_GPIO   GPIO_NUM_NC
#define EYE_CAM_RESET_GPIO  GPIO_NUM_NC

#define EYE_BATTERY_ADC_CHANNEL ADC_CHANNEL_2  /* GPIO3, дзельнік 1:2 */

#define EYE_HEARTBEAT_S        (6 * 3600)
#define EYE_PHOTO_WINDOW       16    /* кавалкаў паміж ожыданіямі NACK */
#define EYE_PHOTO_MAX_ROUNDS   3
#define EYE_CAMERA_WARMUP_FRAMES 3   /* першыя кадры пасля старту - смецце па экспозіцыі */
