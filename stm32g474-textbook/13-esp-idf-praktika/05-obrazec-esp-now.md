# 05. Узор: ESP-NOW Вокі

[← SPI Slave](04-obrazec-spi-slave.md) · [да модуля](README.md) ·
[прыклады](examples/README.md)

Задача: Вока адпраўляе Мозгу кароткі пакет падзеі без роуцера.

Жывой прыклад. Пакет падзеі — 16 байт: хто, што, напружанне батарэі,
лічыльнік. Адпраўка — адзін выклік `esp_now_send()`. А вось да яго —
дванаццаць крокаў ініцыялізацыі: NVS, netif, event loop, Wi-Fi, канал,
peer. Хто піша толькі `esp_now_init()` і ўдзіўляецца, што не
адпраўляецца, той прапусціў адзінаццаць крокаў з двенадцаці.

## Крок 0. Карта

Модуль 12: чып-чып без роуцера → ESP-NOW → загаловак `esp_now.h`,
кампанент `esp_wifi`. Але аднаго `esp_now_init()` мала.

## Крок 1. Прыклад

```text
$IDF_PATH/examples/wifi/espnow/
  README.md
  main/espnow_example_main.c
  main/espnow_example.h
  main/Kconfig.projbuild
```

Чытаць README і Kconfig: канал, рэжым STA/AP, PMK, power save і
даўжыня пакета ў прыкладзе задаюцца канфігурацыяй.

## Крок 2. Поўная цепочка ініцыялізацыі

Па офіцыальнаму прыкладу 5.3.2 парадак такі:

1. `nvs_flash_init()`; пры `ESP_ERR_NVS_NO_FREE_PAGES` ці
   `ESP_ERR_NVS_NEW_VERSION_FOUND` прыклад сцірае NVS і паўтарае.
   У працоўным прыладзе сціранне NVS — рашэнне праекта: там могуць
   ляжаць прывязка і налады, моўчкі сціраць нельга.
2. `esp_netif_init()`.
3. `esp_event_loop_create_default()`.
4. `esp_wifi_init(&cfg)`.
5. `esp_wifi_set_storage(WIFI_STORAGE_RAM)`, калі налады Wi-Fi
   не павінны пісацца ў Flash.
6. `esp_wifi_set_mode(WIFI_MODE_STA)` для Вокі-станцыі.
7. `esp_wifi_start()`.
8. `esp_wifi_set_channel(channel, WIFI_SECOND_CHAN_NONE)`.
9. `esp_now_init()`.
10. Callbacks send/recv, калі патрэбныя пацвярджэння і прыём.
11. `esp_now_add_peer()` з заполненнымі `peer_addr`, `channel`,
    `ifidx = ESP_IF_WIFI_STA`, `encrypt`.
12. `esp_now_send(peer_mac, packet, len)`.

Peer нельга опісываць толькі MAC і каналам: `ifidx` павінен супадаць
з інтэрфейсам Wi-Fi, канал peer — з каналам радзіо, інакш адпраўка
будзе падаць ці сыходзіць не туды. Broadcast MAC
`FF:FF:FF:FF:FF:FF` таксама дадаецца як peer, калі патрэбны broadcast.

Callback ESP-NOW вызываецца з Wi-Fi task: там нельга рабіць доўгую
працу, пісаць файлы і чакаць. Callback толькі кладзёт падзея ў
чарга, апрацоўка — у сваёй задачы. Успех `esp_now_send()` азначае
пастаноўку ў адпраўку, вынік дастаўкі глядзець у send callback,
а прыкладнае пацвярджэнне Мозга — асобным пакетам пратакола.

## Свой кампанент

`examples/esp32s3-search-demo/components/eye_espnow/`:

- публічны API: `eye_espnow_init(channel, peer_mac)` і
  `eye_espnow_send_motion()`;
- рэалізацыя хавае NVS/netif/event/Wi-Fi/ESP-NOW;
- CMake: `REQUIRES esp_common`,
  `PRIV_REQUIRES esp_wifi nvs_flash esp_netif esp_event`.

MAC Мозга ў прыкладзе — placeholder з канфіга выкліку, у працоўным Воку
ён бярэцца з прывязкі/NVS, а не зашываецца выдуманным адрасам.
Канал абодвух прылад павінен супадаць; калі Мозг сядзіць на роуцере,
канал задае роуцер і можа мяняцца — і Вока на старым канале будзе
крічаць у пустоту, формально без адзінай памылкі. На жалезе не
правяралася.
