# 06. Як уладкаваны праект ESP-IDF

[← ESP-NOW](05-obrazec-esp-now.md) · [да модуля](README.md) ·
[далей: праект STM32G474](07-ustroystvo-proekta-stm32g474.md)

Жывой прыклад. У праекце дзесяць осознанных наладаў — PSRAM уключаная,
Flash 8 Міб, свая табліца раздзелаў. Яны ляжаць у `sdkconfig.defaults`
на дзесяць радкоў. А побач `sdkconfig` на тысячы радкоў: поўная
канфігурацыя, якую сгенеріровала сістэма. Комміціць трэба дзесяць
радкоў смысла, а не тысячы радкоў следствія. Хто комміціт следствіе,
той потым не можа тлумачіть, чым яго праект адрозніваецца ад
стандартнага.

Праект ESP-IDF — не адна папка з `main.c`, а набор кампанентаў,
канфігурацыі і табліцы раздзелаў, які CMake збірае ў вобразы
bootloader, partition table і дадатка.

## Дрэва

```text
project/
  CMakeLists.txt          верхні ўзровень: падключыць IDF, імя праекта
  sdkconfig.defaults      васпроізводзімыя налады праекта
  sdkconfig               сгенерірованная поўная канфігурацыя
  partitions.csv          свая табліца раздзелаў, калі патрэбная
  main/
    CMakeLists.txt        рэгістрацыя кампанента main
    main.c                app_main(), зборка сістэмы з кампанентаў
    Kconfig.projbuild     свае налады праекта для menuconfig
  components/
    eye_adc/
      CMakeLists.txt      залежнасці кампанента
      include/eye_adc.h   публічны інтэрфейс
      eye_adc.c           рэалізацыя
    eye_spi/
    eye_espnow/
  managed_components/     скачанныя залежнасці Component Manager
  dependencies.lock       зафіксірованныя версіі managed components
  build/                  сгенерірованная зборка
  .gitignore
```

Не кожны файл обязацелен. Мінімальны праект — верхні
`CMakeLists.txt` і `main/` з кодам і сваім `CMakeLists.txt`.

## Файлы па назначенню

### Верхні `CMakeLists.txt`

```cmake
cmake_minimum_required(VERSION 3.16)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(esp32s3_search_demo)
```

Падключае сборочную сістэму ESP-IDF і задае імя праекта. Тут ж
пры неабходнасці абмяжоўваюць спіс кампанентаў, задаюць
`EXTRA_COMPONENT_DIRS`, версію і іншыя параметры праекта. Парадак
радкоў важны: спачатку `project.cmake`, потым `project(...)`.

### `main/CMakeLists.txt`

Рэгістріруе кампанент `main`: зыходнікі, include-папкі,
залежнасці. `main` асабліўы і аўтаматычна патрабуе ўсе кампаненты
зборкі, таму REQUIRES у прыкладах часта адсутствуе. Гэта зручнасць
для дадатка, а не ўзор для сваіх бібліоцек.

### `main/main.c`

Кропка ўваходу `app_main()`. Добрая роль `main` — сабраць сістэму:
ініцыялізаваць кампаненты ў правільным парадку, стварыць задачы,
связаць чаргі. Драйверная кухня і пратаколы жывуць у кампанентах,
інакш `main.c` ператвараецца ў звалку, дзе ADC, радзіо і бізнес-логіка
ляжаць адной кучей і мяняюцца толькі разам.

### `components/<імя>/`

Сабственны кампанент: публічны загаловак у `include/`, рэалізацыя
ў `.c`, залежнасці ў `CMakeLists.txt`. Кампанент ESP-IDF можа
таксама ўтрымліваць `Kconfig`, `idf_component.yml`, тэсты і прыклады.
Мяжа кампанента — гэтая мяжа адказнасці і залежнасцяў.

### `sdkconfig.defaults` і `sdkconfig`

- `sdkconfig.defaults` — кароткі спіс осознанных наладаў праекта:
  target-залежмыя опцыі, PSRAM, памер Flash, partition table,
  узроўні логаў. Яго комміцят.
- `sdkconfig` — поўная сгенерірованная канфігурацыя пасля
  `set-target`/`menuconfig`. Яна залежыць ад версіі IDF і локальных
  выбараў. Звычайна яе не комміцят, калі праект васпроізводзіцца з
  `sdkconfig.defaults`; калі каманда вырашыла фіксаваць дакладную
  канфігурацыю, гэта асобнае відавочнае рашэнне.
- `sdkconfig.old` — рэзервовая копія пасля змянення канфігурацыі,
  не зыходнік.

`idf.py menuconfig` рэдагуе канфігурацыю праз Kconfig.
Свае параметры праекта опісываюць у `main/Kconfig.projbuild` ці
`Kconfig` кампанента, а не магічнымі `#define` па ўсяму коду.

### `partitions.csv`

Табліца раздзелаў Flash: NVS, PHY init, factory/OTA app, storage.
Патрэбная, калі стандартной табліцы мала: OTA A/B, вялікі NVS,
LittleFS/FAT, coredump. У `sdkconfig.defaults` указываюць
`CONFIG_PARTITION_TABLE_CUSTOM=y` і імя файла. Памылка ў табліцы
можа сцерці даныя ці зрабіць OTA невозможной, таму памеры
і зрушэння правяраюць да прашыўкі.

### `managed_components/` і `dependencies.lock`

Component Manager скачывае знешнія кампаненты па
`idf_component.yml` у `managed_components/`. Гэтую папку звычайна не
комміцят: яна васпроізводзіцца. `dependencies.lock` фіксуе
разрешённыя версіі і хэшы; яго звычайна комміцят, каб зборка не
паплыла ад новага рэліза залежнасці.

### `build/`

Сгенерірованныя аб'ектнікі, бібліоцекі, `sdkconfig.h`, ELF, MAP,
BIN, bootloader і partition table. Не рэдагаваць рукамі і не
комміціць. Чыстая праверка праекта — удаліць `build/` і сабраць
заново з зыходнікаў і `sdkconfig.defaults`.

## Як праходзіць зборка

1. `export.sh`/`export.ps1` наладжвае `IDF_PATH`, тулчейн і Python.
2. `idf.py set-target esp32s3` выбірае чып і перасоздаёт канфігурацыю.
3. CMake чытае верхні праект, находзіць кампаненты, раскрывае
   REQUIRES/PRIV_REQUIRES і Kconfig.
4. Генеріруюцца `build/config/sdkconfig.h` і правілы Ninja/Make.
5. Компіліруюцца кампаненты IDF і праекта, лінкуюцца ў ELF.
6. З ELF робяцца BIN дадатка, bootloader і partition table;
   MAP паказвае, што заняло Flash/RAM.
7. `idf.py flash` піша вобразы па адрасах табліцы раздзелаў,
   `monitor` паказвае лог і дзекодзіруе адрасы падзенняў па ELF.

## Што комміціць

Комміціць: зыходнікі, загалоўкі, CMakeLists, Kconfig,
`sdkconfig.defaults`, `partitions.csv`, `idf_component.yml`,
`dependencies.lock`, README, тэсты, `.gitignore`.

Не комміціць: `build/`, `sdkconfig`, `sdkconfig.old`,
`managed_components/`, ELF/BIN/MAP як звычайныя зыходнікі, секреты,
паролі Wi-Fi, ключы подпісу. Релізны BIN захоўваюць як арцефакт рэліза
з версіяй і кантрольнай сумай, а не як замену зыходнікам.
