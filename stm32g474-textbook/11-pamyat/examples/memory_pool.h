/* Статычны пул блокаў фіксаванага памеру.
 * Дзецермінірованная замена malloc для саобшчені/пакетаў:
 * выдзеленне і освобождзенне за канстантны час, фрагментацыі няма,
 * адмова пры пустам пуле перадсказуем і правяраецца выклікаючым.
 * Памяць пула задае выклікаючы статыческім масівам. */
#ifndef MEMORY_POOL_H
#define MEMORY_POOL_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t *storage;     /* масіў блокаў: block_count * block_size байт */
    size_t block_size;    /* памер блока, выроўнен выклікаючым пад тып */
    size_t block_count;   /* лік блокаў */
    size_t free_count;    /* колькі блокаў свободно цяпер */
    int32_t free_head;    /* індэкс першага свободнага блока, -1 няма */
    int32_t *next;        /* цепочка свободных: масіў на block_count */
} memory_pool_t;

/* Ініцыялізацыя. storage і next — статычныя масівы выклікаючага.
 * Вяртае false пры нулевых памерах ці NULL. */
bool memory_pool_init(memory_pool_t *pool, void *storage,
                      int32_t *next, size_t block_size, size_t block_count);

/* Узяць блок. NULL, калі пул пуст: выклікаючы абавязаны праверыць. */
void *memory_pool_alloc(memory_pool_t *pool);

/* Вярнуць блок. Чужыя паказальнікі і паўторнае освобождзенне таго ж
 * блока — памылка выклікаючага; праверка прынадлежнасці ёсць,
 * double free ловіцца толькі часткічно (см. тэст). */
bool memory_pool_free(memory_pool_t *pool, void *ptr);

static inline size_t memory_pool_free_count(const memory_pool_t *pool)
{
    return pool->free_count;
}

#endif /* MEMORY_POOL_H */
