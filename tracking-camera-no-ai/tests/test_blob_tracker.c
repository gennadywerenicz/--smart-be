/* test_blob_tracker.c - хост-тэсты на сінтэтычных кадрах.
 * Зборка: gcc -std=c11 -Wall -Wextra -Werror test_blob_tracker.c blob_tracker.c -o /tmp/test_blob && /tmp/test_blob
 */
#include "blob_tracker.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define W 160
#define H 120
static uint16_t frame[W * H]; /* RGB565: 160*120*2 = 38400 байт */

static int failures;
#define CHECK(cond) do { \
    if (!(cond)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); failures++; } \
} while (0)

static uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b)
{
    return (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
}

static void fill(uint16_t color) { for (int i = 0; i < W * H; i++) frame[i] = color; }

static void rect(int x0, int y0, int x1, int y1, uint16_t color)
{
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            frame[y * W + x] = color;
}

static TrackerConfig cfg_default(void)
{
    TrackerConfig c = {
        .r_min = 100, .margin = 40, .step = 2,
        .min_area_acquire = 25, .min_area_keep = 12, .max_area = 0,
        .acquire_frames = 2, .lost_frames = 3, .gate_radius_px = 40,
    };
    return c;
}

int main(void)
{
    const uint16_t RED = rgb565(220, 40, 40);
    const uint16_t GRAY = rgb565(200, 200, 200);
    const uint16_t BG = rgb565(30, 60, 90);
    BlobTracker t;
    TrackResult r;
    TrackerConfig cfg = cfg_default();

    /* 1. Адна пляма: цэнтроід і плошча з улікам кроку 2.
     * Прамавугольнік 40..59 x 30..49: цэнтр 49.5/39.5, адлікаў 10x10=100,
     * ацэнка плошчы 100*4=400 пікселяў. */
    tracker_init(&t, &cfg);
    fill(BG); rect(40, 30, 59, 49, RED);
    CHECK(tracker_process(&t, frame, W, H, &r));
    CHECK(r.found && r.state == TRACKER_ACQUIRING);
    CHECK(fabsf(r.cx - 49.0f) < 1.5f && fabsf(r.cy - 39.0f) < 1.5f);
    CHECK(r.area_grid == 100 && r.area_px_est == 400);
    CHECK(tracker_process(&t, frame, W, H, &r));
    CHECK(r.state == TRACKER_TRACKING); /* другі кадр пацвердзіў захоп */

    /* 2. Дзве плямы: без мінулага цэнтра бярэцца большая, у трэкінгу
     * вароты не даюць увесці трэк на чужую вялікую пляму збоку. */
    fill(BG); rect(40, 30, 59, 49, RED); rect(110, 30, 149, 69, RED);
    CHECK(tracker_process(&t, frame, W, H, &r));
    CHECK(r.found && r.cx < 60.0f); /* засталіся на сваім, хоць чужая большая */

    /* 3. Шэрае і белае не чырвонае: адносны парог margin. */
    tracker_init(&t, &cfg);
    fill(GRAY);
    CHECK(tracker_process(&t, frame, W, H, &r));
    CHECK(!r.found && r.state == TRACKER_NO_TARGET);

    /* 4. Шум-крышкі меншыя за min_area не захопліваюцца. */
    fill(BG);
    for (int i = 0; i < 40; i++) frame[(i * 37) % (W * H)] = RED;
    CHECK(tracker_process(&t, frame, W, H, &r));
    CHECK(!r.found);

    /* 5. Гістэрэзіс плошчы і страта: пляма сціснулася ніжэй за acquire, але вышэй за
     * keep - трэк жывы; знікла - LOST пасля lost_frames, затым NO_TARGET. */
    tracker_init(&t, &cfg);
    fill(BG); rect(40, 30, 59, 49, RED);
    tracker_process(&t, frame, W, H, &r);
    tracker_process(&t, frame, W, H, &r);
    CHECK(r.state == TRACKER_TRACKING);
    fill(BG); rect(44, 34, 51, 41, RED); /* 4x4=16 адлікаў: <25, але >=12 */
    CHECK(tracker_process(&t, frame, W, H, &r));
    CHECK(r.found && r.state == TRACKER_TRACKING);
    fill(BG);
    tracker_process(&t, frame, W, H, &r);
    tracker_process(&t, frame, W, H, &r);
    CHECK(r.state == TRACKER_TRACKING && !r.found); /* цярпім пропускі */
    tracker_process(&t, frame, W, H, &r);
    CHECK(r.state == TRACKER_LOST);
    tracker_process(&t, frame, W, H, &r);
    CHECK(r.state == TRACKER_NO_TARGET);

    /* 6. Дрэнныя аргументы і занадта вялікая сетка. */
    CHECK(!tracker_process(&t, NULL, W, H, &r));
    TrackerConfig big = cfg; big.step = 1;
    tracker_init(&t, &big);
    CHECK(!tracker_process(&t, frame, W, H, &r)); /* 160 > TRACKER_MAX_GRID_W */

    /* 7. EMA: сыходзіцца, але адстае на рампе - гэта не Калман. */
    float y = 0.0f;
    for (int i = 0; i < 50; i++) y = ema_update(y, 100.0f, 0.3f);
    CHECK(fabsf(y - 100.0f) < 0.1f);

    if (failures == 0) printf("all tests passed\n");
    return failures ? 1 : 0;
}
