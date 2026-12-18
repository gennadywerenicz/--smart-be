#pragma once
#include <stddef.h>
#include "esp_err.h"

esp_err_t eye_spi_init(int cs_gpio, int mosi_gpio, int sclk_gpio, int miso_gpio);
/* Прыняць да capacity байт праз унутраны DMA-буфер і скапіраваць у PSRAM.
 * out_len атрымлівае фактычны лік байт з trans_len. */
esp_err_t eye_spi_receive_to_psram(size_t capacity, size_t *out_len);
