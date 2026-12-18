#pragma once

#include <stdbool.h>
#include <stdint.h>

/* Пошук цёмнай плямы без ШІ: парог, звязныя кампаненты, выбар па
 * плошчы і варотах вакол мінулага цэнтра. Дыстанцыю па плошчы
 * не абяцаем: без каліброўкі аб'екта і оптыкі гэта выдумка. */

typedef struct {
    bool found;
    float cx_px;
    float cy_px;
    uint32_t area_px;
} blob_result_t;

typedef struct {
    uint8_t threshold;      /* піксель цямнейшы за парог лічыцца плямай */
    uint32_t min_area_px;
    float gate_px;          /* радыус варот вакол мінулага цэнтра, 0 = без варот */
    float last_cx_px;
    float last_cy_px;
    bool have_last;
} blob_tracker_t;

void blob_tracker_init(blob_tracker_t *t, uint8_t threshold,
                       uint32_t min_area_px, float gate_px);
/* frame: grayscale, w*h байт, крок радка = w. */
blob_result_t blob_tracker_process(blob_tracker_t *t, const uint8_t *frame,
                                   int w, int h);
