#ifndef BOOT_CONFIG_H
#define BOOT_CONFIG_H

/*
 * Навучальная карта STM32G474RE, 512 KiB Flash.
 *
 * Асноўная канфігурацыя модуля: DBANK=1 (dual-bank), старонка 2 KiB,
 * два банка па 256 KiB. Перад выкарыстаннем праверыць фактычны
 * option byte DBANK на сваёй плаце: пры DBANK=0 старонка 4 KiB і гэтая
 * карта непріменіма без перашчёта (см. README модуля).
 *
 * Слоты спецыально роўныя: вобраз, сабранны для A, абавязаны ўлязаць у B.
 */
#define BOOT_FLASH_BASE          0x08000000UL
#define BOOT_FLASH_SIZE          0x00080000UL /* 512 KiB */
#define BOOT_BANK_SIZE           0x00040000UL /* 256 KiB */
#define BOOT_PAGE_SIZE           0x00000800UL /* 2 KiB, dual-bank */

#define BOOTLOADER_ADDR          0x08000000UL
#define BOOTLOADER_SIZE          0x00008000UL /* 32 KiB, bank 1 pages 0..15 */

#define BOOTINFO_A_ADDR          0x08008000UL /* bank 1 page 16 */
#define BOOTINFO_B_ADDR          0x08008800UL /* bank 1 page 17 */
#define BOOTINFO_PAGE_SIZE       BOOT_PAGE_SIZE
/* Старонкі 18..19 (0x08009000..0x08009FFF) зарезервірованы пад
 * налады дадатка; bootloader іх не кранае. */

#define SLOT_A_ADDR              0x0800A000UL
#define SLOT_A_SIZE              0x00036000UL /* 216 KiB, да канца bank 1 */
#define SLOT_B_ADDR              0x08040000UL
#define SLOT_B_SIZE              0x00036000UL /* 216 KiB, пачатак bank 2 */
/* Хвост bank 2 0x08076000..0x0807FFFF (40 KiB) — рэзерв/журнал.
 * Ён не ўваходзіць у слот менавіта дзеля роўнасці A і B. */

#define BOOT_MAX_ATTEMPTS        3U
#define BOOT_IMAGE_MIN_SIZE      8U /* як мінімум MSP + Reset_Handler */

/* RAM G474RE: SRAM1 80 KiB + SRAM2 16 KiB непрерыўны з 0x20000000;
 * CCM 32 KiB з 0x10000000 стэкам дадатка ў гэтым прыкладзе не лічыцца. */
#define BOOT_RAM_BASE            0x20000000UL
#define BOOT_RAM_END             0x20018000UL /* не ўключаючы */

_Static_assert((SLOT_A_ADDR % BOOT_PAGE_SIZE) == 0U, "slot A page align");
_Static_assert((SLOT_B_ADDR % BOOT_PAGE_SIZE) == 0U, "slot B page align");
_Static_assert(SLOT_A_SIZE == SLOT_B_SIZE, "slots must be equal");
_Static_assert(SLOT_A_ADDR + SLOT_A_SIZE == BOOT_FLASH_BASE + BOOT_BANK_SIZE,
               "slot A ends at bank 1 end");
_Static_assert(SLOT_B_ADDR + SLOT_B_SIZE <= BOOT_FLASH_BASE + BOOT_FLASH_SIZE,
               "slot B inside flash");

static inline unsigned boot_slot_bank(unsigned slot)
{
    return slot == 0U ? 1U : 2U; /* HAL FLASH_BANK_1 / FLASH_BANK_2 */
}

static inline unsigned boot_slot_first_page(unsigned slot)
{
    /* Нумар старонкі ўнутры свайго банка для HAL_FLASHEx_Erase. */
    return slot == 0U
        ? (unsigned)((SLOT_A_ADDR - BOOT_FLASH_BASE) / BOOT_PAGE_SIZE)
        : 0U;
}

static inline unsigned boot_slot_page_count(void)
{
    return (unsigned)(SLOT_A_SIZE / BOOT_PAGE_SIZE);
}

#endif
