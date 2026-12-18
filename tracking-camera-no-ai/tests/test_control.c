/* Хост-тэсты контуру: gcc -std=c11 -Wall -Wextra -Werror \
 *   test_control.c ../firmware/control.c -I../firmware -o /tmp/test_control */
#include "control.h"

#include <stdio.h>
#include <stdlib.h>

static int failures;
#define CHECK(cond) do { \
    if (!(cond)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); failures++; } \
} while (0)

int main(void)
{
    TrackControl c;

    /* Мэта ў цэнтры: галава стаіць. */
    control_init(&c);
    for (int i = 0; i < 20; i++)
        control_update(&c, 80.0f, 60.0f, 160, 120, 55.0f, 0.05f, i * 50);
    CHECK(abs(c.pan_mdeg) < 500);
    CHECK(abs(c.tilt_mdeg) < 500);

    /* Мэта правей і ніжэй за цэнтр: pan і tilt сыходзяць у плюс (знакі +1). */
    control_init(&c);
    for (int i = 0; i < 20; i++)
        control_update(&c, 120.0f, 90.0f, 160, 120, 55.0f, 0.05f, i * 50);
    CHECK(c.pan_mdeg > 3000);
    CHECK(c.tilt_mdeg > 3000);
    CHECK(c.pan_mdeg <= 70000);
    CHECK(c.tilt_mdeg <= 40000);

    /* Адзін кадр не скача больш за ліміт кроку. */
    control_init(&c);
    control_update(&c, 159.0f, 119.0f, 160, 120, 55.0f, 0.05f, 0);
    CHECK(abs(c.pan_mdeg) <= 12000);
    CHECK(abs(c.tilt_mdeg) <= 12000);

    /* Рухомая мэта: Калман ацэньвае хуткасць, пазіцыя не адстае
     * на ўсю затрымку, як EMA. */
    control_init(&c);
    float cx = 40.0f;
    for (int i = 0; i < 30; i++) {
        control_update(&c, cx, 60.0f, 160, 120, 55.0f, 0.05f, i * 50);
        cx += 2.0f; /* 40 пікселяў/с */
    }
    CHECK(c.x.vel > 25.0f && c.x.vel < 55.0f);
    CHECK(c.x.pos > cx - 8.0f);

    /* Страта: кароткая трымае пазіцыю, доўгая вяртае ў цэнтр. */
    control_init(&c);
    for (int i = 0; i < 20; i++)
        control_update(&c, 120.0f, 60.0f, 160, 120, 55.0f, 0.05f, i * 50);
    int32_t held = c.pan_mdeg;
    control_no_target(&c, 950 + 500);
    CHECK(c.pan_mdeg == held);
    for (int i = 0; i < 50; i++)
        control_no_target(&c, 950 + 2000 + i * 50);
    CHECK(c.pan_mdeg == 0);
    CHECK(!c.have_target);

    /* Дрэнныя аргументы не ламаюць стан. */
    control_init(&c);
    CHECK(!control_update(&c, 80.0f, 60.0f, 0, 120, 55.0f, 0.05f, 0));
    CHECK(c.pan_mdeg == 0);

    if (failures == 0)
        printf("test_control: all OK\n");
    return failures ? 1 : 0;
}
