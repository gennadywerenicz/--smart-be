#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"
#include "perimetr_protocol.h"

/*
 * Прыём фота кавалкамі па ESP-NOW з дазапросам страцянных.
 *
 * Радзіо губляе пакеты. Гэта не аварыя, гэта норма. Таму:
 *  - Вока шле кавалкі вокнамі і чакае;
 *  - Мозг вядзе бітовую карту прынятых кавалкаў;
 *  - па PHOTO_END Мозг адказвае NACK са спісам страцянных;
 *  - Вока дасылае толькі іх, да трох раундаў;
 *  - у канцы CRC32 усяго файла правярае, што JPEG не біты.
 * Без гэтага, як у зыходным прыкладзе, кожнае дзесятае фота прыходзіло б
 * з дыркамі і не адкрывалось.
 */

typedef enum {
    PHOTO_RX_IDLE,
    PHOTO_RX_RECEIVING,
    PHOTO_RX_COMPLETE,
    PHOTO_RX_FAILED,
} photo_rx_state_t;

esp_err_t photo_rx_begin(uint8_t eye_id, const perimetr_photo_begin_t *begin);
void photo_rx_chunk(const perimetr_photo_chunk_t *chunk, uint16_t payload_len);

/* Пасля PHOTO_END: заполніць NACK. Вярты лік страцянных кавалкаў.
 * 0 страцянных + верны CRC32 = фота гатовае, глядзі photo_rx_data(). */
int photo_rx_finish(perimetr_photo_nack_t *nack_out);

photo_rx_state_t photo_rx_state(void);
const uint8_t *photo_rx_data(size_t *len);
uint8_t photo_rx_eye_id(void);
void photo_rx_reset(void);
