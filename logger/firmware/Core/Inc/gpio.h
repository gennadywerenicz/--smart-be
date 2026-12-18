#ifndef GPIO_H
#define GPIO_H
#include "stm32g4xx_hal.h"
/* ============================================================
 * Усе піны ў адным месцы. Карта правераная на конфлікты
 * STM32G474RE / Nucleo-64:
 * - PA11/PA12 адданы USB, таму FDCAN1 НЕ на іх (часткая памылка),
 *   а на PB8/PB9. PB8 - таксама BOOT0: пры старце на ім не павінна
 *   быць высокага ўзроўню ад трансівера, інакш сыдзе ў загрузчык;
 *   RX трансівера ў пакое высокі - на Nucleo праверыць перамычку
 *   BOOT0 і пры неабходнасці ставіць інвертар/падцягванне, см. docs.
 * - PA5 - бортовой LED Nucleo (LD2), SPI на яго НЕ вешаем.
 * - PB3/PB4 - JTAG (SWO/JTRST), SWD на PA13/PA14 захоўваецца.
 * - PC13 - кнопка Nucleo, PC4/PC5 - USART1 (RS485).
 * ============================================================ */
/* FDCAN1: сілавая/дзіагносцічная шына */
#define CAN1_RX_PORT GPIOB
#define CAN1_RX_PIN  GPIO_PIN_8
#define CAN1_TX_PORT GPIOB
#define CAN1_TX_PIN  GPIO_PIN_9
#define CAN1_EN_PORT GPIOC   /* EN/STB трансівера, падцягванне ўніз = TX забаронены */
#define CAN1_EN_PIN  GPIO_PIN_6
/* FDCAN2: кузоўная */
#define CAN2_RX_PORT GPIOB
#define CAN2_RX_PIN  GPIO_PIN_12
#define CAN2_TX_PORT GPIOB
#define CAN2_TX_PIN  GPIO_PIN_13
#define CAN2_EN_PORT GPIOC
#define CAN2_EN_PIN  GPIO_PIN_7
/* FDCAN3: зарядная */
#define CAN3_RX_PORT GPIOB
#define CAN3_RX_PIN  GPIO_PIN_4
#define CAN3_TX_PORT GPIOB
#define CAN3_TX_PIN  GPIO_PIN_3
#define CAN3_EN_PORT GPIOC
#define CAN3_EN_PIN  GPIO_PIN_8
/* АЛП */
#define ADC_HALL_PIN   GPIO_PIN_0  /* PA0 ADC1_IN1 */
#define ADC_V12_PIN    GPIO_PIN_1  /* PA1 ADC1_IN2 */
/* Стэнд, фазы: токі PB0/PB1/PC0, напружання PC1/PC2/PC3.
 * Дакладныя нумары каналаў АЛП зверыць з даташытам сваёй ревізіі
 * у CubeMX перад разводкой платы стэнда. */
#define ADC_IA_PIN GPIO_PIN_0  /* PB0 */
#define ADC_IB_PIN GPIO_PIN_1  /* PB1 */
#define ADC_IC_PIN GPIO_PIN_0  /* PC0 */
#define ADC_UA_PIN GPIO_PIN_1  /* PC1 */
#define ADC_UB_PIN GPIO_PIN_2  /* PC2 */
#define ADC_UC_PIN GPIO_PIN_3  /* PC3 */
/* I2C2 ADXL345 */
#define I2C_SCL_PORT GPIOA
#define I2C_SCL_PIN  GPIO_PIN_9
#define I2C_SDA_PORT GPIOA
#define I2C_SDA_PIN  GPIO_PIN_8
/* 1-Wire DS18B20 */
#define ONEWIRE_PORT GPIOB
#define ONEWIRE_PIN  GPIO_PIN_2
/* RS485: USART1 PC4/PC5, напрамак PB10 */
#define RS485_DE_PORT GPIOB
#define RS485_DE_PIN  GPIO_PIN_10
/* SD опцыя: SPI3 PC10/PC11/PC12, CS PB7 (PA5 не трогаем) */
#define SD_CS_PORT GPIOB
#define SD_CS_PIN  GPIO_PIN_7
/* Кнопка і LED Nucleo */
#define BTN_PORT GPIOC
#define BTN_PIN  GPIO_PIN_13
#define LED_PORT GPIOA
#define LED_PIN  GPIO_PIN_5
#endif
