#ifndef RS485_MODBUS_H
#define RS485_MODBUS_H
#include <stdbool.h>
/* RS485 + Modbus RTU масцер. Ізаляваны трансівер,
 * тэрмінатор 120 Ом адключаемы перамычкой на плаце.
 * Апытанне па спісе ў rs485_modbus.c, адказы пішуцца ў агульны лог.
 * Пассіўнае слушанне: прынятыя чужыя кадры таксама пападаюць у лог. */
void Rs485_Init(void);
void Rs485_Process(void);
#endif
