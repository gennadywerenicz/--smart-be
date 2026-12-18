#pragma once

/*
 * Транспорт ESP-NOW для ўсіх трох блокаў.
 *
 * Галоўныя правілы, нарушенныя ў зыходным прыкладзе і іспраўленныя тут:
 *  1. Перад адпраўкой на канкрэтны MAC peer АБАВЯЗКОВА дадаецца
 *     праз esp_now_add_peer(), інакш esp_now_send() вяртае памылку.
 *  2. Callback прыёму нічога цяжкага не робіць: толькі кладзёт пакет
 *     у чарга. Сірэна, Telegram і фота апрацоўваюцца ў звычайнай задачы.
 *  3. Даўжыня і CRC пакета правяраюцца да таго, як да яго прыкоснулісь.
 */

#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "perimetr_protocol.h"

typedef struct {
    uint8_t mac[6];
    uint8_t len;
    uint8_t data[PERIMETR_MAX_PACKET];
} perimetr_rx_item_t;

/* Ініцыялізацыя ESP-NOW. Wi-Fi да гэтага моманту вузей павінен быць паднят
 * (STA ці AP), а channel павінен супадаць з каналам Wi-Fi.
 * recv_queue стварае выклікаючы код: элементы perimetr_rx_item_t. */
esp_err_t perimetr_espnow_init(uint8_t channel, QueueHandle_t recv_queue);

/* Дадаць peer, калі яго яшчэ няма. encrypt=true уключае шыфрованне
 * ESP-NOW ключом з Kconfig (CONFIG_PERIMETR_ESPNOW_LMK). */
esp_err_t perimetr_espnow_add_peer(const uint8_t mac[6], uint8_t channel,
                                   bool encrypt);

/* Адправіць гатовы пакет. Для broadcast mac = FF:FF:FF:FF:FF:FF. */
esp_err_t perimetr_espnow_send_raw(const uint8_t mac[6],
                                   const perimetr_packet_t *pkt, size_t len);

/* Сабраць і адправіць пакет адным выклікам. seq вядзе выклікаючы код. */
esp_err_t perimetr_espnow_send(const uint8_t mac[6], uint8_t type,
                               uint8_t src_id, uint8_t dst_id, uint16_t seq,
                               const void *payload, uint16_t payload_len);
