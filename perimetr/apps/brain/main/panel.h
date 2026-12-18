#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "esp_err.h"

/* Панэль Мозга на двух PCF8574:
 *  - 0x20: тумблеры і кнопкі, кантакт на GND, 0 = актыўна;
 *  - 0x21: святлодыёды, PCF8574 топіць ток, 0 = гарыць.
 * Тумблер - гэты стан, яго бачна вачыма. Кнопка - гэта дзеянне,
 * таму ў main.c кнопкі апрацоўваюцца па фронту, а не па ўзроўню. */

esp_err_t panel_init(void);

/* Прачытаць байт тумблераў/кнопак. false пры памылцы I2C. */
bool panel_read(uint8_t *value);

/* Зажечы святлодыёды па масцы LED_BIT_*: біт=1 В масцы = гарыць. */
esp_err_t panel_set_leds(uint8_t led_mask);

/* Сірэна асобным GPIO праз MOSFET. */
esp_err_t panel_siren_init(void);
void panel_siren_set(bool on);
