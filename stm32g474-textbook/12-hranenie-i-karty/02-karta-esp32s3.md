# 02. Карта магчымасцяў ESP32-S3

[Назад: захоўванне і NVS](01-hranenie-nvs.md) · [Да індэкса](README.md) ·
[Далей: карта STM32G474](03-karta-stm32g474.md)

Жывой прыклад. Задача: памеріць напружанне, адправіць пакет саседу без
роуцера і пакруціць вентылятар Шымам. Па карце ніжэй гэта тры радкі:
ADC oneshot, ESP-NOW, LEDC — і тры загалоўка, з якіх пачынаць.
А задача «падключыць Bluetooth-колонку» па той жа карце ўмірае за
пяць секунд: A2DP у S3 няма, і гэта лепей узнаць з карты, чым пасля
тыдня спробок. Карта не вучыць карыстацца средствам, яна адказвае
на пытанне «средство наогул ёсць і дзе яго шукаць».

Загалоўкі — ESP-IDF 5.x (правераны па 5.3.2). Старыя `driver/i2c.h`,
`driver/mcpwm.h`, `driver/rmt.h`, `driver/adc.h`, `touch_pad_*` у 5.x
састарэлі ці ўдалены. Далей — шпаргалкі па тэмах: трэба → бері.

## Памяць і захоўванне

| Трэба | Бері |
|---|---|
| Пераменныя | SRAM; вялікі буфер — PSRAM, калі модуль з ёй (модуль 11) |
| Налады па імя | NVS, раздзел 01 |
| Файлы | LittleFS (знешні кампанент) ці SPIFFS (legacy); SD + FatFs |
| OTA | `esp_ota_ops.h`, `esp_https_ota.h`, раздзелы A/B |
| Необрацімае | eFuse `esp_efuse.h`, толькі ўсвядомлена |

## Задачы і сінхронізацыя

| Трэба | Бері |
|---|---|
| Параллельныя працы | FreeRTOS task, стэк у байтах, ядро і прыярытэт па сроках |
| Даныя паміж задачамі | Queue структур, не радкоў |
| Толькі сігнал | Semaphore, EventGroup, task notification |
| Агульная пераменная | Mutex; з ISR — толькі FromISR API |
| Паток байт | Ring buffer `freertos/ringbuf.h` |
| Падзеі драйвераў | Event loop `esp_event.h` |

Старт пары «задача + чарга» — скелет, ад якога пляшут:

```c
/* Куды: main кампанента. Стэк задачы ў байтах, чарга — структур,
   не радкоў: капіруецца цалкам, парсіць нечяга. */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

typedef struct { int32_t temp_x10; uint32_t seq; } sample_t;
static QueueHandle_t s_samples;

static void measure_task(void *arg)
{
    sample_t s = { .temp_x10 = 553, .seq = 1 }; /* замер падставіць ADC */
    for (;;) {
        xQueueSend(s_samples, &s, pdMS_TO_TICKS(100));
        /* чарга поўная — чакаем 100 мс, а не губляем замер моўчкі */
        s.seq++;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_main(void)
{
    s_samples = xQueueCreate(8, sizeof(sample_t)); /* 8 замераў запасу */
    xTaskCreatePinnedToCore(measure_task, "measure", 4096,
                            NULL, 5, NULL, 1);     /* стэк 4096 байт, ядро 1 */
}
```

## Провада

| Трэба | Бері | Оговорка |
|---|---|---|
| Хутка да перыферыі, S3 галоўны | SPI master `driver/spi_master.h` | 2 пальзовацельскіх SPI: SPI2/SPI3 |
| S3 слушае як прылада | SPI slave `driver/spi_slave.h` | Так Вока прытворяецца SD для пасткі, раздзел 04 |
| Датчыкі па 2 провадам | I2C `driver/i2c_master.h`, `driver/i2c_slave.h` | Новы API, не `driver/i2c.h` |
| Тэрмінал, модуль, іншы чып | UART `driver/uart.h` | UART0 — консоль, не аддаваць без нужды |
| CAN у машыне/прамке | TWAI `driver/twai.h` | Патрэбны знешні трансівер, тэрмінаторы на канцах |
| Гук | I2S `driver/i2s_std.h` і родственныя | 2 кантроллера I2S |
| USB | USB OTG + TinyUSB, USB Serial/JTAG | GPIO19/20 — native USB, не занімаць |
| SD-карта свая | SDMMC host ці SDSPI, раздзел 04 | Host, не slave |
| Ethernet | **Устроеннага MAC няма** | Толькі знешні SPI-Ethernet чып (W5500 і т.п.) праз `esp_eth` з драйверам чыпа. `esp_eth.h` сам па сабе провада не дае |

## Радзіо

| Трэба | Бері | Оговорка |
|---|---|---|
| Чып-чып без роуцера | ESP-NOW `esp_now.h` | Канал супадае з Wi-Fi каналам; шыфрованне і прывязка — праектам |
| Да роуцеру/у інтэрнэт | Wi-Fi STA `esp_wifi.h` | Пароль не ў кодзе |
| Свая кропка даступа | Wi-Fi AP | |
| Тэлефон побач, датчык, пульт | BLE, NimBLE | **Bluetooth Classic і A2DP у S3 няма**: колонку па A2DP не падключыць, гэта классічны ESP32 |
| Zigbee/Thread/Matter па радзіо | **IEEE 802.15.4 у S3 няма** | Патрэбны знешні радзіомодуль ці чып семейства H2/C6. Matter паверх Wi-Fi магчымы як праграмны стэк, але не Thread-радзіо |
| LoRa, GPS | Знешні модуль па SPI/UART | У чыпе няма |

Адпраўка саседу без роуцера — адна радок, уся праца да яе
(Wi-Fi init, `esp_now_init()`, дабаўленне peer; поўны варыянт —
[eye_espnow](../13-esp-idf-praktika/examples/esp32s3-search-demo/components/eye_espnow/eye_espnow.c)):

```c
/* Куды: кампанент радзіо, пасля ініцыялізацыі Wi-Fi і ESP-NOW. */
#include "esp_now.h"

typedef struct __attribute__((packed)) {
    uint32_t seq;
    int16_t  temp_x10;
} packet_t;

static const uint8_t peer_mac[6] = {0x02, 0x00, 0x00, 0x00, 0x00, 0x01};
                                    /* MAC саседа, свой у кожнай пары */

esp_err_t send_sample(uint32_t seq, int16_t temp_x10)
{
    packet_t p = { .seq = seq, .temp_x10 = temp_x10 };
    return esp_now_send(peer_mac, (const uint8_t *)&p, sizeof(p));
    /* ESP_OK = пакет сышоў у драйвер, а не «сасед атрымаў»:
       дастаўку пацвярджае callback ці адветны пакет */
}
```

## Аналог і сіла

| Трэба | Бері | Оговорка |
|---|---|---|
| Напружанне, датчык | ADC `esp_adc/adc_oneshot.h` + каліброўка `adc_cali` | ADC1 GPIO1–10 надзейнае; ADC2 конфліктуе з радзіо ў шэрагу рэжымаў |
| Аналагавы выхад | **DAC у S3 няма** | PWM+фільтр, SDM `driver/sdm.h` ці знешні DAC па I2C/SPI |
| ШІМ LED/серва/вентылятар | LEDC `driver/ledc.h` | |
| Матор дакладна, пары ключоў | MCPWM `driver/mcpwm_*.h` | Новы API па частках: timer/oper/cmpr/gen |
| Імпульсы, энкодэр | PCNT `driver/pcnt.h` | |
| Дакладны пратакол па часе, WS2812, ІК | RMT `driver/rmt_tx.h`, `driver/rmt_rx.h` | Не «любы 1-Wire са скрынкі»: пратакол опісываеш сам |
| Касанне | Touch `driver/touch_sens.h` | |
| Тэмпература крісталла | `driver/temperature_sensor.h` | Не тэрмометр паветра |

Вентылятар Шымам з жывога прыкладу — LEDC цалкам:

```c
/* Куды: ініцыялізацыя вентылятара. Таймер задае частату і разраднасць,
   канал прывязывае таймер да піну. */
#include "driver/ledc.h"
#include "esp_err.h"

void fan_init(void)
{
    ledc_timer_config_t timer = {
        .speed_mode      = LEDC_LOW_SPEED_MODE,
        .timer_num       = LEDC_TIMER_0,
        .duty_resolution = LEDC_TIMER_10_BIT,   /* duty 0..1023 */
        .freq_hz         = 25000,               /* 25 кГц — стандарт вентылятараў */
        .clk_cfg         = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer));

    ledc_channel_config_t ch = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel    = LEDC_CHANNEL_0,
        .timer_sel  = LEDC_TIMER_0,
        .gpio_num   = 12,                       /* пін сваёй платы */
        .duty       = 0,
        .hpoint     = 0,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ch));

    ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE,
                                  LEDC_CHANNEL_0, 512)); /* 512/1024 = 50% */
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0));
    /* set без update duty не прыменіць: пара выклікаў заўсёды разам */
}
```

## Сон, бяспека, сетка

- Deep/light sleep `esp_sleep.h`, прабуждзенне EXT0/EXT1/таймер/touch;
  у deep sleep RAM не захоўваецца, акрамя RTC-памяці.
- Watchdog: task WDT падпісвае працоўныя задачы, корміцца па прогрессу.
- Кріпто: mbedTLS, апаратныя AES/SHA/RSA-ускоріцелі S3, RNG
  `esp_random.h`. Secure Boot і Flash Encryption — необрацімыя
  eFuse-рашэння, уключаць толькі па працедуре.
- HTTP server/client, MQTT, WebSocket — кампаненты ESP-IDF; токены і
  паролі не ў кодзе і не ў Git.

Правіла карты: ведаеш, што средство ёсць і дзе яго дакументація.
Дэталі, піны і абмежавання правяраеш па сваёй плаце і версіі IDF.
Радкі «няма» у шпаргалках — самыя ценныя: DAC, Ethernet MAC,
Bluetooth Classic і IEEE 802.15.4 у S3 адсутствуюць, і ніякая
бібліоцека іх не дадасць — толькі знешні чып ці іншы кантроллер.
