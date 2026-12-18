/*
 * Скелет bootloader для Nucleo-G474RE, карта boot_config.h.
 * Board hooks задае праект: тактаванне, бяспечныя выхады, UART
 * аднаўлення і watchdog. Гэта не гатовая прашыўка: SystemClock,
 * піны і паліціка recovery залежаць ад платы.
 */
#include <stdbool.h>
#include <stdint.h>

#include "boot_config.h"
#include "bootinfo.h"
#include "flash_g474.h"
#include "stm32g4xx_hal.h"

extern void board_clock_init(void);
extern void board_outputs_safe(void);
extern void board_recovery_mode(void); /* не вяртаецца */
extern void board_watchdog_start(void);
extern void board_watchdog_feed(void);

static void jump_to_app(unsigned slot)
{
    uint32_t base = slot == 0U ? SLOT_A_ADDR : SLOT_B_ADDR;
    uint32_t msp = *(const volatile uint32_t *)(uintptr_t)base;
    uint32_t reset = *(const volatile uint32_t *)(uintptr_t)(base + 4U);

    __disable_irq();
    SysTick->CTRL = 0U;
    SysTick->LOAD = 0U;
    SysTick->VAL = 0U;
    for (unsigned i = 0U; i < 8U; i++) {
        NVIC->ICER[i] = 0xFFFFFFFFUL; /* забараніць перарывання */
        NVIC->ICPR[i] = 0xFFFFFFFFUL; /* скінуць pending */
    }
    (void)HAL_RCC_DeInit();
    (void)HAL_DeInit();

    /* VTOR да змены MSP: база слота выроўнена на старонку 2 KiB,
     * гэтага дастаткова для табліцы вектараў дадатка. */
    SCB->VTOR = base;
    __DSB();
    __ISB();
    __set_MSP(msp);
    ((void (*)(void))(uintptr_t)reset)();

    board_recovery_mode();
}

int main(void)
{
    (void)HAL_Init();
    board_clock_init();
    board_outputs_safe();

    /* IWDG пасля запуску спыніць нельга. Калі bootloader яго
     * уключыў, дадатак абавязано карміць яго з першых радкоў і
     * перыяд абавязаны пакрываць праверку CRC і старт дадатка. */
    board_watchdog_start();

    if (!flash_g474_dual_bank_active()) {
        /* Карта модуля разлічна на DBANK=1. Пры DBANK=0 старонка
         * 4 KiB і адрасы/нумары старонак іншыя: не гадаем, recovery. */
        board_recovery_mode();
    }

    bootinfo_t info;
    if (flash_g474_read_bootinfo(&info) < 0) {
        board_recovery_mode();
    }

    bool image_ok[2] = {
        flash_g474_image_ok(0U, &info),
        flash_g474_image_ok(1U, &info),
    };
    board_watchdog_feed();

    boot_decision_t decision = bootinfo_decide(&info, image_ok);
    if (decision.write_back &&
        !flash_g474_write_bootinfo(&decision.next)) {
        /* Не смоглі запісаць спробку/адкат: pending без уліку спробок
         * запускаць нельга, інакш біты вобраз зацыкліцца назаўсёды. */
        board_recovery_mode();
    }
    if (decision.kind == BOOT_DECISION_RECOVERY) {
        board_recovery_mode();
    }

    board_watchdog_feed();
    jump_to_app(decision.slot);
    board_recovery_mode();
    return 0;
}
