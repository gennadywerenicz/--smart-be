#ifndef G474_BUS_MAP_H
#define G474_BUS_MAP_H

#include <stdint.h>

/* Навучальная классіфікацыя дыяпазонаў STM32G474RE з раздзела 06.
 * Гэта не замена RM0440: налічые перыферыі залежыць ад корпуса,
 * а reserved-дыры ўнутры шырокіх вобласцяў тут не дэталізірованы. */
typedef enum {
    G474_REGION_BOOT_ALIAS = 0,
    G474_REGION_FLASH,
    G474_REGION_CCM_BASE,
    G474_REGION_SRAM1,
    G474_REGION_SRAM2,
    G474_REGION_CCM_ALIAS,
    G474_REGION_APB1,
    G474_REGION_APB2,
    G474_REGION_AHB1,
    G474_REGION_AHB2_GPIO,
    G474_REGION_AHB2_ANALOG,
    G474_REGION_EXTERNAL,
    G474_REGION_FSMC_QSPI_REGS,
    G474_REGION_PPB,
    G474_REGION_RESERVED_OR_OTHER
} g474_region_t;

g474_region_t g474_classify_address(uint32_t address);

/* DMA у CCM G474 дапушчальны праз alias пасля SRAM2, але не па базаваму
 * адрасу 0x10000000. Функцыя правярае толькі адрасную вобласць. */
int g474_dma_address_plausible(uint32_t address);

#endif
