/* blob_tracker.h - трэкінг каляровай плямы без ШІ, чысты C11.
 *
 * Уваход: кадр RGB565 (uint16_t на піксель), шырыня/вышыня ў пікселях.
 * Выхад: цэнтроід выбранай звязной кампаненты, плошча, рамка, стан.
 *
 * Гэта не драйвер камеры: кадр сюды прыносіць код захопу (FIFO, SPI-камера
 * ці тэст). Тут толькі апрацоўка, таму модуль правяраецца на хосте
 * сінтэтычнымі кадрамі (test_blob_tracker.c).
 */
#ifndef BLOB_TRACKER_H
#define BLOB_TRACKER_H

#include <stdbool.h>
#include <stdint.h>

/* Сетка пасля прарэжвання крокам step. Для кадра 160x120 і step=2 сетка
 * 80x60. Ліміты задаюць памер статычных буфераў метак: 128*96*2 = 24 КБ.
 * Памяншайце пад свой кадр, калі RAM шкада. */
#define TRACKER_MAX_GRID_W 80
#define TRACKER_MAX_GRID_H 60

typedef struct {
    /* Парог колеру на прыведзеных да 0..255 каналах. Чырвоная пляма:
     * r > r_min І r > g + margin І r > b + margin. Адносная ўмова
     * (margin) устойлівейшая да яркасці, чым абсалютныя g < const: пры
     * зацямненні ўсе каналы падаюць разам. */
    uint8_t r_min;
    uint8_t margin;
    /* Крок прарэжвання: 1, 2, 4... Апрацоўваецца кожны step-ы піксель
     * па абодвух восях, плошча ў адліках сеткі, не ў пікселях кадра. */
    uint8_t step;
    /* Плошча кампаненты ў адліках сеткі. acquire > keep: гістэрэзіс,
     * захоп стражайшы за ўтрыманне, інакш трэк смычэць на мяжы парога. */
    uint16_t min_area_acquire;
    uint16_t min_area_keep;
    uint16_t max_area; /* 0 = без верхняй межы */
    /* Колькі кадраў запар трэба для захопу і колькі пропускаў
     * цярпець да страты. */
    uint8_t acquire_frames;
    uint8_t lost_frames;
    /* Радыус варот вакол прадказанага цэнтра, пікселі кадра.
     * 0 = вароты выключаныя, выбіраецца самая вялікая кампанента. */
    uint16_t gate_radius_px;
} TrackerConfig;

typedef enum {
    TRACKER_NO_TARGET = 0, /* мэты няма, шукаем па ўсім кадры */
    TRACKER_ACQUIRING,     /* кандыдат ёсць, чакаем пацвярджэння кадрамі */
    TRACKER_TRACKING,      /* мэта захопленая */
    TRACKER_LOST           /* мэта была і прапала: адзін кадр гэтага стану,
                              далей NO_TARGET; прывад вырашае сам, што рабіць */
} TrackerState;

typedef struct {
    TrackerState state;
    bool found;          /* кампанента прынятая ў гэтым кадры */
    float cx, cy;        /* цэнтроід, пікселі зыходнага кадра */
    uint16_t area_grid;  /* плошча ў адліках сеткі */
    uint32_t area_px_est;/* ацэнка плошчы ў пікселях: area_grid * step^2 */
    uint16_t bbox_x0, bbox_y0, bbox_x1, bbox_y1; /* рамка, пікселі кадра */
    uint8_t miss_count;
} TrackResult;

typedef struct {
    TrackerConfig cfg;
    TrackerState state;
    float last_cx, last_cy; /* апошні прыняты цэнтр: вароты і прагноз */
    bool have_last;
    uint8_t hit_streak;
    uint8_t miss_count;
} BlobTracker;

void tracker_init(BlobTracker *t, const TrackerConfig *cfg);

/* Апрацаваць адзін кадр. frame: width*height пікселяў RGB565, радок за
 * радком без выраўноўвання. Вяртае false пры дрэнных аргументах ці
 * сетцы большай за ліміт; вынік пры гэтым не чапаецца. */
bool tracker_process(BlobTracker *t, const uint16_t *frame,
                     uint16_t width, uint16_t height, TrackResult *out);

/* Экспаненцыяльнае згладжванне: y += alpha * (x - y), alpha у (0,1].
 * Гэта НЕ фільтр Калмана: няма мадэлі хуткасці і каварыяцыі, ёсць толькі
 * кампраміс шум/спазненне. Спазненне на рампе прыкладна
 * (1-alpha)/alpha кадраў. Патрэбная хуткасць і прадказанне на затрымку -
 * бярыце Калмана з модуля 08. */
float ema_update(float y, float x, float alpha);

#endif /* BLOB_TRACKER_H */
