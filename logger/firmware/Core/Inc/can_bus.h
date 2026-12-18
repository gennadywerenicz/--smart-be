#ifndef CAN_BUS_H
#define CAN_BUS_H
#include <stdint.h>
#include <stdbool.h>
/* Тры FDCAN. Механізм бяспекі:
 * - старт заўсёды ў bus monitoring (listen-only): кантроллер
 *   фізічна не перадае і нават не пацвярджае кадры;
 * - перадача разрешаецца толькі DiagMode, і толькі на адной
 *   дзіагносцічнай шыне, і толькі пры паднятам EN трансівера.
 * EN падцянут рэзістарам уніз: скід/завісанне = перадача мёртва. */
typedef struct{
    uint32_t t_ms; uint8_t bus; uint32_t id; bool ext;
    uint8_t len; uint8_t data[64];
} can_frame_t;
void Can_InitAll(void);
void Can_Process(void);          /* выгрузка кольца ў лог, задача 10 мс */
bool Can_SetDiagMode(bool on);   /* true: дазволіць TX на дзіаг. шыне */
bool Can_DiagMode(void);
bool Can_SendDiag(uint32_t id,const uint8_t *data,uint8_t len);
uint32_t Can_RxCount(uint8_t bus);
uint32_t Can_Dropped(void);
uint16_t Can_BaudKbps(uint8_t bus);
#endif
