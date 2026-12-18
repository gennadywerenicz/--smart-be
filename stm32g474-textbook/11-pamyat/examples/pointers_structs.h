#ifndef POINTERS_STRUCTS_H
#define POINTERS_STRUCTS_H

#include <stddef.h>
#include <stdint.h>

/* Навучальная структура з раздзела 05. Раскладка залежыць ад ABI мэты:
 * на 32-бітнам MCU і 64-бітнам хосце sizeof/offsetof могуць разлічацца. */
struct wagon {
    uint8_t data[250];
    uint32_t seq;
    struct wagon *next;
};

/* Вярты лік вузлоў, але не болей limit. Абарона ад цыкла ў спісе. */
size_t wagon_count_limited(const struct wagon *head, size_t limit);

/* Шукае вузел па seq. Вяртае NULL, калі не знайдзены за limit крокаў. */
struct wagon *wagon_find_limited(struct wagon *head, uint32_t seq,
                                 size_t limit);

#endif
