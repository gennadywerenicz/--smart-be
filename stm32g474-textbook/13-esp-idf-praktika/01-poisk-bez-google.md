# 01. Пошук конкрецікі ESP-IDF без Google

[← да модуля](README.md) · [далей: REQUIRES](02-requires.md)

Жывой прыклад. Патрэбны SPI Slave. Замест пошуку па форумах, дзе палова
адказаў пад ESP-IDF 4.x, адкрываем устаноўленны IDF: прыклад
`examples/peripherals/spi_slave/receiver` паказвае парадак выклікаў,
яго README — піны і абмежавання, а загаловак `driver/spi_slave.h` —
дакладны кантракт менавіта вашай версіі 5.3.2. Тры месцы, тры ролі, нуль
случайных блогаў.

Пасля ўстаноўкі ESP-IDF конкреціка вузей на дыске. Для версіі 5.3.2
корень звычайна `$IDF_PATH`, напрыклад `~/esp/esp-idf`. Шукаць трэба ў
трох месцах, і ў кожнага свая роль:

1. **`examples/` — як выклікаць.** Працоўны парадак ініцыялізацыі,
   рэальныя структуры канфігурацыі, `Kconfig.projbuild`,
   `sdkconfig.defaults`, `main/CMakeLists.txt`.
2. **`README.md` прыкладу — навошта і як падключаць.** Мэта прыкладу,
   піны па змаўчанні, абмежавання, каманды зборкі. Чытаць першым.
3. **`.h` кампанента — што робіць функцыя.** Doxygen-комментарі над
   функцыей: параметры, вяртаемае значэнне, памылкі, патрабавання да
   парадку выкліку і ўладзенню буферамі. Прыклад паказвае выклік,
   загаловак задае кантракт.

Дакументація ў `docs/` і онлайн патрэбная для архіцектуры і абмежаванняў,
але дакладная сігнатура менавіта ўстаноўленной версіі надзейнае ўсяго бачная
ў яе загалоўку.

## Праверенныя шляху ESP-IDF 5.3.2

Шпаргалка шляхоў — правераны па ўстаноўленной версіі, не па памяці:

| Трэба | Прыклад у `$IDF_PATH` | Галоўны файл |
|---|---|---|
| NVS | `examples/storage/nvs_rw_value` | `main/nvs_value_example_main.c` |
| FreeRTOS статыстыка | `examples/system/freertos/real_time_stats` | `main/real_time_stats_example_main.c` |
| SPI Master | `examples/peripherals/spi_master/lcd` | `main/spi_master_example_main.c` |
| SPI Slave | `examples/peripherals/spi_slave/receiver` | `main/app_main.c` |
| I2C | `examples/peripherals/i2c/i2c_eeprom` | `main/i2c_eeprom_main.c` |
| UART | `examples/peripherals/uart/uart_echo` | `main/uart_echo_example_main.c` |
| ESP-NOW | `examples/wifi/espnow` | `main/espnow_example_main.c` |
| Wi-Fi STA | `examples/wifi/getting_started/station` | `main/station_example_main.c` |
| Wi-Fi AP | `examples/wifi/getting_started/softAP` | `main/softap_example_main.c` |
| BLE NimBLE | `examples/bluetooth/nimble/bleprph` | `main/main.c`, `main/gatt_svr.c` |
| ADC oneshot | `examples/peripherals/adc/oneshot_read` | `main/oneshot_read_main.c` |
| LEDC PWM | `examples/peripherals/ledc/ledc_basic` | `main/ledc_basic_example_main.c` |
| PCNT | `examples/peripherals/pcnt/rotary_encoder` | `main/rotary_encoder_example_main.c` |
| Deep Sleep | `examples/system/deep_sleep` | `main/deep_sleep_example_main.c` |
| Task watchdog | `examples/system/task_watchdog` | `main/task_watchdog_example_main.c` |
| HTTP Server | `examples/protocols/http_server/simple` | `main/main.c` |
| HTTP Client | `examples/protocols/esp_http_client` | `main/esp_http_client_example.c` |
| MQTT | `examples/protocols/mqtt/tcp` | `main/app_main.c` |
| OTA | `examples/system/ota/simple_ota_example` | `main/simple_ota_example.c` |
| SD па SPI | `examples/storage/sd_card/sdspi` | `main/sd_card_example_main.c` |
| SD па SDMMC | `examples/storage/sd_card/sdmmc` | `main/sd_card_example_main.c` |
| GPIO | `examples/peripherals/gpio/generic_gpio` | `main/gpio_example_main.c` |

У зыходным кавалку неверны, напрыклад, `system/freertos_example`,
`peripherals/i2c/i2c_simple`, `peripherals/spi_slave/main/...` і
`peripherals/pcnt/main/...`: у 5.3.2 структура ўложенняе.

## Дзе ляжаць загалоўкі

Не ўсе драйверы ляжаць у `components/driver`. У 5.3.2 драйверы
раз'ехалісь па кампанентах `esp_driver_*`, `esp_adc` і іншым.
Шпаргалка:

| Include | Кампанент | Шлях загалоўка |
|---|---|---|
| `esp_adc/adc_oneshot.h` | `esp_adc` | `components/esp_adc/include/esp_adc/adc_oneshot.h` |
| `driver/spi_slave.h` | `esp_driver_spi` | `components/esp_driver_spi/include/driver/spi_slave.h` |
| `driver/gpio.h` | `esp_driver_gpio` | `components/esp_driver_gpio/include/driver/gpio.h` |
| `esp_now.h`, `esp_wifi.h` | `esp_wifi` | `components/esp_wifi/include/` |
| `nvs_flash.h`, `nvs.h` | `nvs_flash` | `components/nvs_flash/include/` |
| `esp_netif.h` | `esp_netif` | `components/esp_netif/include/esp_netif.h` |
| `esp_event.h` | `esp_event` | `components/esp_event/include/esp_event.h` |
| `esp_heap_caps.h` | `heap` | `components/heap/include/esp_heap_caps.h` |

Хуткі пошук па дыску:

```sh
find "$IDF_PATH/components" -path '*/include/driver/spi_slave.h'
grep -R "spi_slave_transmit" -n "$IDF_PATH/components/esp_driver_spi/include"
grep -R "adc_oneshot_read" -n "$IDF_PATH/components/esp_adc/include"
```

## Алгарытм пераноса прыкладу

1. Па карце модуля 12 вызначыць средство: ADC, SPI Slave, ESP-NOW.
2. Адкрыць README прыкладу: мэта, піны, абмежавання, Kconfig.
3. У галоўным `.c` знайсці не ўвесь код, а цепочку: init → config →
   праца → deinit/памылка.
4. Кожную незнакомую функцыю праверыць у `.h`: кантракт, памылкі,
   хто ўладзяе буферам, можна ці выклікаць з ISR, ці патрэбны DMA.
5. Паглядзець `Kconfig.projbuild` і `sdkconfig.defaults`: частка
   паведзення прыкладу задаецца не кодам, а канфігурацыяй.
6. Перанесці ў свой кампанент толькі патрэбнае, піны і ліміты вынесці
   ў канфіг праекта, памылкі вяртаць наверх.
7. Сабраць. Першая памылка кампілятара/лінкера — падказка, які
   загаловак, кампанент ці Kconfig прапушчаны, а не павод гугліць
   случайны блог пад іншую версію IDF. Кампілятар у гэтым смысле
   чэснае форума: ён ругаецца на вашу версію, а не на чужую.

Каманды праекта:

```sh
. "$IDF_PATH/export.sh"
idf.py set-target esp32s3
idf.py build
idf.py -p /dev/ttyACM0 flash monitor
```

Порт залежыць ад платы і ОС. `set-target` патрэбны пры сазданні праекта
ці змене чыпа, не перад кожнай зборкай.
