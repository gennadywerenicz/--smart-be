/* Host-тэсты пула і статыческага кольца без malloc.
 * Зборка: gcc -Wall -Wextra -Werror memory_pool.c test_memory_pool.c */
#include "memory_pool.h"

#include <assert.h>
#include <stdint.h>
#include <string.h>

/* Кальцо як у зыходніку, але статыческі: 8 слотаў па 16 байт.
 * На ESP32-S3 вялікае кальцо так жа выдзеляюць адзін раз у PSRAM
 * праз heap_caps_malloc; тут памер навучальны і ўлезе ў .bss. */
typedef struct {
    uint32_t timestamp_ms;
    uint16_t value;
    uint16_t flags;
    uint8_t payload[8];
} ring_slot_t;

static ring_slot_t ring[8];
static size_t ring_head;

static void ring_push(uint32_t ts, uint16_t value)
{
    ring[ring_head].timestamp_ms = ts;
    ring[ring_head].value = value;
    ring_head = (ring_head + 1u) % (sizeof(ring) / sizeof(ring[0]));
}

int main(void)
{
    /* Пул: 4 блока па 32 байта, хранілішче статычнае. */
    static uint8_t storage[4 * 32];
    static int32_t next[4];
    memory_pool_t pool;
    assert(memory_pool_init(&pool, storage, next, 32u, 4u));
    assert(memory_pool_free_count(&pool) == 4u);

    void *a = memory_pool_alloc(&pool);
    void *b = memory_pool_alloc(&pool);
    void *c = memory_pool_alloc(&pool);
    void *d = memory_pool_alloc(&pool);
    assert(a != NULL && b != NULL && c != NULL && d != NULL);
    assert(a != b && b != c && c != d);
    assert(memory_pool_alloc(&pool) == NULL); /* пул пуст: адмова, не краш */
    assert(memory_pool_free_count(&pool) == 0u);

    memset(a, 0xA5, 32u);
    assert(memory_pool_free(&pool, b));
    assert(!memory_pool_free(&pool, b));      /* double free пайман */
    assert(memory_pool_free_count(&pool) == 1u);

    void *e = memory_pool_alloc(&pool);      /* освободзіўшыйся блок зноў у справе */
    assert(e == b);
    assert(!memory_pool_free(&pool, (uint8_t *)a + 1)); /* не пачатак блока */
    int foreign;
    assert(!memory_pool_free(&pool, &foreign));         /* чужой паказальнік */

    assert(memory_pool_free(&pool, a));
    assert(memory_pool_free(&pool, c));
    assert(memory_pool_free(&pool, d));
    assert(memory_pool_free(&pool, e));
    assert(memory_pool_free_count(&pool) == 4u);

    /* Кальцо: запіс па кругу без адзінага malloc. */
    for (uint32_t i = 0; i < 10u; i++) {
        ring_push(i * 100u, (uint16_t)i);
    }
    assert(ring_head == 2u);            /* 10 запісаў, кальцо на 8 */
    assert(ring[0].value == 8u);        /* старыя перазапісаны па кругу */
    assert(ring[1].value == 9u);
    assert(ring[2].value == 2u);

    return 0;
}
