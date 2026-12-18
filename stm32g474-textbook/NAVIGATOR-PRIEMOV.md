# Навігатар прыёмаў і метадаў апрацоўкі праграмнага кода

Тыповая сітуацыя: вентылятар шчоўкае каля парога 60 °C туды-сюды кожную
секунду. Ты дакладна ведаеш, што прыём існуе, але не памятаеш, як ён
называецца. (Гістэрэзіс, раздзел 2.) Ці наадварот: задача зразумелая —
«захаваць налады, каб перажылі адключэнне жыўлення», а куды
ісці, незразумела. Для гэтага навігатар і зроблены.

Гэта скразны каталог па падручніку і ўроках ТЗ-1…ТЗ-10. Тут толькі
пошук: задача, сімптом, тып даных, перыферыя і метад вядуць у
існуючы ўрок і код, змест урокаў не дублюецца. Табліцы
ніжэй — шпаргалка, чытаць іх запар не трэба. Шукаць па старонцы:
Ctrl+F па слове сімптому (`шуміць`, `гайдаецца`, `завіс`,
`перапаўненне`, `CRC`).

Стан на момант складання: ТЗ-8, ТЗ-9, ТЗ-10 і модуль
`16-bare-metal-g474/` вузей ёсць у дрэве і ўключаныя ніжэй. Калі пазней
дададуцца новыя ўрокі, радок дадаюць у табліцу метадаў і ў пошук па
перыферыі, сам навігатар не перапісваюць.

## 1. Пошук па задачы

Ведаеш, што трэба зрабіць, але не ведаеш, дзе гэта разабрана. Напрыклад:
«перавесці код АЛП 2048 В тэмпературу» ці «абнавіць прашыўку без
праграматара». Шукай сваю фармулёўку ў левым слупку.

| Задача | Куды ісці | Код/тэсты |
|---|---|---|
| Пачаць прашыўку з нуля, без CubeIDE | [16-bare-metal](16-bare-metal-g474/README.md), [алгарытм](00-start/ALGORITM-G474.md) | урокі 16, асобнага кода пакуль няма |
| Перавесці код АЛП у тэмпературу/велічыню | [інтэрпаляцыя](15-priemy/01-interpolyaciya-cena-deleniya.md), [ТЗ-1](06-projects/termokontroller-tz/tz1-tz2/02-tz1-ventilyator-vkl-vykl.md) | `15-priemy/examples/`, `06-projects/.../examples/thermo_logic.c` |
| Лічыць без float, міліградусы/праміле | [fixed-point](15-priemy/02-fixed-point.md) | `15-priemy/examples/priemy_logic.c` |
| Прыбраць шум датчыка | [EMA/oversampling](15-priemy/03-ema-oversampling.md), [медыяна/Калман](15-priemy/09-tau-dlya-mk.md) | `15-priemy/examples/`, `08-tracking-drive/examples/kalman.py` |
| Укл/выкл без дрыжання парога | [гістэрэзіс](15-priemy/04-gisterezis-mertvaya-zona-fault.md) | `15-priemy/examples/` |
| Два датчыка: сярэдняе ці максімум | [ТЗ-3](06-projects/termokontroller-tz/tz1-tz2/04-tz3-dva-datchika.md), [прыём](15-priemy/05-srednee-maksimum-rampa.md) | `06-projects/.../examples/` |
| Плаўны разгон/тармажэнне выхаду | [рампа slew-rate](06-projects/termokontroller-tz/tz1-tz2/03-tz2-shim-rampa.md) | `15-priemy/examples/` |
| Трымаць тэмпературу/хуткасць дакладна | [PID](06-projects/termokontroller-tz/tz1-tz2/05-tz4-pid.md), [налада](06-projects/termokontroller-tz/tz1-tz2/05a-nastroyka-pid.md), [PID/ТАК падрабязна](15-priemy/10-pid-tau-podrobno/README.md) | `examples/tz4/`, `examples/tz10/`, `15-priemy/10-pid-tau-podrobno/examples/` |
| Награвальнік і вентылятар адным сігналам | [split-range](06-projects/termokontroller-tz/tz1-tz2/06-tz5-split-range.md) | `examples/tz5/` |
| Меню, кнопкі, OLED | [ТЗ-6](06-projects/termokontroller-tz/tz1-tz2/07-tz6-oled-menu.md), [debounce](15-priemy/07-state-machine-debounce.md) | `examples/tz6/`, `14-logika-c/examples/` |
| Сувязь з ПК/панэллю па RS485 | [Modbus RTU](06-projects/termokontroller-tz/tz1-tz2/08-tz7-modbus-rs485.md) | `examples/tz7/` |
| Захаваць налады, перажыць адключэнне жыўлення | [ТЗ-8](06-projects/termokontroller-tz/tz1-tz2/09-tz8-flash-settings-bootloader.md), [захоўванне](12-hranenie-i-karty/01-hranenie-nvs.md) | `examples/tz8/` |
| Абнавіць прашыўку без праграматара | [bootloader/OTA](10-bootloader-ota/README.md), [ТЗ-8](06-projects/termokontroller-tz/tz1-tz2/09-tz8-flash-settings-bootloader.md) | `10-bootloader-ota/examples/`, `examples/tz8/` |
| Два прылады, шына, каманды | [CAN ТЗ-9](06-projects/termokontroller-tz/tz1-tz2/10-tz9-can.md) | `examples/tz9/` |
| Самонастройка PID, ТАК, FreeRTOS | [ТЗ-10](06-projects/termokontroller-tz/tz1-tz2/11-tz10-tau-freertos.md), [ТАК-прыёмы](15-priemy/09-tau-dlya-mk.md), [падрабязна](15-priemy/10-pid-tau-podrobno/README.md) | `examples/tz10/`, `15-priemy/10-pid-tau-podrobno/examples/` |
| Перадаць даныя паміж ISR і задачай | [кальцавы буфер SPSC](14-logika-c/02-koltsevoy-bufer.md), [перарывання](03-interrupts/INTERRUPTS-G474.md) | `14-logika-c/examples/` |
| Пакет па UART/CAN/Modbus без смецця | [wire-format](14-logika-c/05-state-machine-shablon-modulya.md), [сачыльны прывад](08-tracking-drive/README.md) | `14-logika-c/examples/`, `08-tracking-drive/examples/` |
| Не хапае RAM, стэк, куча, PSRAM | [памяць](11-pamyat/README.md) | `11-pamyat/examples/` |
| Серва/сачыльны прывад, мэта ў кадры | [08-tracking-drive](08-tracking-drive/README.md), [09 без ШІ](09-image-tracking-no-ai/README.md) | `08/09-*/examples/` |
| Матор, FOC, сілавая частка | [04-motors](04-motors-380v/README.md), [FOC-аўто](04-motors-380v/foc-avto/README.md) | `04-motors-380v/foc-avto/examples/` |
| ESP32-S3 побач з STM32 | [13 практыка](13-esp-idf-praktika/README.md), [12 карты](12-hranenie-i-karty/README.md) | `13-esp-idf-praktika/examples/` |
| Edge AI без ілжывага «чыста» | [07-edge-ai](07-edge-ai/README.md) | `07-edge-ai/examples/` |

## 2. Пошук па сімптому

Прылада вузей сабрана і вядзе сябе странно: значэнне скача, рэле
шчоўкае, пакет прынімаецца смеццем. Тут сімптом → імаверная прычына
→ прыём. Прычына названая імавернай чэсна: табліца падказвае, куды
глядзець першым, а не ставіць дыягназ замест асцылографа.

| Сімптом | Імаверная прычына | Прыём/урок |
|---|---|---|
| Значэнне скача на ±1–2 кода АЛП | шум, няма dither | [oversampling/EMA](15-priemy/03-ema-oversampling.md) |
| EMA «захрасла» і не даходзіць | целочысленны стан без рэшты | [EMA Q4/×100](15-priemy/03-ema-oversampling.md) |
| Рэле/вентылятар шчоўкае каля парога | няма гістэрэзісу | [гістэрэзіс](15-priemy/04-gisterezis-mertvaya-zona-fault.md) |
| Перагрэў пасля доўгага нагрэву | integral windup | [anti-windup падрабязна](15-priemy/10-pid-tau-podrobno/03-anti-windup-derivative-setpoint.md), [ТЗ-4](06-projects/termokontroller-tz/tz1-tz2/05-tz4-pid.md) |
| ШІМ торгаецца пры змене задання | derivative kick | [D па вымярэнню, b/c, рампа](15-priemy/10-pid-tau-podrobno/03-anti-windup-derivative-setpoint.md) |
| PID гайдаецца, амплітуда расце | Kp вялікі / затрымка L пры малой tau | [устойчывосць і дыягностыка](15-priemy/10-pid-tau-podrobno/06-ustoychivost-diagnostika-testy.md), [налада](06-projects/termokontroller-tz/tz1-tz2/05a-nastroyka-pid.md) |
| Статычная памылка, не даходзіць да задання | няма I ці feedforward | [PID](15-priemy/06-pid-nastroyka.md), [feedforward](15-priemy/09-tau-dlya-mk.md) |
| Выхад мяняецца рыўкам | няма рампы | [slew-rate](15-priemy/05-srednee-maksimum-rampa.md) |
| Кнопка спрацоўвае некалькі разоў | дрыжанне, debounce у ISR | [debounce апытаннем](15-priemy/07-state-machine-debounce.md) |
| Даныя з ISR губляюцца/рвуцца | голы volatile, флаг замест буфера | [SPSC ring](14-logika-c/02-koltsevoy-bufer.md) |
| Пакет прынімаецца смеццем | struct ≠ wire-format, няма CRC/даўжыні | [wire-format](14-logika-c/05-state-machine-shablon-modulya.md) |
| Modbus маўчыць/рвёт кадр | t3.5, DE па TXE замест TC | [ТЗ-7](06-projects/termokontroller-tz/tz1-tz2/08-tz7-modbus-rs485.md) |
| CAN bus-off, памылкі растуць | bit timing, тэрмінаторы, узроўні трансівера | [ТЗ-9](06-projects/termokontroller-tz/tz1-tz2/10-tz9-can.md) |
| Налады злятаюць пасля жыўлення | адна копія, няма CRC/пакалення | [ТЗ-8](06-projects/termokontroller-tz/tz1-tz2/09-tz8-flash-settings-bootloader.md) |
| Пасля абнаўлення цэгла | адзін слот, сцерлі да праверкі вобраза | [OTA A/B](10-bootloader-ota/README.md) |
| HardFault, стэк перапоўнены | вялікі буфер на стэку, рэкурсія | [памяць](11-pamyat/01-osnovy-stek-kucha.md), [перарывання](03-interrupts/INTERRUPTS-G474.md) |
| DMA піша смецце/старое значэнне | circular у адну пераменную, CCM | [паказальнікі/DMA](15-priemy/08-ukazateli-kasty-dma-fayly.md), [шыны](11-pamyat/06-shiny-adresnoe-prostranstvo-g474.md) |
| Перыферыя не запускаецца | няма тактаў RCC, AF не таго піна | [bare-metal](16-bare-metal-g474/02-rcc-gpio-adc-tim.md) |
| Час «ламаецца» праз 49 дзён | перапаўненне uint32 мс | [час](14-logika-c/04-usloviya-cikly-vremya.md) |
| Мэта трэкінгу губляецца/скача | цэнтроід усяго кадра, няма варот | [09 без ШІ](09-image-tracking-no-ai/README.md), [Калман](08-tracking-drive/README.md) |
| Мадэль ШІ гаворыць «чыста» пры адмове | адмова змяшаны з пустым вынікам | [07-edge-ai](07-edge-ai/README.md) |

## 3. Пошук па тыпу даных

На руках даныя, а не задача: код АЛП `uint16_t`, паток адшчётаў,
пакет у эфіры, налады ў Flash. Для кожнага тыпу ёсць свой метад
апрацоўкі — і свой спосаб усё іспорціць, калі метад узяць чужой.

| Даныя | Метад | Дзе |
|---|---|---|
| Код АЛП `uint16_t` → фізічная велічыня | табліца + лінейная інтэрпаляцыя, цана дзялення | [15/01](15-priemy/01-interpolyaciya-cena-deleniya.md) |
| Тэмпература без float | міліградусы `int32_t`, fixed-point, акругленне ад нуля | [15/02](15-priemy/02-fixed-point.md) |
| Працэнты ШІМ | праміле 0…1000, CCR ад ARR+1 | [ТЗ-2](06-projects/termokontroller-tz/tz1-tz2/03-tz2-shim-rampa.md) |
| Паток адшчётаў | EMA, oversampling, медыяна, Калман | [15/03](15-priemy/03-ema-oversampling.md), [15/09](15-priemy/09-tau-dlya-mk.md) |
| Падзеі ISR → задача | SPSC ring, лічыльнік перапаўненняў, atomic | [14/02](14-logika-c/02-koltsevoy-bufer.md) |
| Стан прылады | enum + state machine у структуры | [14/05](14-logika-c/05-state-machine-shablon-modulya.md) |
| Канфіг/стан | структуры, const, NULL-праверкі, size_t count | [14/01](14-logika-c/01-struktury-massivy.md) |
| Пакет у эфіры | відавочная LE-серіалізацыя байтамі, версія, даўжыня, CRC | [14/05](14-logika-c/05-state-machine-shablon-modulya.md) |
| Налады ў Flash | запіс з magic/версіяй/пакаленнем/CRC, дзве копіі | [ТЗ-8](06-projects/termokontroller-tz/tz1-tz2/09-tz8-flash-settings-bootloader.md) |
| Большыя буферы/кадры | статыка, пулы, PSRAM caps, не стэк | [11-памяць](11-pamyat/README.md) |
| Паказальнікі, масівы, касты | decay супраць &buf, крок арыфметыкі, padding | [15/08](15-priemy/08-ukazateli-kasty-dma-fayly.md), [11/05](11-pamyat/05-ukazateli-struktury.md) |
| Час і тайм-аўты | `now-start`, перапаўненне, pdMS_TO_TICKS | [14/04](14-logika-c/04-usloviya-cikly-vremya.md) |

## 4. Пошук па перыферыі

Ведаеш блок чыпа, шукаеш урок і код па нему: ADC, TIM, EXTI, FDCAN.
Зручна, калі схема вузей намаляваная і засталося ажывіць канкрэтны блок.

| Перыферыя | Урок | Код |
|---|---|---|
| RCC, GPIO, AF | [16/02](16-bare-metal-g474/02-rcc-gpio-adc-tim.md), [шпаргалка](00-start/elektronshik/02-shpargalka-g474.md) | `13-.../examples/adc_pa0_registers.c` |
| ADC, DMA, oversampling | [01-adc](01-adc/ADC-G474.md) | `01-adc/examples/` |
| TIM, ШІМ, энкодэр, HRTIM | [02-timers](02-timers/TIMERS-G474.md), [04-motors](04-motors-380v/INVERTER-380V-G474.md) | `02-timers/examples/` |
| EXTI, NVIC, SysTick | [03-interrupts](03-interrupts/INTERRUPTS-G474.md), [16/03](16-bare-metal-g474/03-i2c-usart-nvic.md) | `03-interrupts/examples/` |
| USART/UART | [16/03](16-bare-metal-g474/03-i2c-usart-nvic.md), [08 прывад](08-tracking-drive/README.md) | `08-tracking-drive/examples/` |
| I2C, OLED | [ТЗ-6](06-projects/termokontroller-tz/tz1-tz2/07-tz6-oled-menu.md) | `examples/tz6/` |
| RS485, Modbus | [ТЗ-7](06-projects/termokontroller-tz/tz1-tz2/08-tz7-modbus-rs485.md) | `examples/tz7/` |
| FDCAN | [ТЗ-9](06-projects/termokontroller-tz/tz1-tz2/10-tz9-can.md) | `examples/tz9/` |
| Flash, bootloader | [10-OTA](10-bootloader-ota/README.md), [ТЗ-8](06-projects/termokontroller-tz/tz1-tz2/09-tz8-flash-settings-bootloader.md) | `10-.../examples/`, `examples/tz8/` |
| FreeRTOS | [ТЗ-10](06-projects/termokontroller-tz/tz1-tz2/11-tz10-tau-freertos.md), [03](03-interrupts/INTERRUPTS-G474.md) | `examples/tz10/` |
| ESP32-S3: ADC/SPI/ESP-NOW/NVS | [13](13-esp-idf-praktika/README.md), [12](12-hranenie-i-karty/README.md) | `13-.../examples/` |
| Камера/відарыс | [09](09-image-tracking-no-ai/README.md), [05-scope](05-scope/README.md) | `09-.../examples/` |

## 5. Табліца прыёмаў: калі прымяняць, калі нельга

Галоўная табліца навігатара. У кожнага прыёму дзве боку: EMA выдатна
гладзіць шум датчыка — і выдатна хавае аварыю, калі павесіць яе на
ахоўны сігнал. Глядзі абодва слупка, не толькі «калі прымяняць».

| Прыём | Калі прымяняць | Калі нельга/ріск | Урок | Код/тэсты |
|---|---|---|---|---|
| Лінейная інтэрпаляцыя | монотонная табліца, малы адрэзак | экстраполяцыя за табліцу, немонотонносць | [15/01](15-priemy/01-interpolyaciya-cena-deleniya.md) | `15-priemy/examples/` |
| Fixed-point | няма FPU/дзецермінізм, мілліедзініцы | перапаўненне праізведзення, страта рэшты | [15/02](15-priemy/02-fixed-point.md) | `15-priemy/examples/` |
| EMA | згладжванне патоку, вядомая tau | аварыйны сігнал, рэдкія замеры з большым K | [15/03](15-priemy/03-ema-oversampling.md) | `15-priemy/examples/` |
| Oversampling | шум/dither, лішнія біты | аднолькавыя коды, карэляваная перашкода 50 Гц | [15/03](15-priemy/03-ema-oversampling.md) | `15-priemy/examples/` |
| Медыяна | одзіночныя выкіды | патрэбная фаза/хуткі адклік без затрымкі | [15/09](15-priemy/09-tau-dlya-mk.md) | урок |
| Калман | мадэль руху + шум вымярэння | няма мадэлі, Q/R з патолка | [08](08-tracking-drive/README.md), [15/09](15-priemy/09-tau-dlya-mk.md) | `08-.../examples/kalman.py` |
| Гістэрэзіс | парогавае ўкл/выкл | дакладнае рэгуляванне без зоны | [15/04](15-priemy/04-gisterezis-mertvaya-zona-fault.md) | `15-priemy/examples/` |
| FAULT-лічыльнікі | уваход/выхад аварыі серыямі замераў | маскіраваць аварыю кнопкай/фільтрам | [ТЗ-1](06-projects/termokontroller-tz/tz1-tz2/02-tz1-ventilyator-vkl-vykl.md) | `examples/thermo_logic.c` |
| Сярэдняе датчыкаў | саізмерімыя кропкі вымярэння | абарона: патрэбны максімум | [ТЗ-3](06-projects/termokontroller-tz/tz1-tz2/04-tz3-dva-datchika.md) | `examples/` |
| Рампа slew-rate | абмежаваць хуткасць выхаду | аварыя патрабуе імгненнага дзеяння | [ТЗ-2](06-projects/termokontroller-tz/tz1-tz2/03-tz2-shim-rampa.md) | `15-priemy/examples/` |
| PID + anti-windup | дакладнае ўтрыманне, вядомая dt | вялікае L/tau без мадэлі | [падрабязна](15-priemy/10-pid-tau-podrobno/README.md), [ТЗ-4](06-projects/termokontroller-tz/tz1-tz2/05-tz4-pid.md) | `15-priemy/10-pid-tau-podrobno/examples/`, `examples/tz4/` |
| D па вымярэнню + фільтр D | скачкі задання, шум АЛП | фільтр с'едае патрэбную хуткасць | [падрабязна 03](15-priemy/10-pid-tau-podrobno/03-anti-windup-derivative-setpoint.md) | `15-priemy/10-pid-tau-podrobno/examples/` |
| Feedforward | вядомая ўсталяваная магутнасць/узбурэнне | K/ambient невядомыя, PID урэзалі множнікам | [падрабязна 04](15-priemy/10-pid-tau-podrobno/04-struktury-feedforward-cascade-smith-split.md) | `15-priemy/10-pid-tau-podrobno/examples/` |
| Smith predictor | вялікае L/tau, мадэль знятая | мадэль неточна, узбурэння не бачныя | [падрабязна 04](15-priemy/10-pid-tau-podrobno/04-struktury-feedforward-cascade-smith-split.md) | `15-priemy/10-pid-tau-podrobno/examples/` |
| Каскадны PID | хуткі ўнутраны контур току/магутнасці | няма датчыка ўнутранага контура | [падрабязна 04](15-priemy/10-pid-tau-podrobno/04-struktury-feedforward-cascade-smith-split.md) | `15-priemy/10-pid-tau-podrobno/examples/` |
| Аўтонастройка рэлейная/step | аб'ект можна гайдаць ці step-тэст дазволены | перагрэў недапушчальны, няма лімітаў/адмены | [падрабязна 05](15-priemy/10-pid-tau-podrobno/05-autotune-filtry.md), [ТЗ-10](06-projects/termokontroller-tz/tz1-tz2/11-tz10-tau-freertos.md) | `examples/tz10/autotune.c`, `15-priemy/10-pid-tau-podrobno/examples/` |
| Сімулятор FOPDT + разбор CSV-лога | праверыць наладу/autotune на мадэлі, метрыкі IAE/пералёт/устаноўленне | мадэль не замяняе стэнд, адна працоўная кропка | [падрабязна 07](15-priemy/10-pid-tau-podrobno/07-simulyator-i-razbor-loga.md) | `15-priemy/10-pid-tau-podrobno/examples/` |
| Split-range | адзін сігнал, два выхаду | адначасовая праца выхадаў небяспечна без блакіроўкі | [ТЗ-5](06-projects/termokontroller-tz/tz1-tz2/06-tz5-split-range.md) | `examples/tz5/` |
| State machine | рэжымы, меню, пратакол | логіка адным if без станаў/тайм-аўтаў | [14/05](14-logika-c/05-state-machine-shablon-modulya.md) | `14-logika-c/examples/` |
| Debounce апытаннем | кнопкі, концевікі | абарона, требуюшчая імгненнай рэакцыі | [15/07](15-priemy/07-state-machine-debounce.md) | `14-logika-c/examples/` |
| SPSC ring | ISR → задача, паток байт/адшчётаў | некалькі вытворцаў без абароны | [14/02](14-logika-c/02-koltsevoy-bufer.md) | `14-logika-c/examples/` |
| Wire-format + CRC | любы пакет у эфіры/Flash | перадача struct як ёсць | [14/05](14-logika-c/05-state-machine-shablon-modulya.md) | `14-logika-c/examples/` |
| Дзве копіі наладаў | жыўленне можа знікнуць пры запісу | адна старонка, CRC па padding | [ТЗ-8](06-projects/termokontroller-tz/tz1-tz2/09-tz8-flash-settings-bootloader.md) | `examples/tz8/` |
| OTA A/B + mark-valid | абнаўленне ў поле | адзін слот, mark-valid да самаправеркі | [10](10-bootloader-ota/README.md) | `10-.../examples/` |
| Heartbeat/offline па ўзросту | CAN/Modbus каманды і даныя | лічыць старыя даныя свежымі | [ТЗ-9](06-projects/termokontroller-tz/tz1-tz2/10-tz9-can.md) | `examples/tz9/` |
| Статыка/пулы замест malloc | хуткі цыкл, ЭБК, дзецермінізм | памер невядомы і няма ліміту | [11](11-pamyat/README.md) | `11-pamyat/examples/` |
| Bare-metal па RM | няма CubeIDE, патрэбны кантроль | капіраваць рэгістры іншага чыпа (F103≠G474) | [16](16-bare-metal-g474/README.md) | урокі 16 |

## 6. Як карыстацца

Тры правілы, і навігатар не ператворыцца ў яшчэ адзін падручнік унутры
падручніка:

1. Сімптом вядомы — раздзел 2. Задача вядомая — раздзел 1.
2. З урока браць механізм і мяжы, з `examples/` — чыстую логіку і
   host-тэсты, піны/AF/парогі задаваць сваім праектам.
3. Новы матэрыял дадаваць радком сюды і ўрокам у свой модуль, а не
   копіяй тэкста ў навігатар.
