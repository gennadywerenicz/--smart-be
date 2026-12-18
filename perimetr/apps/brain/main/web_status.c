#include "web_status.h"

#include <stdio.h>
#include <string.h>

#include "esp_http_server.h"
#include "registry.h"

static web_status_t s_status;

void web_status_update(const web_status_t *status)
{
    s_status = *status;
}

static esp_err_t root_handler(httpd_req_t *req)
{
    char page[2048];
    int pos = snprintf(page, sizeof(page),
        "<!doctype html><html><head><meta charset='utf-8'>"
        "<meta name='viewport' content='width=device-width,initial-scale=1'>"
        "<title>ПЕРЫМЕТР</title></head><body>"
        "<h1>ПЕРЫМЕТР</h1>"
        "<p>Ахова: <b>%s</b></p>"
        "<p>Сірэна дазволеная: <b>%s</b></p>"
        "<p>Інтэрнэт: <b>%s</b></p>"
        "<h2>Блокі</h2>",
        s_status.guard_on ? "УКЛЮЧАНАЯ" : "выключаная",
        s_status.siren_allowed ? "да" : "няма",
        s_status.wifi_connected ? "ёсць" : "няма, працуем локально");

    for (int i = 0; i < registry_count() && pos < (int)sizeof(page) - 160; i++) {
        brain_node_t *node = registry_get(i);
        pos += snprintf(page + pos, sizeof(page) - pos,
                        "<p>%s %u: уваходы 0x%02X, выхады 0x%02X, батарэя %u мВ</p>",
                        perimetr_device_type_name(node->device_type), node->id,
                        node->inputs, node->outputs, node->battery_mv);
    }
    snprintf(page + pos, sizeof(page) - pos, "</body></html>");

    httpd_resp_set_type(req, "text/html; charset=utf-8");
    return httpd_resp_send(req, page, HTTPD_RESP_USE_STRLEN);
}

esp_err_t web_status_start(void)
{
    httpd_config_t cfg = HTTPD_DEFAULT_CONFIG();
    httpd_handle_t server = NULL;
    esp_err_t err = httpd_start(&server, &cfg);
    if (err != ESP_OK) {
        return err;
    }
    const httpd_uri_t root = {
        .uri = "/",
        .method = HTTP_GET,
        .handler = root_handler,
        .user_ctx = NULL,
    };
    return httpd_register_uri_handler(server, &root);
}
