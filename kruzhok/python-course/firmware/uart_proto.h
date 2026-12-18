#pragma once
#include <stddef.h>
#include <stdint.h>
/* Прыём радка да '\n': байт за байтам, тэрмінатар заўсёды на месцы.
   Вяртае 1, калі радок гатовы ў buf. Занадта доўгі радок скідаецца. */
typedef struct { char *buf; size_t cap; size_t len; int overflow; } line_rx_t;
static inline void line_rx_init(line_rx_t *r, char *buf, size_t cap) {
    r->buf = buf; r->cap = cap; r->len = 0; r->overflow = 0;
    if (cap) buf[0] = '\0';
}
static inline int line_rx_push(line_rx_t *r, char ch) {
    if (ch == '\r') return 0;
    if (ch == '\n') {
        if (r->cap) r->buf[r->len < r->cap ? r->len : r->cap - 1] = '\0';
        r->len = 0;
        int ov = r->overflow; r->overflow = 0;
        return ov ? -1 : 1; /* -1: радок быў даўжэйшы за буфер */
    }
    if (r->len + 1 < r->cap) { r->buf[r->len++] = ch; r->buf[r->len] = '\0'; }
    else r->overflow = 1;
    return 0;
}
/* JSON без float printf: ток у міліамперах цэлым лікам.
   {"i_ma":12500,"t":45} — Python дзеліць на 1000. Так не патрэбна
   падтрымка %f у newlib (на STM32 яна часта выключана дзеля памеру). */
int format_telemetry_json(char *out, size_t cap, int32_t current_ma, int32_t temp_c);
