#pragma once

/*
 * Пратакол «ПЕРЫМЕТРА» паверх ESP-NOW.
 *
 * Чаму не голая структура, як у зыходным прыкладзе:
 *  - magic і version адсекаюць чужыя/старыя пакеты;
 *  - payload_len і праверка даўжыні не даюць чытаць за мяжой буфера;
 *  - seq пазволяе адрозніваць паўтор ад новага падзеі;
 *  - CRC16 ловіць паўреждзенне пакета;
 *  - адправіцель вызначаецца па MAC-адрасу ESP-NOW, а не па полю nodeId,
 *    якое любы можа паддзелаць.
 *
 * Памер пакета абмежаваны 250 байтамі: гэта межа ESP-NOW v1,
 * які працуе на ўсіх ESP32/ESP32-C3/ESP32-S3.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define PERIMETR_MAGIC_0        'P'
#define PERIMETR_MAGIC_1        'R'
#define PERIMETR_PROTOCOL_VER   2
#define PERIMETR_MAX_PACKET     250
#define PERIMETR_MAX_PAYLOAD    200
#define PERIMETR_PHOTO_CHUNK    192
#define PERIMETR_MAX_NODES      32
#define PERIMETR_BRAIN_ID       0
#define PERIMETR_BROADCAST_ID   0xFF

typedef enum {
    PERIMETR_MSG_DISCOVERY   = 10,  /* новы блок шукае Мозг (толькі ў акне прывязкі) */
    PERIMETR_MSG_PAIR_ACK    = 13,  /* Мозг назначыў ID і канал */
    PERIMETR_MSG_TRIGGER     = 1,   /* PIR Вокі спрацаваў */
    PERIMETR_MSG_TAMPER      = 2,   /* ускрыціе Вокі */
    PERIMETR_MSG_HEARTBEAT   = 3,   /* блок жывы */
    PERIMETR_MSG_STATUS      = 11,  /* уваходы/выхады Вузла змяніліся */
    PERIMETR_MSG_COMMAND     = 12,  /* Мозг -> Вузел: выхады */
    PERIMETR_MSG_ACK         = 20,  /* пацвярджэнне падзеі/каманды */
    PERIMETR_MSG_PHOTO_BEGIN = 4,
    PERIMETR_MSG_PHOTO_CHUNK = 5,
    PERIMETR_MSG_PHOTO_END   = 6,
    PERIMETR_MSG_PHOTO_NACK  = 7,   /* Мозг -> Вока: спіс страцянных кавалкаў */
    PERIMETR_MSG_PHOTO_DONE  = 8,   /* Мозг прыняў фота цалкам */
    PERIMETR_MSG_FILE_BEGIN  = 30,  /* Вока C3 -> Мозг: файл з SD пасткі */
    PERIMETR_MSG_FILE_CHUNK  = 31,
    PERIMETR_MSG_FILE_END    = 32,
    PERIMETR_MSG_FILE_NACK   = 33,  /* Мозг -> Вока: страцянныя кавалкі файла */
    PERIMETR_MSG_FILE_DONE   = 34,  /* Мозг прыняў файл, CRC сашёлся */
} perimetr_msg_type_t;

typedef enum {
    PERIMETR_DEV_EYE     = 0,
    PERIMETR_DEV_GATES   = 1,
    PERIMETR_DEV_PUMP    = 2,
    PERIMETR_DEV_HEATER  = 3,
    PERIMETR_DEV_LIGHT   = 4,
    PERIMETR_DEV_SENSORS = 5,
} perimetr_device_type_t;

/* Загаловак кожнага пакета. packed: аднолькавая раскладка на C3 і S3. */
typedef struct __attribute__((packed)) {
    uint8_t  magic[2];
    uint8_t  version;
    uint8_t  type;
    uint8_t  src_id;
    uint8_t  dst_id;
    uint16_t seq;
    uint16_t payload_len;
    uint16_t crc16;       /* лічыцца пры crc16 = 0 */
    uint8_t  payload[PERIMETR_MAX_PAYLOAD];
} perimetr_packet_t;

#define PERIMETR_HEADER_SIZE 12

typedef struct __attribute__((packed)) {
    uint8_t device_type;
    uint8_t fw_major;
    uint8_t fw_minor;
    uint8_t capabilities;
} perimetr_discovery_t;

typedef struct __attribute__((packed)) {
    uint8_t assigned_id;
    uint8_t channel;      /* канал Wi-Fi/ESP-NOW, на якім жыве Мозг */
} perimetr_pair_ack_t;

typedef struct __attribute__((packed)) {
    uint16_t battery_mv;  /* 0 = не вымяраецца */
    uint8_t  inputs;
    uint8_t  outputs;
    uint32_t uptime_s;
} perimetr_status_t;

typedef struct __attribute__((packed)) {
    uint8_t  output_mask;
    uint32_t pulse_ms;    /* 0 = трымаць, >0 = выключыць праз гэты час */
} perimetr_command_t;

typedef struct __attribute__((packed)) {
    uint16_t acked_seq;
    uint8_t  result;      /* 0 = OK */
} perimetr_ack_t;

typedef struct __attribute__((packed)) {
    uint16_t photo_id;
    uint32_t total_size;
    uint16_t total_chunks;
    uint16_t chunk_size;
    uint32_t crc32;       /* CRC32 усяго JPEG */
} perimetr_photo_begin_t;

typedef struct __attribute__((packed)) {
    uint16_t photo_id;
    uint16_t chunk_index;
    uint8_t  data[PERIMETR_PHOTO_CHUNK];
} perimetr_photo_chunk_t;

typedef struct __attribute__((packed)) {
    uint16_t photo_id;
    uint16_t received_chunks;
    uint16_t total_chunks;
} perimetr_photo_end_t;

/* Спіс страцянных кавалкаў: максімум 32 індэкса за адзін пакет. */
#define PERIMETR_NACK_MAX 32
typedef struct __attribute__((packed)) {
    uint16_t photo_id;
    uint16_t missing_count;                    /* колькі ўсяго згублена */
    uint16_t missing[PERIMETR_NACK_MAX];       /* першыя з іх */
} perimetr_photo_nack_t;

/* Сабраць пакет у out. Вяртае поўную даўжыню пакета ці 0 пры памылцы. */
size_t perimetr_packet_build(perimetr_packet_t *out,
                             uint8_t type, uint8_t src_id, uint8_t dst_id,
                             uint16_t seq,
                             const void *payload, uint16_t payload_len);

/* Праверыць прыняты пакет: даўжыня, magic, версія, CRC.
 * true = пакету можна верыць настолько, насколько наогул можна верыць радзіо. */
bool perimetr_packet_valid(const uint8_t *data, size_t len);

uint16_t perimetr_crc16(const uint8_t *data, size_t len);
uint32_t perimetr_crc32(const uint8_t *data, size_t len);

const char *perimetr_device_type_name(uint8_t device_type);

/* Перадача файла з SD фотапасткі (Вока на C3).
 * Відзео можа быць мегабайтамі, таму індэксы кавалкаў 32-бітныя,
 * а Мозг піша файл патоково ў FAT, не трымаа яго цалкам у памяці. */
#define PERIMETR_FILE_NAME_MAX 48
typedef struct __attribute__((packed)) {
    uint16_t file_id;
    uint32_t total_size;
    uint32_t total_chunks;
    uint16_t chunk_size;
    uint32_t crc32;
    uint8_t  kind;        /* 0 = фота, 1 = відзео, 2 = прочяе */
    char     name[PERIMETR_FILE_NAME_MAX];
} perimetr_file_begin_t;

typedef struct __attribute__((packed)) {
    uint16_t file_id;
    uint32_t chunk_index;
    uint8_t  data[PERIMETR_PHOTO_CHUNK];
} perimetr_file_chunk_t;

typedef struct __attribute__((packed)) {
    uint16_t file_id;
    uint32_t total_chunks;
} perimetr_file_end_t;

#define PERIMETR_FILE_NACK_MAX 16
typedef struct __attribute__((packed)) {
    uint16_t file_id;
    uint32_t missing_count;
    uint32_t missing[PERIMETR_FILE_NACK_MAX];
} perimetr_file_nack_t;
