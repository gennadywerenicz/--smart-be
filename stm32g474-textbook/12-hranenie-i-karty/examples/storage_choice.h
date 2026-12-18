#pragma once

#include <stdbool.h>

typedef enum {
    STORAGE_RAM,
    STORAGE_NVS,
    STORAGE_FILESYSTEM,
    STORAGE_EFUSE,
    STORAGE_SD_HOST,
    STORAGE_SPI_SLAVE
} storage_choice_t;

/* Выбар хранілішча па тром пытанням з раздзела 01. */
storage_choice_t storage_choose(bool survive_power_off,
                                bool small_named_values,
                                bool irreversible);

/* SD-інтэрфейс: прытворяцца картай для пасткі ўмее толькі SPI slave. */
storage_choice_t sd_interface_choose(bool pretend_to_be_card,
                                     bool need_fast_own_card);
