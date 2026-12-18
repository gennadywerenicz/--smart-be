#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "esp_err.h"
#include "perimetr_protocol.h"

/*
 * Прыём файла з SD фотапасткі ад Вокі на C3.
 *
 * Відзео ў PSRAM цалкам не кладзём: кавалкі пішуцца патоково ў FAT
 * па свайму зрушэнню, бітовая карта памятае прынятыя, страцянныя
 * дазапрашываюцца NACK-ом. У канцы CRC32 файла сверяецца чытаннем.
 */

esp_err_t file_rx_begin(uint8_t eye_id, const perimetr_file_begin_t *begin);
void file_rx_chunk(const perimetr_file_chunk_t *chunk, uint16_t payload_len);

/* Пасля FILE_END: заполніць NACK. 0 = файл прыняты цалкам і CRC верны,
 * >0 = столькі кавалкаў згублена, <0 = памылка. */
int file_rx_finish(perimetr_file_nack_t *nack_out);

bool file_rx_is_photo(void);
const char *file_rx_path(void);
uint8_t file_rx_eye_id(void);
void file_rx_reset(void);
