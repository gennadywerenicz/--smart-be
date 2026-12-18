#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "esp_err.h"
#include "perimetr_protocol.h"

/* Реестр прывязанных блокаў. Захоўваецца ў NVS, перажывае перазагрузку.
 * Блок опознаётся па MAC-адрасу, ID - толькі зручны нумар для чалавека. */

typedef struct {
    uint8_t  mac[6];
    uint8_t  id;
    uint8_t  device_type;
    uint8_t  inputs;
    uint8_t  outputs;
    uint16_t battery_mv;
    int64_t  last_seen_us;
    bool     active;
    bool     lost_notified;
} brain_node_t;

esp_err_t registry_init(void);
int registry_count(void);
brain_node_t *registry_get(int index);
brain_node_t *registry_find_by_mac(const uint8_t mac[6]);
brain_node_t *registry_find_by_id(uint8_t id);
brain_node_t *registry_first_of_type(uint8_t device_type);

/* Дадаць блок і захаваць реестр. NULL, калі месцаў няма (32 блока). */
brain_node_t *registry_add(const uint8_t mac[6], uint8_t device_type);
esp_err_t registry_save(void);
void registry_touch(brain_node_t *node);
