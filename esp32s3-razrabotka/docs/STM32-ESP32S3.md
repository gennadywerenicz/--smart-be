# Адрозненні налады STM32 і ESP32-S3

## Філасофія

| Тэма | STM32 (G474) | ESP32-S3 |
|---|---|---|
| Хто галоўны | Ваш код: reset -> SystemInit -> main, АС па выбары | Bootloader + ESP-IDF + FreeRTOS заўсёды; app_main ужо задача |
| Канфігурацыя | CubeMX/HAL ці рэгістры, дрэва тактаў уручную | menuconfig/sdkconfig.defaults + код; CubeMX няма |
| Тактаванне | HSI/HSE/PLL, voltage scaling і flash latency да пад'ёму частаты, kernel clock перыферыі ў CCIPR | XTAL 40 МГц, CPU да 240 МГц наладжваецца канфігам; перыферыйныя такты ў асноўным драйверы; PM/DFS можа зніжаць частату |
| Піны | AF па datasheet канкрэтнага піна і корпуса | GPIO matrix: амаль любая функцыя на многія піны, але strapping/USB/UART0/flash-PSRAM абмежаванні жорсткія |
| Узроўні | Частка піноў FT 5 В па datasheet | Толькі 3,3 В, 5 В на ўваход нельга |
| Перарыванні | NVIC, прыярытэт лікам менш = вышэй, сцяг чысціць код | Кантролер перарыванняў + FreeRTOS: ISR кароткі, праца ў задачы, FromISR API, IRAM пры працы з flash |
| PWM | TIM з PSC/ARR/CCR, dead time, break | LEDC (святло, вентылятар, серва дапушчальна) і MCPWM (маторы, сервы, сінхронныя падзеі) |
| ADC | 12 біт, каліброўка, DMA, дакладны для ўбудаванага | 12 біт, шумнейшы і нелінейнейшы, каліброўка curve fitting, ADC2 абмежаваны пры радыё |
| Шыны | I2C/SPI/UART на фіксаваных AF-пінах | Тыя ж шыны праз matrix на выбар піноў, драйверы з чэргамі і DMA |
| Памяць | Flash і SRAM унутры, CCM у G474 без DMA | Знешняя flash, часта PSRAM; кэш і яго адключэнне пры запісе flash — частка архітэктуры |
| Прашыўка | SWD/ST-Link, свой bootloader для OTA | USB Serial/JTAG ці UART, раздзелы OTA A/B і rollback з каробкі пры наладзе |
| Адладка | SWD, рэгістры, брэйкпоінты | USB-JTAG/OpenOCD, лог ESP_LOG, coredump; printf у контуры дарагі |
| Сон/сілкаванне | Stop/standby, токі па рэжымах | Light/deep sleep, wakeup крыніцы, радыё пікі току вызначаюць сілкаванне |

## HAL -> ESP-IDF, парадкава для партавання

| STM32 HAL/LL | ESP-IDF 5.x | Нюанс |
|---|---|---|
| `HAL_GPIO_WritePin` / BSRR | `gpio_set_level` | Спачатку ўзровень, потым напрамак, каб не смычэць выхад |
| `HAL_GPIO_ReadPin` | `gpio_get_level` | Падцяжкі і strapping праверыць да схемы |
| EXTI + `HAL_NVIC_SetPriority` | `gpio_install_isr_service` + `gpio_isr_handler_add` | У ISR сцяг/чарга, не логіка |
| `HAL_Delay` | `vTaskDelay` / `vTaskDelayUntil` | У контуры перыяд праз Until, не накапленне дрэйфу |
| SysTick / `HAL_GetTick` | `esp_timer_get_time`, `xTaskGetTickCount` | Меткі часу манатонныя, перапаўненне ўлічваць |
| TIM PWM `HAL_TIM_PWM_Start`, CCR | LEDC `ledc_timer_config`+`ledc_channel_config` ці MCPWM `mcpwm_new_timer/operator/comparator/generator` | Серва: імпульс у мкс, ліміты па пашпарце сервы |
| Input capture TIM | MCPWM capture ці RMT/PCNT па задачы | Ультрагук: вымярэнне рэха з тайм-аўтам, не pulseIn-чаканне без тэрміну |
| `HAL_ADC_Start/GetValue`, DMA | `esp_adc/adc_oneshot.h`, `adc_continuous.h`, каліброўка `adc_cali_*` | Старыя `adc1_*` у 5.x выдаленыя; сыры код не вольты |
| `HAL_I2C_Master_Transmit` | `driver/i2c_master.h`: `i2c_new_master_bus`, `i2c_master_bus_add_device`, `i2c_master_transmit` | Стары `driver/i2c.h` deprecated; тайм-аўт абавязковы |
| `HAL_SPI_Transmit` | `driver/spi_master.h`, транзакцыі з DMA | CS і хуткасць па вядомым, не па максімуме чыпа |
| `HAL_UART_Transmit/Receive_IT` | `driver/uart.h`, ring buffer драйвера | Пратакол з CRC і тайм-аўтам, не atof па смецці |
| FDCAN | TWAI `driver/twai.h` | Класічны CAN 2.0, не CAN FD; трансівер і тэрмінатары як звычайна |
| Flash старонкі, dual bank | NVS, раздзелы, OTA A/B | Dual bank сам адкат не робіць ні там, ні тут |
| IWDG | TWDT задач + RTC watchdog, знешні вартаўнік па рызыцы | Падпіска задач і кармленне па прагрэсе |
| FreeRTOS уручную | FreeRTOS убудаваны, стэк у байтах | Прыярытэты з улікам сістэмных задач радыё |
| USB device HAL | Native USB Serial/JTAG GPIO19/20, USB OTG асобна | Піны USB не аддаваць пад перыферыю |

## Партаванне па кроках

1. Не цягнуць HAL-код: вылучыць чыстую логіку (канчатковы аўтамат, фільтры)
   і перанесці яе з хост-тэстамі, жалеза перапісаць драйверамі IDF.
2. Карта піноў нанова ад схемы платы S3, а не ад нумароў STM32.
3. Адзін модуль за раз на стале: выхад, датчык, сувязь, логіка.
4. Тэрміны і токі перамерыць: радыё, flash-запісы і PSRAM мяняюць карцінку.
5. Arduino-прыклады як крыніцу API не выкарыстоўваць: версіі і піны там
   часта ад іншага чыпа.
