# 07. Як уладкаваны праект STM32G474

[← праект ESP-IDF](06-ustroystvo-proekta-esp-idf.md) ·
[да модуля](README.md) ·
[далей: параўнанне](08-sravnenie-proektov-esp-stm.md)

Жывой прыклад. Напісалі сваю функцыю прама ў `main.c`, усё працуе.
Праз тыдзень паменялі пін у CubeMX, перагенеріровалі праект — функцыя
знікла. Не таму, што CubeMX злой, а таму, што код ляжаў па-за
`USER CODE BEGIN/END`, і генератар чэсна перазапісаў свой файл.
У STM32-праекта свае правілы дома, і іх трэба ведаць да першай
перагенерацыі, а не пасля.

Параллельны раздзел, не прадолженне ESP-IDF. У STM32 няма адзінага
`idf.py` і кампанентаў з REQUIRES: праект звычайна генеріруе CubeMX,
збірае CubeIDE/Makefile/CMake, а карта памяці задаецца linker script.

## Варыянт CubeMX + CubeIDE

```text
project/
  project.ioc                 канфігурацыя CubeMX
  .project, .cproject         метаданныя CubeIDE/Eclipse
  Core/
    Inc/                      загалоўкі дадатка і канфігурацыі
      main.h
      stm32g4xx_hal_conf.h    якія HAL-модулі ўключаныя
      stm32g4xx_it.h
    Src/
      main.c                  main(), SystemClock_Config(), MX_*_Init()
      stm32g4xx_hal_msp.c     піны, такты, DMA, NVIC для HAL
      stm32g4xx_it.c          апрацоўшчыкі перарыванняў
      system_stm32g4xx.c      SystemInit, VTOR, FPU, clock defaults
  Drivers/
    CMSIS/
      Core/Include/           core_cm4.h і ARM CMSIS
      Device/ST/STM32G4xx/
        Include/stm32g474xx.h рэгістры і біты канкрэтнага чыпа
        Source/Templates/     system/startup шаблоны
    STM32G4xx_HAL_Driver/
      Inc/                    HAL і LL загалоўкі
      Src/                    HAL зыходнікі; LL у асноўным header-only
  Middlewares/                FreeRTOS, USB, FatFs і т.п., калі выбраныя
  USB_DEVICE/                 сгенерірованны USB device stack, калі патрэбны
  startup_stm32g474xx.s       табліца вектараў і Reset_Handler
  STM32G474RETX_FLASH.ld      linker script Flash/RAM/CCM/стэк/куча
  Debug/ ці Release/        сгенерірованная зборка CubeIDE
```

### `.ioc`

Файл канфігурацыі CubeMX: чып, піны, AF, тактовае дрэва,
перыферыя, DMA, NVIC, middleware, налады генерацыі. Гэта зыходнік
канфігурацыі, яго комміцят. Але `.ioc` не замяняе схему платы і не
даказывае, што выбранныя піны бяспечныя на рэальным жалезе.

Код пальзовацеля ў сгенерірованных файлах пішуць паміж
`USER CODE BEGIN/END`, інакш паўторная генерацыя CubeMX яго сотрэ.
Сваю логіку лепей выносіць у асобныя модулі па-за генеріруемых файлаў.

### `Core/Inc` і `Core/Src`

Дадатак і сгенерірованная ініцыялізацыя. `main.c` звычайна ўтрымлівае
`HAL_Init()`, `SystemClock_Config()`, `MX_GPIO_Init()` і цыкл ці
сазданне задач FreeRTOS. `stm32g4xx_hal_msp.c` — нізкоуроўневая частка
HAL: уключэнне тактаў, GPIO AF, DMA і перарывання канкрэтнай перыферыі.
`stm32g4xx_it.c` — імёны апрацоўшчыкаў павінны супадаць з табліцай
вектараў startup.

### `Drivers/CMSIS`

- CMSIS Core: ядро Cortex-M4, NVIC, SysTick, intrinsics.
- CMSIS Device: `stm32g474xx.h` з адрасамі рэгістраў, структурамі
  перыферыі і бітовымі маскамі. Гэта аснова рэгістровага кода:
  `ADC1->CR`, `RCC->AHB2ENR`, `GPIOA->MODER`.
- System/startup templates: пачатковая ініцыялізацыя і вектары.

### `Drivers/STM32G4xx_HAL_Driver`

HAL — стан, handle, callbacks, блокіруюшчые і IT/DMA API.
LL — тонкія inline-функцыі паверх рэгістраў, у асноўным загалоўкі.
Уключэнне HAL-модуляў задаецца `stm32g4xx_hal_conf.h`; калі модуль
выключаны, яго загаловак/зыходнік можа не ўчаствоваць у зборцы.
LL init-функцыі могуць патрабаваць `USE_FULL_LL_DRIVER`.

### Startup

`startup_stm32g474xx.s`: табліца вектараў, пачатковы стэк,
`Reset_Handler`, копірованне `.data` з Flash у RAM, абнуленне
`.bss`, выклік `SystemInit()`, конструктораў і `main()`. Неверны
startup ці вектар перарывання дае HardFault да пальзовацельскага кода.

### Linker script

`STM32G474RETX_FLASH.ld` задае MEMORY: Flash, SRAM, CCMRAM,
адрасы секці `.isr_vector`, `.text`, `.rodata`, `.data`, `.bss`,
кучу і стэк. Для bootloader/OTA карта Flash мяняецца ўсвядомлена.
CCM нельга бездумно аддаваць DMA: у G474 DMA ходзіць у CCM праз alias,
а не па базаваму адрасу CPU.

## Варыянт Makefile/CMake без CubeIDE

```text
project/
  Makefile ці CMakeLists.txt
  cmake/arm-none-eabi-gcc.cmake  toolchain file, калі CMake
  Core/Inc, Core/Src
  Drivers/CMSIS, Drivers/STM32G4xx_HAL_Driver
  startup_stm32g474xx.s
  STM32G474RETX_FLASH.ld
  build/
    project.elf
    project.map
    project.bin
    project.hex
```

Makefile/CMake відавочна перачысляюць зыходнікі, include paths, defines
(`STM32G474xx`, `USE_HAL_DRIVER` пры HAL), флагі Cortex-M4F,
linker script і бібліоцекі. Тут няма магіі CubeIDE: забыў зыходнік
HAL, startup ці define — атрымаў undefined reference ці пустой вобраз.

## Арцефакты зборкі

- `.elf` — ісполняемы файл з сімваламі для адладчыка.
- `.map` — куды лінкер паложыў секцыі і сімвалы, памеры Flash/RAM.
- `.bin` — сыры вобраз для запісу па зададзенаму адрасу.
- `.hex` — Intel HEX з адрасамі.
- `.list`/`.lst` — дзізассемблер, калі генеріруецца.

## Як праходзіць зборка і прашыўка

1. CubeMX па `.ioc` генеріруе ініцыялізацыю і капіруе драйверы.
2. `arm-none-eabi-gcc` кампілюе Core, Drivers, middleware, startup.
3. Лінкер па `.ld` збірае ELF і MAP, правярае перапаўненне памяці.
4. `objcopy` робіць BIN/HEX.
5. ST-LINK праз SWD піша Flash, скідавае чып і дае адладку;
   CubeProgrammer/OpenOCD робяць тое ж без IDE.

## Што комміціць

Комміціць: `.ioc`, Core, свае модулі, startup, linker script,
Makefile/CMake, канфігурацыю HAL, README, тэсты. Драйверы CubeG4
комміцят ці фіксуюць версію пакета і спосаб палучення; моўчкі
змешваць версіі HAL/CMSIS нельга.

Не комміціць: `Debug/`, `Release/`, `build/`, аб'ектнікі, ELF/BIN/HEX/MAP
як зыходнікі, локальныя шляху IDE, секреты. Релізную прашыўку захоўваюць
арцефактам з версіяй, адрасам запісу і кантрольнай сумай.
