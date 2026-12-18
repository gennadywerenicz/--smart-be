#include "camera_photo.h"

#include "app_config.h"
#include "driver/gpio.h"
#include "esp_camera.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "camera_photo";
static camera_fb_t *s_fb;
static bool s_camera_ready;

static esp_err_t camera_init_once(void)
{
    if (s_camera_ready) {
        return ESP_OK;
    }
    const camera_config_t cfg = {
        .pin_pwdn = EYE_CAM_PWDN_GPIO,
        .pin_reset = EYE_CAM_RESET_GPIO,
        .pin_xclk = EYE_CAM_XCLK_GPIO,
        .pin_sccb_sda = EYE_CAM_SIOD_GPIO,
        .pin_sccb_scl = EYE_CAM_SIOC_GPIO,
        .pin_d7 = EYE_CAM_Y9_GPIO,
        .pin_d6 = EYE_CAM_Y8_GPIO,
        .pin_d5 = EYE_CAM_Y7_GPIO,
        .pin_d4 = EYE_CAM_Y6_GPIO,
        .pin_d3 = EYE_CAM_Y5_GPIO,
        .pin_d2 = EYE_CAM_Y4_GPIO,
        .pin_d1 = EYE_CAM_Y3_GPIO,
        .pin_d0 = EYE_CAM_Y2_GPIO,
        .pin_vsync = EYE_CAM_VSYNC_GPIO,
        .pin_href = EYE_CAM_HREF_GPIO,
        .pin_pclk = EYE_CAM_PCLK_GPIO,
        .xclk_freq_hz = 20000000,
        .ledc_timer = LEDC_TIMER_0,
        .ledc_channel = LEDC_CHANNEL_0,
        .pixel_format = PIXFORMAT_JPEG,
        /* SVGA 800x600: ліцо і фігуру бачна, а па ESP-NOW кавалкамі
         * такое фота ідзе заўважна хутчэй, чым мегапіксельнае.
         * Патрэбная дэталізація - паднімі да FRAMESIZE_UXGA і смірісь
         * з часам перадачы. */
        .frame_size = FRAMESIZE_SVGA,
        .jpeg_quality = 12,  /* 0..63, меней = лепей і цяжкяе */
        .fb_count = 1,
        .fb_location = CAMERA_FB_IN_PSRAM,  /* вось яна, PSRAM */
        .grab_mode = CAMERA_GRAB_WHEN_EMPTY,
    };
    esp_err_t err = esp_camera_init(&cfg);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Камера не ініцыалізіровалась: %s. "
                      "Праверь піны ў app_config.h і жыўленне сенсора",
                 esp_err_to_name(err));
        return err;
    }
    s_camera_ready = true;
    return ESP_OK;
}

esp_err_t camera_photo_capture(const uint8_t **out_buf, size_t *out_len)
{
    *out_buf = NULL;
    *out_len = 0;
    camera_photo_release();

    esp_err_t err = camera_init_once();
    if (err != ESP_OK) {
        return err;
    }

    /* ІК-падсветка на час здымка, калі падключаная праз MOSFET. */
    gpio_set_level(EYE_IR_LED_GPIO, 1);

    /* Першыя кадры пасля старту сенсора - з неверной экспозіцыяй.
     * Прагреваем і выбрасываем, бяром наступны. */
    for (int i = 0; i < EYE_CAMERA_WARMUP_FRAMES; i++) {
        camera_fb_t *warmup = esp_camera_fb_get();
        if (warmup != NULL) {
            esp_camera_fb_return(warmup);
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }

    s_fb = esp_camera_fb_get();
    gpio_set_level(EYE_IR_LED_GPIO, 0);
    if (s_fb == NULL) {
        ESP_LOGE(TAG, "Сенсор не аддаў кадр");
        return ESP_FAIL;
    }
    if (s_fb->format != PIXFORMAT_JPEG) {
        ESP_LOGE(TAG, "Кадр не JPEG, формат %d", s_fb->format);
        camera_photo_release();
        return ESP_FAIL;
    }
    ESP_LOGI(TAG, "Фота ў PSRAM: %u байт, %ux%u",
             (unsigned)s_fb->len, s_fb->width, s_fb->height);
    *out_buf = s_fb->buf;
    *out_len = s_fb->len;
    return ESP_OK;
}

void camera_photo_release(void)
{
    if (s_fb != NULL) {
        esp_camera_fb_return(s_fb);
        s_fb = NULL;
    }
}
