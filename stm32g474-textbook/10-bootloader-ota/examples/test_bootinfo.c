#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "bootinfo.h"

static bootinfo_t confirmed_a(void)
{
    bootinfo_t info;
    bootinfo_init_empty(&info);
    info.confirmed_slot = 0U;
    info.image_size[0] = 100000U;
    info.image_crc32[0] = 0x11111111UL;
    info.image_version[0] = 100U;
    info.min_version = 100U;
    bootinfo_seal(&info);
    return info;
}

int main(void)
{
    /* Вядомы вектар CRC32. */
    assert(boot_crc32("123456789", 9U) == 0xCBF43926UL);

    bootinfo_t info = confirmed_a();
    assert(bootinfo_is_valid(&info));
    info.image_size[0] ^= 1U;
    assert(!bootinfo_is_valid(&info)); /* CRC ловіць парчу метаданных */

    /* Выбар копіі: цэлая старая лепей бітой новай. */
    bootinfo_t copies[2];
    copies[0] = confirmed_a();
    copies[0].generation = 7U;
    bootinfo_seal(&copies[0]);
    copies[1] = copies[0];
    copies[1].generation = 8U;
    copies[1].crc32 ^= 0xFFU; /* аборванная запіс другі копіі */
    bootinfo_t chosen;
    assert(bootinfo_choose(copies, &chosen) == 0);
    assert(chosen.generation == 7U);

    /* Пакаленне праз перапаўненне uint32. */
    copies[0].generation = 0xFFFFFFFEUL;
    bootinfo_seal(&copies[0]);
    copies[1] = copies[0];
    copies[1].generation = 1U;
    bootinfo_seal(&copies[1]);
    assert(bootinfo_choose(copies, &chosen) == 1);

    /* Абедзве копіі бітые: чэсны recovery, а не гаданне па слотах. */
    copies[0].magic = 0U;
    copies[1].magic = 0U;
    assert(bootinfo_choose(copies, &chosen) == -1);

    /* Падтверждзённы слот запускаецца без запісу bootinfo. */
    info = confirmed_a();
    bool ok[2] = {true, false};
    boot_decision_t d = bootinfo_decide(&info, ok);
    assert(d.kind == BOOT_DECISION_RUN_CONFIRMED && d.slot == 0U);
    assert(!d.write_back);

    /* OTA ставіць B на выпрабаванне; актыўны A перазапісаць нельга. */
    assert(!bootinfo_stage_pending(&info, 0U, 90000U, 1U, 101U));
    assert(!bootinfo_stage_pending(&info, 1U, 90000U, 1U, 99U));
    assert(bootinfo_stage_pending(&info, 1U, 90000U, 0x22222222UL, 101U));

    /* Тры старту pending без mark-valid, чацвёртае рашэнне — адкат. */
    ok[1] = true;
    for (unsigned attempt = 1U; attempt <= BOOT_MAX_ATTEMPTS; attempt++) {
        d = bootinfo_decide(&info, ok);
        assert(d.kind == BOOT_DECISION_RUN_PENDING && d.slot == 1U);
        assert(d.write_back && d.next.pending_attempts == attempt);
        info = d.next;
    }
    d = bootinfo_decide(&info, ok);
    assert(d.kind == BOOT_DECISION_ROLLBACK && d.slot == 0U);
    assert(d.next.pending_slot == BOOT_SLOT_NONE);
    assert(d.next.last_failed_slot == 1U);

    /* Біты pending адкатываецца адразу, не траця спробкі. */
    info = confirmed_a();
    assert(bootinfo_stage_pending(&info, 1U, 90000U, 2U, 101U));
    ok[1] = false;
    d = bootinfo_decide(&info, ok);
    assert(d.kind == BOOT_DECISION_ROLLBACK && d.slot == 0U);

    /* Mark-valid пасля самаправеркі: B пацверджаны, пол версіі паднят,
     * паўторны mark-valid запісу не патрабуе. */
    info = confirmed_a();
    assert(bootinfo_stage_pending(&info, 1U, 90000U, 2U, 101U));
    assert(bootinfo_mark_valid(&info));
    assert(info.confirmed_slot == 1U && info.min_version == 101U);
    assert(!bootinfo_mark_valid(&info));
    assert(!bootinfo_stage_pending(&info, 0U, 90000U, 3U, 100U));

    /* Нечяга запускаць: recovery. */
    bootinfo_init_empty(&info);
    bool none_ok[2] = {false, false};
    d = bootinfo_decide(&info, none_ok);
    assert(d.kind == BOOT_DECISION_RECOVERY && d.slot == BOOT_SLOT_NONE);

    puts("test_bootinfo: OK");
    return 0;
}
