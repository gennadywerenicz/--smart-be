# Падручнік распрацоўкі на STM32G474

Ідэя і зыходнікі: Генадзь Вярэніч (Gennady Werenicz).
Уяві звычайную першую задачу: датчык нагрэўся да 60 °C — вентылятар
уключыўся, астыў да 55 °C — выключыўся, провад датчыка абарваўся —
вентылятар уключаны і гарыць аварыя, а не цішыня. Пяць радкоў логікі.
А вакол іх — апора ADC, час выбаркі, дрыжанне кнопкі, бяспечны
стан пры скідзе і пытанне, чаму код ADC скача на ±3. Вось пра
гэты «вакол» і падручнік: як давесці прыладу ад ідэі да рэчы,
якая не хлусіць і не торгаецца.

Гэта агульны падручнік для любога ўзроўню: ад першай працоўнай прылады да
трохфазнага прывада. Без Arduino: HAL, LL і рэгістры праз CMSIS-імёны
выгляду `TIM1->CR1` — кампілятар праверыць імя, а адрас лічбамі пераблытаеш
моўчкі і надоўга.

## Як чытаць

Не абавязкова запар, як раман. Тры спосабу, усе чэсныя:

1. **З нуля і па парадку** — модуль 00 (метад), потым 01–03 (ADC,
   таймеры, перарывання), практыка — трэніровачны праект ТЗ-1…ТЗ-10
   у модулі 06. Кожны наступны модуль абапіраецца на папярэдні.
2. **Па задачы** — «патрэбны ШІМ», «ADC шуміць», «кнопка спрацоўвае тры
   разы». Тады адразу ў патрэбны модуль ці ў
   [навігатар прыёмаў](NAVIGATOR-PRIEMOV.md): там пошук па задачы,
   сімптому, тыпу даных і перыферыі.
3. **Як даведнік** — шпаргалкі і табліцы ў модулях для таго і ляжаць,
   каб падглядаць. Зубрыць рэгістры не трэба, трэба ведаць, дзе
   глядзець і што праверыць прыборам.

Унутры модуляў парадак адзін: спачатку простая карціна і прыклад з
лічбамі, потым механізм і формула, потым код, у канцы — тонкасці і
тыповыя памылкі. Калі прыклад з лічбамі зразумелы, формула вузей не страшна:
яна проста запісвае той жа прыклад коратка.

Што дзе далей па нумарах, коратка. Модулі 00–03 — база: метад, ADC,
таймеры, перарывання. 04 — трохфазны прывад 380/400 В і FOC, 05 —
навучальны асцылограф на ADC і яго чэсныя мяжы, 06 — трэніровачны
праект ТЗ-1…ТЗ-10. Далей надбудовы па інтарэсах: 07 — Edge AI побач
з прыладай (навучанне без уцечкі, адзіны інтэрфейс мадэляў,
бяспечная адмова), 08 — сачыльны прывад (серва на рэгістрах, пратакол
з CRC, Калман і PID), 09 — апрацоўка відарысаў без ШІ (трэкінг
каляровай плямы на верхнім узроўні і на самім G474), 10 — bootloader і
OTA (слоты A/B, дзве копіі bootinfo, pending/mark-valid, адкат на
Nucleo без знешняй Flash, OTA па паветру праз ESP32-S3 шлюз).

Модулі 11–16 — «другі паверх», які патрэбны ўсім, але не ў першы дзень:
11 — памяць (стэк, куча, PSRAM ESP32-S3, секцыі і лінкер STM32,
аўтамабільныя ЭБК), 12 — захоўванне і карты магчымасцяў (NVS, ESP32-S3,
G474, SDMMC супраць SPI slave), 13 — практыка пошуку (ESP-IDF
examples/.h/REQUIRES, прылада праектаў ESP-IDF і STM32G474,
CubeG4/RM0440, HAL→LL→рэгістры на ADC), 14 — логіка на C (структуры,
масівы, SPSC ring, стэк, умовы, час, enum/state machine, шаблон
модуля), 15 — зборнік прыёмаў з ТЗ-1…ТЗ-6 (інтэрпаляцыя і цана
дзялення, fixed-point, EMA, oversampling, гістэрэзіс, FAULT, рампа,
PID, debounce, DMA), 16 — bare-metal без CubeIDE (дакументы, аркуш
рэгістраў, startup, linker, зборка, прашыўка, крыніцы алгарытмаў).

## Навігатар прыёмаў

Ведаеш сімптом, але не ведаеш, як называецца прыём? Вентылятар шчоўкае
каля парога, EMA «захрасла», налады злятаюць пасля адключэння жыўлення —
з гэтым сюды: [NAVIGATOR-PRIEMOV.md](NAVIGATOR-PRIEMOV.md). Гэта скразны
каталог па падручніку і ўроках ТЗ-1…ТЗ-10: задача, сімптом, тып даных,
перыферыя і метад вядуць у існуючы ўрок і код, змест урокаў
не дублюецца.

## Дрэва

Карта папок цалкам — каб бачыць, што наогул ёсць, і не шукаць файл
усляпую. Чытаць дрэва не трэба, яно для арыентацыі.

```
stm32g474-textbook/
  README.md                  гэтая карта
  00-start/                  метад: алгарытм, слоўнік, кантрольныя спісы
    ALGORITM-G474.md
    elektronshik/            маршрут электроншчыка: матор+АЎР, шпаргалка, разлікі
      README.md              індэкс раздзела
      01-marshrut-motor-avr.md
      02-shpargalka-g474.md
      03-raschety.md
      examples/              калькулятар разлікаў і тэсты
  01-adc/                    ADC: ад першага замеру да dual і асцылографа
    ADC-G474.md
    examples/adc_g474_example.c
  02-timers/                 таймеры, ШІМ, энкодэр, матары нізкага напружання
    TIMERS-G474.md
    examples/timers_g474_example.c
  03-interrupts/             перарывання: кнопка, UART, NVIC, FreeRTOS, HardFault
    INTERRUPTS-G474.md
    examples/interrupts_g474_example.c
  04-motors-380v/            трохфазны прывад 380/400 В, HRTIM, DMA burst, абароны
    INVERTER-380V-G474.md
    foc-avto/                FOC для аўто, матор з разборкі: індэкс, fail-safe,
                             матэматыка+код, аўтаідэнтыфікацыя, абмежавання/тэсты
    examples/inverter_timers_advanced_example.c
  05-scope/                  навучальны асцылограф на ADC: мяжы і схема
    README.md
  06-projects/
    termokontroller-tz/      трэніровачны праект ТЗ-1…ТЗ-10
      tz1-tz2/               урокі ТЗ-1…ТЗ-10, інтэрпаляцыя, тэсты логікі
  07-edge-ai/                Edge AI: навучанне, інтэрфейс, бяспечная адмова
    README.md
    examples/                Python: інтэрфейс, vision, audio TFLite,
                             пласт рашэння, галоўны цыкл, тэсты
  08-tracking-drive/         сачыльны прывад: G474 серва, UART seq+CRC,
    README.md                watchdog/fail-safe, Калман, PID
    examples/                C на рэгістрах + Python верхняга ўзроўню, тэсты
  09-image-tracking-no-ai/   відарыса без ШІ: трэкінг плямы HSV/OpenCV
    README.md                і C на G474, камера без DCMI, каліброўка
    examples/                Python OpenCV + C трекер плямы, тэсты
  10-bootloader-ota/         bootloader/OTA: A/B, bootinfo, адкат, UART
    README.md                DBANK, mark-valid, подпіс супраць CRC
    examples/                C логіка+HAL скелеты, linker scripts, тэсты
  11-pamyat/                 памяць: стэк, куча, malloc/new, PSRAM,
    README.md                індэкс і ключавыя словы пошуку
    01-osnovy-stek-kucha.md  база: статыка, уцечкі, фрагментацыя, пулы
    02-esp32s3-psram.md      SRAM/кэш, heap_caps, стэкі задач, DMA
    03-stm32-linker.md       секцыі, CCM, лінкер, знешняя памяць
    04-avtomobilnye-ecu.md   MISRA, AUTOSAR, ECC, lockstep, NVRAM
    05-ukazateli-struktury.md паказальнікі, padding, спіс, кальцо PSRAM
    06-shiny-adresnoe-prostranstvo-g474.md I/D/S-bus, BusMatrix, AHB/APB
    examples/                пул, паказальнікі/спіс, карта адрасаў, тэсты
  12-hranenie-i-karty/       захоўванне і карты: NVS, ESP32-S3, G474, SD
    README.md                індэкс і ключавыя словы пошуку
    01-hranenie-nvs.md       тры ліца NVS, выбар хранілішча
    02-karta-esp32s3.md      карта магчымасцяў ESP32-S3, IDF 5.x
    03-karta-stm32g474.md    карта магчымасцяў G474
    04-sdmmc-spi-glaz.md     SDMMC host супраць SPI slave Вокі
    examples/                partitions.csv, выбар хранілішча, тэсты
  13-esp-idf-praktika/       практыка: пошук ESP-IDF/STM32, праекты
    README.md                індэкс і ключавыя словы пошуку
    01-poisk-bez-google.md   examples/README/.h ESP-IDF 5.3.2
    02-requires.md           REQUIRES/PRIV_REQUIRES, асаблівы main
    03-obrazec-adc.md        узор ADC ESP32-S3
    04-obrazec-spi-slave.md  SPI Slave, DMA-буфер і PSRAM
    05-obrazec-esp-now.md    NVS/netif/event/Wi-Fi/ESP-NOW/peer
    06-ustroystvo-proekta-esp-idf.md дрэва, sdkconfig, partitions
    07-ustroystvo-proekta-stm32g474.md CubeMX/CMake, Core/Drivers
    08-sravnenie-proektov-esp-stm.md параўнанне праектаў
    09-poisk-stm32g474.md    CubeG4 Examples/HAL/LL/RM0440/CMSIS
    10-hal-ll-registry-adc.md HAL→LL→рэгістры ADC PA0
    examples/                ESP32-S3 праект і ADC G474 на рэгістрах
  14-logika-c/               логіка C: структуры, ring, стэк, час
    README.md                індэкс і ключавыя словы пошуку
    01-struktury-massivy.md  канфіг/стан, const/NULL/size_t
    02-koltsevoy-bufer.md    SPSC, atomic, ёмістасць N, перапаўненне
    03-stek.md               LIFO праз count, мяжы
    04-usloviya-cikly-vremya.md guard, гістэрэзіс, debounce, тайм-аўты
    05-state-machine-shablon-modulya.md enum, wire-format, .h/.c
    examples/                чыстая логіка і host-тэсты
  15-priemy/                 зборнік прыёмаў ТЗ-1…ТЗ-6 па сімптому
    README.md                індэкс, пошук па сімптому, ключавыя словы
    01-interpolyaciya-cena-deleniya.md нахіл Δy/Δx, кусочная табліца
    02-fixed-point.md        спачатку ўмножыць, потым дзяліць, Q4/Q8
    03-ema-oversampling.md   дэмпфер стрэлкі, пачка замераў, dither
    04-gisterezis-mertvaya-zona-fault.md парогі, split-range, аварыя
    05-srednee-maksimum-rampa.md два датчыка, slew-rate
    06-pid-nastroyka.md      P/I/D, anti-windup, сімптомы налады
    07-state-machine-debounce.md стану без ёлкі, кнопкі
    08-ukazateli-kasty-dma-fayly.md адрасы, касты, .h/.c
    examples/                чыстая логіка прыёмаў і host-тэсты
  16-bare-metal-g474/        без CubeIDE: RM0440, аркуш, рэгістры, зборка
    README.md                індэкс і ключавыя словы пошуку
    01-dokumenty-i-pamyat.md datasheet/RM0440/errata/PM0214, памяць
    02-rcc-gpio-adc-tim.md   RCC, MODER/AF, ADC, TIM/PWM
    03-i2c-usart-nvic.md     TIMINGR, BRR, NVIC, EXTI/debounce
    04-startup-linker-sborka-proshivka.md startup, linker, OpenOCD
    05-istochniki-algoritmov.md ТАК/PID/Smith/Kalman/feedforward
```

## Маршруты

Адзін падручнік, розныя ўваходы. Выбірай маршрут пад сваю задачу, а не пад
«правільны парадак»: электроншчыку з матаром не патрэбны шлях навічка, а
навічку рана ў FOC. Унутры маршрута парадак вузей прадуман.

**Электроншчык з базавай C.** `00-start/ALGORITM-G474.md` як метад, потым
`00-start/elektronshik/` па файлах: маршрут матор+АЎР, шпаргалка G474,
разлікі з тэстамі. Далей модулі па задачы, без дублявання алгарытма.

**Навічок.** `00-start` цалкам па кроках са скразным прыкладам ТЗ-1, потым
`01-adc` узровень 1, `02-timers` узровень 1–2, `03-interrupts` узроўні 1–2.
Практыка — праект `06-projects/termokontroller-tz`, ТЗ па парадку.

**Працоўны ўзровень.** `00-start` як кантрольны спіс метаду, `01-adc` узроўні 2–3
(таймер+DMA, скан, дыягностыка), `02-timers` узровень 2–3 (ШІМ, энкодэр,
захоп), `03-interrupts` узроўні 2–4 (флагі, прыярытэты, FreeRTOS).

**Прафі.** `01-adc` узроўні 4–5 (dual simultaneous, сінхронны ток,
асцылограф), `04-motors-380v` цалкам, `03-interrupts` узровень 5
(HardFault і пасмертная дыягностыка), `05-scope`.

**Edge AI.** `07-edge-ai` пасля працоўнага ўзроўню: спачатку алгарытм
навучання і раздзяленне даных без уцечкі, потым інтэрфейс на фейковых
мадэлях (`examples/test_edge_ai.py`), потым свой дэтэктар за тым ж
кантрактам. Небяспека лічыць пласт рашэння, а не мадэль па score.

**Сачыльны прывад.** `08-tracking-drive` пасля `02-timers` і
`03-interrupts`: спачатку G474 частка (TIM2 PWM, UART пратакол seq+CRC,
slew-rate, watchdog), потым верхні ўзровень (Калман па пеленгу з
прадказаннем на затрымку, PID у градусах), тэсты
`examples/test_tracking_drive.py` і скразны прыклад з лічбамі.

**Відарыса без ШІ.** `09-image-tracking-no-ai` пасля
`08-tracking-drive`: спачатку HSV/OpenCV на верхнім узроўні, потым той жа
алгарытм на G474 (кампаненты, вароты, гістэрэзіс), захоп камеры без
DCMI і каліброўка парогаў. Цэнтр плямы адсюль ідзе ў Калман/PID
модуля 08.

**Bootloader і OTA.** `10-bootloader-ota` пасля `00-start` і
`03-interrupts`: спачатку карта Flash і DBANK, потым чыстая логіка
bootinfo і яе тэсты, скачок bootloader, прыём вобраза кавалкамі па UART,
спецыально сломанны pending з адкатам і OTA па паветру праз
ESP32-S3 шлюз (подпіс правярае G474). Асноўная частка — G474 Nucleo.

**Памяць.** `11-pamyat` асобным урокам пасля `00-start`: мэта і
маршрут чытання ў README модуля, потым асновы стэка/кучы, ESP32-S3 і
PSRAM, STM32 і лінкер, аўтамабільныя ЭБК, паказальнікі/структуры,
шыны і адраснае пространство G474, прыклады з тэстамі, кантрольныя
пытанні і задання. Чытаць да большых буфераў, DMA і OTA.

**Захоўванне і карты.** `12-hranenie-i-karty` пасля модуля 11: спачатку
NVS і выбар хранілішча, потым карта свайго чыпа, SDMMC/SPI — калі
паяўляецца карта ці фотапастка.

**Практыка пошуку.** `13-esp-idf-praktika` пасля модуля 12: спачатку
пошук ESP-IDF і REQUIRES, потым узоры ADC/SPI/ESP-NOW, прылада
праектаў ESP-IDF і STM32G474, пошук CubeG4/RM0440 і пераход
HAL→LL→рэгістры.

**Логіка на C.** `14-logika-c` пасля модуля 11 ці параллельно з
практыкай: структуры і масівы, SPSC ring, стэк, умовы і час,
state machine і шаблон модуля з host-тэстамі.

**Прыёмы.** `15-priemy` — даведнік па сімптому з ТЗ-1…ТЗ-6:
інтэрпаляцыя, fixed-point, EMA/oversampling, гістэрэзіс і FAULT,
сярэдняе/максімум, рампа, PID, state machine, debounce, паказальнікі/DMA.
Падробнасці застаюцца ў ўроках ТЗ, тут механізм і мяжы.

**Bare-metal без CubeIDE.** `16-bare-metal-g474` пасля `00-start` і
модуля 13: дакументы і памяць, аркуш рэгістраў RCC/GPIO/ADC/TIM,
I2C/USART/NVIC, startup/linker/CMSIS, зборка arm-none-eabi, прашыўка
OpenOCD/ST-Link і бібліографія алгарытмаў.

## Модулі і код

Шпаргалка: модуль, што ўнутры, дзе код. Падробнасці — у саміх модулях,
тут толькі каб хутка знайсці патрэбную папку.

| Модуль | Што ўнутры | Код |
|---|---|---|
| 00-start | Метад распрацоўкі, слоўнік, скразны прыклад, кантрольныя спісы; маршрут электроншчыка матор+АЎР, шпаргалка і разлікі асобнымі файламі | `00-start/elektronshik/examples/` |
| 01-adc | Апора, каліброўка, sampling, DMA, dual, scope | `01-adc/examples/` |
| 02-timers | PSC/ARR, TRGO, ШІМ, энкодэр, захоп, матары НН | `02-timers/examples/` |
| 03-interrupts | EXTI, флагі, ORE, NVIC, FreeRTOS, HardFault | `03-interrupts/examples/` |
| 04-motors-380v | VFD супраць свайго інвертара, шына, ключы, HRTIM, абароны; падраздзел foc-avto: fail-safe, FOC-матэматыка, аўтаідэнтыфікацыя матара з разборкі | `04-motors-380v/examples/`, `04-motors-380v/foc-avto/examples/` |
| 05-scope | Мяжы навучальнага асцылографа на ADC | у `01-adc` узровень 5 |
| 06-projects | ТЗ-1…ТЗ-10 асобным трэніровачным праектам | па ТЗ |
| 07-edge-ai | Даныя без уцечкі, метрыкі, каліброўка, квантованне, кантракт назіранняў, бяспечная адмова | `07-edge-ai/examples/` |
| 08-tracking-drive | Серва PWM на рэгістрах, UART seq+CRC, watchdog/fail-safe, Калман па пеленгу, PID у градусах | `08-tracking-drive/examples/` |
| 09-image-tracking-no-ai | Трэкінг плямы без ШІ: HSV-маска, кампаненты, вароты, гістэрэзіс; C на G474, камера OV7670+FIFO без DCMI | `09-image-tracking-no-ai/examples/` |
| 10-bootloader-ota | Bootloader/OTA A/B: DBANK і карта Flash, дзве копіі bootinfo, pending/mark-valid, адкат, прыём па UART, OTA па паветру ESP32-S3 шлюзам, антыадкат і подпіс | `10-bootloader-ota/examples/` |
| 11-pamyat | Памяць асобна: стэк/куча/статыка, malloc/new/delete, уцечкі і фрагментацыя, ESP32-S3 SRAM/кэш/PSRAM і heap_caps, STM32 секцыі/CCM/лінкер, аўтамабільныя ЭБК MISRA/AUTOSAR, паказальнікі/структуры/padding/спіс, статычнае кальцо PSRAM, I/D/S-bus, BusMatrix і AHB/APB G474 | `11-pamyat/examples/` |
| 12-hranenie-i-karty | Захоўванне і карты магчымасцяў: тры ліца NVS і выбар хранілішча, карта ESP32-S3 па ESP-IDF 5.x, карта STM32G474, SDMMC host супраць SPI slave для Вокі фотапасткі | `12-hranenie-i-karty/examples/` |
| 13-esp-idf-praktika | Практыка пошуку і праектаў: ESP-IDF examples/README/.h, REQUIRES/PRIV_REQUIRES, ADC/SPI Slave/ESP-NOW узоры, прылада праектаў ESP-IDF і STM32G474, параўнанне, CubeG4/HAL/LL/RM0440/CMSIS, HAL→LL→рэгістры ADC PA0 | `13-esp-idf-praktika/examples/` |
| 14-logika-c | Логіка на C: канфіг/стан і enum, масівы з size_t count, SPSC ring на atomic з ёмістасцю N, стэк LIFO, guard clause, гістэрэзіс, debounce, час з перапаўненнем, state machine, wire-format пакета і шаблон модуля | `14-logika-c/examples/` |
| 15-priemy | Зборнік прыёмаў ТЗ-1…ТЗ-6 па сімптому: інтэрпаляцыя/цана дзялення, fixed-point, EMA/oversampling, гістэрэзіс/мёртвая зона/FAULT, сярэдняе супраць максімума, рампа, PID і налада, state machine, debounce, паказальнікі/касты/DMA, разбіўка па файлах | `15-priemy/examples/` |
| 16-bare-metal-g474 | Bare-metal без CubeIDE: datasheet/RM0440/errata/PM0214, карта памяці і CCM, аркуш рэгістраў, RCC/GPIO MODER/AF/ADC/TIM, I2C TIMINGR/USART BRR/NVIC, startup/linker/CMSIS, зборка arm-none-eabi, прашыўка OpenOCD/ST-Link, крыніцы ТАК/PID/Smith/Kalman/feedforward | — |

Прыклады — узоры фрагментаў, не гатовыя прашыўкі: піны, AF, схема платы і
бяспечныя стану задаюцца праектам. Сінтаксіс правераны з заглушкамі LL,
імёны звераныя з загалоўкамі STM32G4. Апаратных тэстаў не было.

Бяспека сілавы часткі — па кваліфікацыі і разліку, см. `04-motors-380v`:
для большасці задач гатовы частотны пераўтваральнік, свой інвертар на
сетка — не навучальны праект.
