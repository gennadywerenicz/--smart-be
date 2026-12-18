#pragma once
#include "esp_err.h"

/* Ініцыялізаваць ADC1 па нумару GPIO, напрыклад GPIO1 на ESP32-S3. */
esp_err_t eye_adc_init(int gpio_num);
/* Прачытаць сыры адшчёт; міллівольты патрабуюць каліброўкі і дзельніка. */
esp_err_t eye_adc_read_raw(int *out_raw);
