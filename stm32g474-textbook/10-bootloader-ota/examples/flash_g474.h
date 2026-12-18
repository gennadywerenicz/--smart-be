#ifndef FLASH_G474_H
#define FLASH_G474_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "bootinfo.h"

/* Мэцевыя аперацыі Flash для G474RE у dual-bank карце boot_config.h.
 * Усе функцыі вяртаюць false пры любы памылцы HAL і заўсёды спрабуюцца
 * зноў закрыць Flash. Памылкі не глотаюцца. */
bool flash_g474_dual_bank_active(void);

int flash_g474_read_bootinfo(bootinfo_t *chosen); /* індэкс копіі ці -1 */
bool flash_g474_write_bootinfo(const bootinfo_t *next);
bool flash_g474_mark_valid(void);

bool flash_g474_erase_slot(unsigned slot);
bool flash_g474_write_slot_chunk(unsigned slot, uint32_t offset,
                                 const uint8_t *data, size_t len);
bool flash_g474_image_ok(unsigned slot, const bootinfo_t *info);
bool flash_g474_stage_pending(unsigned slot, uint32_t image_size,
                              uint32_t image_crc32, uint32_t image_version);

#endif
