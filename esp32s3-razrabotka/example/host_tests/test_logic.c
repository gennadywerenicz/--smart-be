#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../main/kalman_bearing.h"
#include "../main/vision_blob.h"

static uint8_t frame[160 * 120];

static void draw(int cx, int cy, int half_w, int half_h, uint8_t v)
{
    for (int y = cy - half_h; y <= cy + half_h; y++) {
        for (int x = cx - half_w; x <= cx + half_w; x++) {
            if (x >= 0 && x < 160 && y >= 0 && y < 120) {
                frame[y * 160 + x] = v;
            }
        }
    }
}

int main(void)
{
    blob_tracker_t t;
    blob_tracker_init(&t, 90, 40, 60.0f);

    /* Мэта і чужая пляма ў вугле: выбіраецца кампанента мэты па варотах. */
    memset(frame, 200, sizeof(frame));
    draw(80, 60, 6, 8, 30);
    draw(5, 5, 5, 5, 20);
    blob_result_t r = blob_tracker_process(&t, frame, 160, 120);
    assert(r.found && fabsf(r.cx_px - 80.0f) < 1.0f);
    assert(fabsf(r.cy_px - 60.0f) < 1.0f);

    /* Мэта з'ехала, вугал застаўся: вароты не даюць перахапіць. */
    memset(frame, 200, sizeof(frame));
    draw(90, 60, 6, 8, 30);
    draw(5, 5, 5, 5, 20);
    r = blob_tracker_process(&t, frame, 160, 120);
    assert(r.found && fabsf(r.cx_px - 90.0f) < 1.0f);

    /* Пусты кадр і шум меншы за min_area: не знойдзена. */
    memset(frame, 200, sizeof(frame));
    draw(80, 60, 2, 2, 30);
    r = blob_tracker_process(&t, frame, 160, 120);
    assert(!r.found);

    /* Дрэнныя аргументы не падаюць. */
    assert(!blob_tracker_process(&t, NULL, 160, 120).found);
    assert(!blob_tracker_process(&t, frame, 0, 120).found);

    /* Калман: мэта едзе ўправа 10 град/с, вымярэнні з шумам. */
    kalman_bearing_t k;
    kalman_bearing_init(&k, 20.0f, 0.25f);
    for (int i = 0; i < 50; i++) {
        float true_pan = -10.0f + 10.0f * i * 0.033f;
        kalman_bearing_predict(&k, 0.033f, 0.0f, 0.0f);
        kalman_bearing_update(&k, true_pan + ((i % 3) - 1) * 0.3f, 0.0f);
    }
    assert(fabsf(k.pan.rate_deg_s - 10.0f) < 3.0f);

    /* Гіраскоп: падстава павярнулася ўправа 30 град/с на 0,1 с,
     * пеленг нерухомай мэты ў кадры павінен сысці ўлева на 3 градусы. */
    kalman_bearing_t g;
    kalman_bearing_init(&g, 1.0f, 0.25f);
    kalman_bearing_update(&g, 0.0f, 0.0f);
    kalman_bearing_predict(&g, 0.1f, 30.0f, 0.0f);
    assert(fabsf(g.pan.angle_deg - (-3.0f)) < 0.01f);

    printf("all host tests passed\n");
    return 0;
}
