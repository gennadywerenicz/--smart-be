#pragma once

/*
 * Вока на ESP32-C3 + самая танная фотапастка.
 *
 * Алгарытм аўтара: PIR спрацаваў -> C3 адразу шле трывогу Мозгу ->
 * чакае, пакуль акціўносць PIR поўнасцю знікне, а пастка ў гэты час
 * піша фота і відзео -> адрубае жыўленне пасткі -> неспеша перадае
 * усе новыя файлы з SD Мозгу кавалкамі -> вяртае жыўленне -> спіць.
 *
 * Пінаў у C3 мала, карта чэсная:
 *  - прабуждзенне з глубокага сна: толькі GPIO0..5, таму PIR=3, тампер=4;
 *  - GPIO2,8,9 - strapping. GPIO8 аддан пад CS карты: у пакое CS высокі,
 *    гэта як раз тое, што трэба strapping-піну пры старце. GPIO9 - BOOT,
 *    ён ж кнопка прывязкі пасля старту. GPIO2 не трогаем;
 *  - GPIO18/19 - USB, не трогаем. GPIO20/21 - UART0, адданы пад LED і ключ шыны.
 */
#define EYE_PIR_GPIO        GPIO_NUM_3
#define EYE_TAMPER_GPIO     GPIO_NUM_4
#define EYE_BIND_GPIO       GPIO_NUM_9
#define EYE_LED_GPIO        GPIO_NUM_20

#define EYE_TRAP_POWER_GPIO GPIO_NUM_5   /* 1 = пастка ўключаная */
#define EYE_SD_POWER_GPIO   GPIO_NUM_1   /* 1 = SD жывіцца ад Вокі */
#define EYE_SD_BUS_EN_GPIO  GPIO_NUM_21  /* 1 = SPI-лініі SD падключаныя да Воку */

#define EYE_SD_SCK_GPIO     GPIO_NUM_6
#define EYE_SD_MOSI_GPIO    GPIO_NUM_7
#define EYE_SD_MISO_GPIO    GPIO_NUM_10
#define EYE_SD_CS_GPIO      GPIO_NUM_8

#define EYE_BATTERY_ADC_CHANNEL ADC_CHANNEL_0  /* GPIO0, дзельнік 1:2 */

/* Цішыня PIR, пасля якой лічым, што акціўносць закончылась.
 * Пастка павінна ўспець дапісаць відзео: ставь з запасам пад сваю мадэль. */
#define EYE_PIR_QUIET_MS       15000
/* Межа чакання акціўнасці: вор не павінен трымаць Вока вечна. */
#define EYE_PIR_MAX_WAIT_MS    (10 * 60 * 1000)
#define EYE_TRAP_WRITE_WAIT_MS 3000
#define EYE_HEARTBEAT_S        (6 * 3600)
#define EYE_FILE_WINDOW        16
#define EYE_FILE_MAX_ROUNDS    5
/* Межа памеру аднаго файла да перадаче. Відзео болей гэтага застанеца
 * на карце: па ESP-NOW яно шло б часамі і с'ело батарэі. */
#define EYE_FILE_MAX_SIZE      (16 * 1024 * 1024)
