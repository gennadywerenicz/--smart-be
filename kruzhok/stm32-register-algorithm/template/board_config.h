/* board_config.h — усе піны і канстанты платы ў адным месцы.
 * Значэнні ніжэй — прыклад пад Nucleo-G474RE, звяраць са сваёй платай
 * і datasheet перад уключэннем. AF-нумары — з табліцы alternate
 * functions менавіта гэтага піна, а не «ўвогуле для UART». */
#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

/* LED: PA5 на Nucleo-G474RE (LD2). */
#define LED_GPIO_PORT   GPIOA
#define LED_PIN         5u

/* UART лог: USART2, PA2=TX, PA3=RX, AF7 (зверыць па datasheet).
 * На Nucleo-G474RE USART2 выведзены на віртуальны COM ST-LINK. */
#define LOG_USART       USART2
#define LOG_TX_PIN      2u
#define LOG_RX_PIN      3u
#define LOG_AF          7u
#define LOG_BAUD        115200u

/* TODO: TIM для ШІМ і ADC канал пад сваю плату.
 * Прыклад: TIM2 CH1 на PA0 AF1; ADC1 IN1 на PA0 — адзін пін на дваіх
 * не дзеляць, выбраць розныя піны пад рэальную схему. */
#define PWM_TIM         TIM2
#define ADC_CHANNEL     1u

/* Мэтавая частата ядра. Пад яе лічацца flash latency,
 * voltage scaling і ўсе дзяліцелі — гл. clock_init() у main.c. */
#define SYSCLK_HZ       170000000u

#endif /* BOARD_CONFIG_H */
