#ifndef LOGFMT_H
#define LOGFMT_H
#include <stdint.h>
#include <stdbool.h>
/* Адзіны формат лога для ўсіх крыніц.
 * Радок: t_ms,TYPE,палі...*CRC16\r\n
 * CRC16-CCITT (палінам 0x1021) лічыцца па ўсёй радку да '*'.
 * Сапраўдны CRC, а не XOR: ловіць перастаноўкі і пакетныя памылкі.
 * Праграма на ноутбуке бітые радкі адбрасывае і лічыць. */
uint16_t Log_Crc16(const char *s, uint32_t len);
/* Сабраць радок з CRC у буфер, вярнуць даўжыню. fmt - без \r\n і без *CRC */
int Log_Format(char *out, uint32_t out_size, const char *fmt, ...);
/* Адправіць гатовую радок у USB CDC (і ў SD, калі ўключаная) */
void Log_Emit(const char *line, int len);
void Log_Event(const char *fmt, ...); /* служебнае падзея з пазнакай часе */
#endif
