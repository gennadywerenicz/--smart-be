# Прыклады модуля 13

[← да модуля](../README.md)

Два прыкладу — па адным на кожны мір модуля. ESP32-S3: тры
кампанента, сабранныя па алгарытму «карта → прыклад → загаловак → свой
кампанент». STM32G474: той жа ADC, але на рэгістрах. Абодва правераныя
зборкай і сінтаксісам, ні адзін — на жалезе.

## ESP32-S3: пошук і кампаненты

`esp32s3-search-demo/` — сабіраемы праект ESP-IDF 5.3.2:

- `main/` толькі збірае сістэму;
- `components/eye_adc/` — ADC GPIO1, `PRIV_REQUIRES esp_adc`;
- `components/eye_spi/` — SPI Slave, унутраны DMA-буфер і копія ў PSRAM;
- `components/eye_espnow/` — NVS/netif/event/Wi-Fi/ESP-NOW і peer;
- `sdkconfig.defaults` — PSRAM уключаць пад канкрэтную плату;
- `.gitignore` — build/sdkconfig/managed_components не комміціць.

Зборка:

```sh
. "$IDF_PATH/export.sh"
cd esp32s3-search-demo
idf.py set-target esp32s3
idf.py build
```

Правераны зборкай для esp32s3 на ESP-IDF 5.3.2, вобраз дадатка
`0xb6db0` байт — каля 731 Кіб. Апаратнага тэсту не было, на жалезе
не правяралася; піны і MAC — канфігурацыя
ўзору, PSRAM на плаце можа адсутствоваць.

## STM32G474: ADC на рэгістрах

`adc_pa0_registers.c` — PA0/ADC1_IN1: такты GPIO/ADC, analog mode,
ADC clock, deep power down, regulator, calibration, sampling time,
sequencer, ADRDY/EOC з тайм-аўтамі.

Праверка сінтаксіса хостовым gcc з рэальнымі загалоўкамі
`stm32g474xx.h`, без лінкоўкі і апаратнага тэсту. На жалезе не
правяралася.
