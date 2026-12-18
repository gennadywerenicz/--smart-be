#pragma once

#include <stdbool.h>
#include "esp_err.h"

/*
 * Локальная веб-старонка статуса. Толькі чытанне, без кіравання:
 * у зыходным прыкладзе любы ў локальной сеткі мог адкрыць вароты,
 * выключыць сірэну і ўбачыць пароль Wi-Fi і токен бота ў HTML.
 * Тут паролей на старонцы няма, а кіраванне - панэллю і ботам.
 */

typedef struct {
    bool guard_on;
    bool siren_allowed;
    bool wifi_connected;
    int node_count;
} web_status_t;

esp_err_t web_status_start(void);
void web_status_update(const web_status_t *status);
