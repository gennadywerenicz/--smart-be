# 08. Параўнанне прылады праектаў ESP-IDF і STM32G474

[← праект STM32](07-ustroystvo-proekta-stm32g474.md) ·
[да модуля](README.md) ·
[далей: пошук STM32](09-poisk-stm32g474.md)

Жывой прыклад. Адзін і той жа пытанне «дзе задаецца карта Flash» мае
два розных адрасы: у ESP-IDF — `partitions.csv`, у STM32 — linker
script. Хто шукае partitions.csv у праекце STM32, той не знойдзе нічога
і зробіць неверны вывод. Параўнанне ніжэй — шпаргалка, куды глядзець
у кожным міре.

| Пытанне | ESP-IDF | STM32G474 |
|---|---|---|
| Адзінка кода | Кампанент з CMake і залежнасцямі | Модуль/папка; залежнасці задае Makefile/CMake/IDE |
| Кропка ўваходу | `app_main()` | `main()` пасля startup і SystemInit |
| Канфігурацыя | Kconfig, `sdkconfig.defaults`, menuconfig | `.ioc` CubeMX, `hal_conf.h`, defines |
| Генератар | Прыклады і кампаненты; піны ў кодзе/Kconfig | CubeMX генеріруе init, MSP, перарывання |
| Драйверы | Кампаненты IDF, REQUIRES/PRIV_REQUIRES | CMSIS + HAL/LL у Drivers |
| Карта Flash | Partition table CSV | Linker script і адрасы секці |
| RAM/стэк/куча | Кампаненты, heap caps, стэкі задач FreeRTOS | Linker script, startup, секцыі .data/.bss |
| Зборка | `idf.py build`, CMake+Ninja/Make | CubeIDE, Makefile ці CMake + arm-none-eabi-gcc |
| Прашыўка | esptool па UART/USB, адрасы з partition table | ST-LINK/SWD, CubeProgrammer/OpenOCD |
| Адладка | Лог, coredump, GDB/OpenOCD па JTAG/USB | SWD, рэгістры, HardFault, MAP/ELF |
| OTA | Устроенныя OTA раздзелы і rollback | Bootloader і карта Flash праектуюцца асобна |
| Галоўны ріск навічка | Прапусціць кампанент/Kconfig/partition | Сцерці USER CODE, неверны linker/startup/AF |

Кропкі ўваходу побач — розніца міраў у дзесяці радках:

```c
/* ESP-IDF: main/main.c. FreeRTOS вузей запушчаная да app_main,
   задачы і чаргі можна ствараць адразу. */
void app_main(void)
{
    /* init кампанентаў, xTaskCreate...; вяртанне з app_main — норма */
}
```

```c
/* STM32: Core/Src/main.c. Да main() адработалі startup і SystemInit(),
   далей усё рукамі ці генератарам. */
int main(void)
{
    HAL_Init();
    SystemClock_Config();   /* такты: у ESP гэта sdkconfig, тут — код */
    MX_GPIO_Init();         /* сгенеріровано CubeMX, праўкі — у USER CODE */
    for (;;) {
        /* галоўны цыкл — ці osKernelStart(), калі праект з RTOS */
    }
}
```

І карта Flash — тая ж праўда, два формата. ESP-IDF, `partitions.csv`
(поўны прыклад —
[partitions-example.csv](../12-hranenie-i-karty/examples/partitions-example.csv)):

```
# Name,   Type, SubType, Offset,  Size
nvs,      data, nvs,     0x9000,  0x6000
factory,  app,  factory, 0x10000, 1M
ota_0,    app,  ota_0,   ,        1M
```

STM32, linker script `STM32G474RETx_FLASH.ld` — тая ж карта, але лінкеру:

```
/* MEMORY — дзе што ляжыць; секцыі .text/.data/.bss раскладываюцца ніжэй */
MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
  RAM   (xrw) : ORIGIN = 0x20000000, LENGTH = 96K
  CCMRAM (xrw): ORIGIN = 0x10000000, LENGTH = 32K
}
```

Хто шукае `partitions.csv` у праекце STM32, таму глядзець сюды; хто шукае
linker script у ESP — у `partitions.csv` і `sdkconfig`.

Агульны прінцып аднолькавы: канфігурацыя, драйверы, дадатак і
арцефакты зборкі не змешваць. Розніца ў тым, дзе жыве праўда:
у ESP-IDF — кампаненты+Kconfig+partitions, у STM32 — .ioc+linker+
startup+HAL/LL/CMSIS. Вывучыць трэба не дзве сістэмы наізусць, а для
кожнай — дзе яе праўда ляжыць.
