#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"

/*
 * Telegram-бот Мозга. Працуе толькі калі ёсць інтэрнэт і зададзеныя
 * токен і chat ID у menuconfig. Ахова ад Telegram НЕ залежыць:
 * няма інцернета - сірэна і панэль працуюць, фота чакае ў FAT-хранілішче.
 *
 * Каманды бота спецыально абмежаваныя: /status, /vorota, /nasos_on,
 * /nasos_off, /svet_on, /svet_off. Охрану бот уключыць/выключыць НЕ можа:
 * тумблер на панэлі галоўнае, як у ТЗ.
 */

bool telegram_enabled(void);
esp_err_t telegram_send_text(const char *text);
esp_err_t telegram_send_photo(const uint8_t *jpeg, size_t len,
                              const char *caption);

/* Опросіць бота адзін раз. Вяртае радок каманды выгляду "/status"
 * у буфер cmd_out ці ESP_ERR_NOT_FOUND, калі каманд няма. */
esp_err_t telegram_poll_command(char *cmd_out, size_t cmd_out_len);
