#ifndef BOOTINFO_H
#define BOOTINFO_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "boot_config.h"

/*
 * Метаданныя загрузкі. Чыстая логіка без HAL: гэты файл аднолькава
 * збіраецца на хосце для тэстаў і ў bootloader/app на G474.
 *
 * Дзве копіі ляжаць на асобных старонках Flash. Абнаўленне заўсёды
 * піша НЕ тую копію, з якой толькі што прачыталі дзействуюшчяе
 * стан, з generation+1. Сціранне абеіх копій забаронена: страта
 * жыўлення ў сярэдзіне запісу остаўляе другую копію цэлай.
 */
#define BOOTINFO_MAGIC   0xB0071AF0UL
#define BOOTINFO_FORMAT  1U
#define BOOT_SLOT_NONE   0xFFU

typedef struct {
    uint32_t magic;
    uint16_t format;
    uint16_t header_size;       /* sizeof(bootinfo_t) */
    uint32_t generation;        /* расце пры кожнай запісу копіі */
    uint8_t confirmed_slot;     /* 0, 1 ці BOOT_SLOT_NONE */
    uint8_t pending_slot;       /* слот на выпрабаванні ці BOOT_SLOT_NONE */
    uint8_t pending_attempts;   /* стартаў pending без mark-valid */
    uint8_t last_failed_slot;   /* дыягностыка, не кіраванне */
    uint32_t image_size[2];     /* дакладная даўжыня вобраза, не памер слота */
    uint32_t image_crc32[2];    /* CRC32 роўна image_size байт */
    uint32_t image_version[2];  /* монотонная версія, напрыклад 0x00010203 */
    uint32_t min_version;       /* антыадкат пасля пацвярджэння */
    uint32_t flags;             /* зарезервіровано, пісаць 0 */
    uint32_t reserved[3];
    uint32_t crc32;             /* CRC32 усіх палёў да гэтага */
} bootinfo_t;

_Static_assert(sizeof(bootinfo_t) == 64U, "bootinfo layout is fixed");
_Static_assert((sizeof(bootinfo_t) % 8U) == 0U, "doubleword writes");

typedef enum {
    BOOT_DECISION_RUN_CONFIRMED = 0,
    BOOT_DECISION_RUN_PENDING,
    BOOT_DECISION_ROLLBACK,      /* pending ішчерпаў спробкі/біты */
    BOOT_DECISION_RECOVERY       /* запускаць нечяга, патрэбны сервіс */
} boot_decision_kind_t;

typedef struct {
    boot_decision_kind_t kind;
    uint8_t slot;                /* слот для запуску ці BOOT_SLOT_NONE */
    bool write_back;             /* стан змянлось, запісаць копію */
    bootinfo_t next;             /* стан пасля рашэння */
} boot_decision_t;

uint32_t boot_crc32(const void *data, size_t len);
uint32_t boot_crc32_update(uint32_t crc, const void *data, size_t len);

void bootinfo_init_empty(bootinfo_t *info);
bool bootinfo_is_valid(const bootinfo_t *info);
void bootinfo_seal(bootinfo_t *info); /* перашчытаць crc32 на месцы */

/* Выбраць дзействуюшчую копію. Вяртае індэкс 0/1 ці -1. */
int bootinfo_choose(const bootinfo_t copies[2], bootinfo_t *chosen);

/*
 * Рашэнне bootloader перад скачком.
 * image_ok[slot] bootloader вычысляе сам: даўжыня ў межах слота,
 * CRC роўна image_size байт, вектар MSP/Reset разумен, пры ўключённой
 * праверцы подпісу — подпіс верна. Чыстая логіка сюды не ходзіць у Flash.
 */
boot_decision_t bootinfo_decide(const bootinfo_t *info,
                                const bool image_ok[2]);

/* OTA успешно запісаў неакціўны слот: паставіць яго на выпрабаванне. */
bool bootinfo_stage_pending(bootinfo_t *info, unsigned slot,
                            uint32_t image_size, uint32_t image_crc32,
                            uint32_t image_version);

/* Дадатак прайшло самаправерку: pending становіцца confirmed. */
bool bootinfo_mark_valid(bootinfo_t *info);

#endif
