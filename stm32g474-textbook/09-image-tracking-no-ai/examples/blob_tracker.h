/* blob_tracker.h - трэкінг каляровай плямы без ШІ, чысты C11.
 *
 * Уваход: кадр RGB565 (uint16_t на піксель), шырыня/высота ў пікселях.
 * Выхад: цэнтроід выбранной связной кампаненты, плошчадь, рамка, стан.
 *
 * Гэта не драйвер камеры: кадр сюды прыносіт код захопу (FIFO, SPI-камера
 * ці тэст). Тут толькі апрацоўка, таму модуль правяраецца на хосце
 * сінтэтычнымі кадрамі (test_blob_tracker.c).
 */
#ifndef BLOB_TRACKER_H
#define BLOB_TRACKER_H

#include <stdbool.h>
#include <stdint.h>

/* Сеткка пасля прарежывання крокам step. Для кадра 160x120 і step=2 сеткка
 * 80x60. Ліміты задаюць памер статыческіх буфераў пазнак: 128*96*2 = 24 КБ.
 * Уменьшайце пад свой кадр, калі RAM жалко. */
#define TRACKER_MAX_GRID_W 128
#define TRACKER_MAX_GRID_H 96

typedef struct {
    /* Парог колеры на прыведзённых да 0..255 каналах. Краснае пляма:
     * r > r_min І r > g + margin І r > b + margin. Адноснае ўмова
     * (margin) устойчывяе да яркасці, чым абсолютныя g < const: пры
     * зацемненні ўсе каналы падаюць разам. */
    uint8_t r_min;
    uint8_t margin;
    /* Крок прарежывання: 1, 2, 4... Апрацоўваецца кожны step-й піксель
     * па абедзвюм восям, плошчадь у адшчётах сетккі, не ў пікселях кадра. */
    uint8_t step;
    /* Плошчадь кампаненты ў адшчётах сетккі. acquire > keep: гістэрэзіс,
     * захоп строже ўтрымання, інакш трек торгаецца на мяжы парога. */
    uint16_t min_area_acquire;
    uint16_t min_area_keep;
    uint16_t max_area; /* 0 = без верхняга межы */
    /* Колькі кадраў запар трэба для захопу і колькі прапускаў
     * церпець да страты. */
    uint8_t acquire_frames;
    uint8_t lost_frames;
    /* Радзіус варот вакол перадсказаннага цэнтра, пікселі кадра.
     * 0 = вароты выключаныя, выбіраецца самая большая кампанента. */
    uint16_t gate_radius_px;
} TrackerConfig;

typedef enum {
    TRACKER_NO_TARGET = 0, /* мэты няма, шукаем па ўсяму кадру */
    TRACKER_ACQUIRING,     /* кандзідат ёсць, чакаем пацвярджэння кадрамі */
    TRACKER_TRACKING,      /* мэта захвачена */
    TRACKER_LOST           /* мэта была і знікла: адзін кадр гэтага стану,
                              далей NO_TARGET; прывад вырашае сам, што рабіць */
} TrackerState;

typedef struct {
    TrackerState state;
    bool found;          /* кампанента прынятая ў гэтым кадры */
    float cx, cy;        /* цэнтроід, пікселі зыходнага кадра */
    uint16_t area_grid;  /* плошчадь у адшчётах сетккі */
    uint32_t area_px_est;/* ацэнка плошчадзі ў пікселях: area_grid * step^2 */
    uint16_t bbox_x0, bbox_y0, bbox_x1, bbox_y1; /* рамка, пікселі кадра */
    uint8_t miss_count;
} TrackResult;

typedef struct {
    TrackerConfig cfg;
    TrackerState state;
    float last_cx, last_cy; /* апошні прыняты цэнтр: вароты і прогноз */
    bool have_last;
    uint8_t hit_streak;
    uint8_t miss_count;
} BlobTracker;

void tracker_init(BlobTracker *t, const TrackerConfig *cfg);

/* Апрацаваць адзін кадр. frame: width*height пікселей RGB565, радок за
 * радком без выраўнівання. Вяртае false пры дрэнных аргументах ці
 * сеткке болей ліміту; вынік пры гэтым не трогаецца. */
bool tracker_process(BlobTracker *t, const uint16_t *frame,
                     uint16_t width, uint16_t height, TrackResult *out);

/* Экспоненцыальнае згладжванне: y += alpha * (x - y), alpha у (0,1].
 * Гэта НЕ фільтр Калмана: няма мадэлі хуткасці і каварыяцыі, ёсць толькі
 * компромісс шум/запаздыванне. Запаздыванне на рампе прыкладна
 * (1-alpha)/alpha кадраў. Патрэбная хуткасць і прадказанне на затрымку -
 * беріце Калмана з модуля 08. */
float ema_update(float y, float x, float alpha);

#endif /* BLOB_TRACKER_H */
