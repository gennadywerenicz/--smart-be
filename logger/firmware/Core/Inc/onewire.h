#ifndef ONEWIRE_H
#define ONEWIRE_H
#include <stdbool.h>
/* DS18B20, неблокіруюшчая сцейт-машына: CONVERT, чаканне 750 мс
 * у фоне, чытанне. Галоўны цыкл не стаіць. ROM-адрасы датчыкаў
 * прапісываюцца пасля першага запуску (см. docs), да гэтага
 * чытанне па Skip ROM працуе з адным датчыкам на шыне. */
void OneWire_Init(void);
void OneWire_Process(void);
bool OneWire_Get(int idx,float *temp_c);
#endif
