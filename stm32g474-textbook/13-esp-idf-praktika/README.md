# 13. ESP-IDF на практыцы: знайсці, дастаць, сабраць

Ідэя і зыходнікі: Генадзь Вярэніч (Gennady Werenicz).

Жывой прыклад. Трэба памеріць батарейку на GPIO1. Шлях без інцернета:
карта модуля 12 гаворыць «ADC oneshot», у ўстаноўленнам ESP-IDF ляжыць
прыклад `examples/peripherals/adc/oneshot_read`, яго README тлумачяет
піны, загаловак `esp_adc/adc_oneshot.h` — кантракт функцый. Бяром з
прыкладу цепочку з пяці выклікаў, кладзём у свой кампанент, збіраем.
Усё вузей на дыске, Google для гэтага не патрэбны — патрэбны парадак.

Асобны практычны модуль пасля карты магчымасцяў: як па задачы
знайсці гатовы прыклад у ўстаноўленнам ESP-IDF, зразумець опісанне функцыі
ў загалоўку, перанесці толькі патрэбныя кавалкі ў свой кампанент і сабраць.
Правераны па ўстаноўленнаму ESP-IDF **5.3.2**. Карта «трэба гэта — бері
гэта» застаецца ў [модулі 12](../12-hranenie-i-karty/README.md), тут
не карта, а працоўны алгарытм пошуку і тры ўзору: ADC, SPI Slave,
ESP-NOW, прылада праектаў ESP-IDF і STM32G474,
пошук STM32 і пераход HAL→LL→рэгістры.

## Маршрут

Шпаргалка маршрута:

| Раздзел | Пытанне | Файл |
|---|---|---|
| 01 | Дзе шукаць без Google: examples, README, .h, Kconfig? | [01-poisk-bez-google.md](01-poisk-bez-google.md) |
| 02 | Што такое REQUIRES і PRIV_REQUIRES? | [02-requires.md](02-requires.md) |
| 03 | Узор: дадаць ADC батарейкі | [03-obrazec-adc.md](03-obrazec-adc.md) |
| 04 | Узор: SPI Slave Вокі, DMA і PSRAM | [04-obrazec-spi-slave.md](04-obrazec-spi-slave.md) |
| 05 | Узор: ESP-NOW Вокі | [05-obrazec-esp-now.md](05-obrazec-esp-now.md) |
| 06 | Як уладкаваны праект ESP-IDF і якія файлы комміціць? | [06-ustroystvo-proekta-esp-idf.md](06-ustroystvo-proekta-esp-idf.md) |
| 07 | Як уладкаваны праект STM32G474 CubeMX/CMake? | [07-ustroystvo-proekta-stm32g474.md](07-ustroystvo-proekta-stm32g474.md) |
| 08 | Чым праекты ESP-IDF і STM32 разлічаюцца? | [08-sravnenie-proektov-esp-stm.md](08-sravnenie-proektov-esp-stm.md) |
| 09 | Дзе шукаць STM32G474: CubeG4, HAL/LL, RM0440, CMSIS? | [09-poisk-stm32g474.md](09-poisk-stm32g474.md) |
| 10 | HAL→LL→рэгістры на ADC PA0 | [10-hal-ll-registry-adc.md](10-hal-ll-registry-adc.md) |
| Прыклады | ESP32-S3 праект з трох кампанентаў і ADC G474 на рэгістрах | [examples/README.md](examples/README.md) |

## Ключавыя словы пошуку

ESP-IDF 5.3.2, examples, README, header, Doxygen, Kconfig,
menuconfig, sdkconfig.defaults, CMakeLists.txt, idf_component_register,
REQUIRES, PRIV_REQUIRES, main component, ADC oneshot, esp_adc,
ADC_CHANNEL_0, GPIO1, calibration, SPI slave, esp_driver_spi,
SPI_DMA_CH_AUTO, MALLOC_CAP_DMA, MALLOC_CAP_SPIRAM, trans_len,
ESP-NOW, esp_now, esp_wifi, nvs_flash, esp_netif, esp_event,
peer, channel, ifidx, project structure, sdkconfig.defaults,
partitions.csv, managed_components, CubeMX, .ioc, Core, Drivers,
CMSIS, HAL, LL, startup, linker script, RM0440, errata, ADC1_IN1,
PA0, DEEPPWD, ADVREGEN, ADCAL, ADRDY, EOC.

## Вердзікт аўдыта зыходніка

Ценно: алгарытм «карта → прыклад → загаловак → свой кампанент →
зборка» і правіла не ташчыць увесь прыклад цалкам.

Іспраўлено па рэальнаму ESP-IDF 5.3.2: частка шляхоў прыкладаў у
зыходніку не існуе; загалоўкі драйвераў ляжаць не ў адным
`components/driver`, а ў `esp_driver_spi`, `esp_driver_gpio`,
`esp_adc` і іншых кампанентах; у прыкладах `main/CMakeLists.txt`
звычайна няма REQUIRES, таму што кампанент `main` асабліўы і
аўтаматычна патрабуе ўсе кампаненты зборкі; ADC на ESP32-S3
GPIO1 — гэта ADC1 channel 0, але ў офіцыальнам прыкладзе для не-ESP32
стаяць channel 2/3; SPI DMA-буфер нельга проста класць у PSRAM;
ESP-NOW патрабуе NVS, netif, event loop, Wi-Fi і канал/інтэрфейс
peer, а не толькі `esp_now_init()`.

Апаратнага тэсту модуля не было. На жалезе не правяралася.
Прыклад сабраны для esp32s3.
