#pragma once

#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"

/*
 * Забраць SD-карту ў фотапасткі і вярнуць назад.
 *
 * Паслядоўнасць: жыўленне пасткі выкл -> паўза -> жыўленне SD
 * ад Вокі і падключенне SPI-ліній аналагавым ключом -> мантаж FAT.
 * Вяртанне ў адваротным парадку. Пры любы памылцы жыўленне пастцы
 * вяртаецца: дом не павінен застацца без Вокі з-за нашага сбоя.
 *
 * Чэсна: перажыве ці канкрэтная танная пастка такі дзележ карты,
 * правяраецца толькі на ёй самой, 100 цыкламі запар.
 */

#define TRAP_SD_MAX_FILES 64

typedef struct {
    char path[160];
    char name[48];
    uint32_t size;
    uint8_t kind;  /* 0 = фота, 1 = відзео, 2 = прочяе */
} trap_file_t;

esp_err_t trap_sd_take_over(void);
void trap_sd_give_back(void);

/* Спіс файлаў карты, адсорцірованны ад старых да новым. */
int trap_sd_list_files(trap_file_t *files, int max_files);
