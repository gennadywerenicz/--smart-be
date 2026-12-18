#pragma once

#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"

/*
 * Фота наўпрост у PSRAM.
 *
 * Камера OV2640/OV5640 аддаёт гатовы JPEG, драйвер кладзёт яго
 * у frame buffer у PSRAM (CAMERA_FB_IN_PSRAM). Адтуль кавалкі сыходзяць
 * Мозгу па ESP-NOW. SD-карты, файловой сістэмы і чужой фотапасткі
 * у гэтай цепочке няма наогул.
 *
 * Цана рашэння чэсна: свая камера азначае свой аб'екціў, сваю
 * ІК-падсветку для ночы і свой корпус. Чужая фотапастка ўсё гэта
 * давала гатовым, але яе SD нельга было надзейна дзяліць.
 */

/* Зрабіць здымак. out_buf указывае ў PSRAM frame buffer,
 * освобождаць толькі праз camera_photo_release(). */
esp_err_t camera_photo_capture(const uint8_t **out_buf, size_t *out_len);
void camera_photo_release(void);
