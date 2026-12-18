# Прыклады ТЗ-1…ТЗ-10

## Спачатку карціна

Тут ляжыць чыстая логіка ўсіх этапаў без HAL: яе можна скомпіліроваць і
прагнаць на звычайным камп'ютаре, не дажыдаясь платы. Логіка адказвае за
рашэння — парогі, фільтры, PID, пратакол, — а жалеза (ADC, DMA, UART, ШІМ)
застаецца звонку і падключаецца на плаце па крытэрыях урокаў.

**Што робім.** Збіраем host-тэсты камандамі ніжэй і глядзім, што ўсе
праходзяць. Напрыклад, тэст ТЗ-4 правярае: PV 60 °C, SP 55 °C, Kp 50
праміле/градус, bias 200 — выхад 450 праміле. Лічба з урока супала з
кодам, значыць урок не хлусіць.

**Што ўбачым.** Зелёныя тэсты чыстай логікі. Гэта не апаратная прыёмка:
на жалезе не правяралася, і этапы ад гэтага закрытымі не становяцца.

## Што дзе ляжыць

- `thermo_logic.h/.c` — чыстая логіка без HAL: табліца NTC і інтэрпаляцыя,
  EMA з Q8/Q4-станам, oversampling, гістэрэзіс і FAULT ТЗ-1, карта
  тэмпература→ШІМ, лінейная рампа і CCR ТЗ-2, два датчыка з разыходжаннем і
  дзеградацыяй ТЗ-3.
- `test_thermo_logic.c` — host-тэсты ТЗ-1…ТЗ-3.
- `tz4/pid.h/.c` — fixed-point PID: знак ахалоджвання/нагрэву, dt у Ki/Kd,
  D па вымярэнню з фільтрам, anti-windup, bumpless tracking.
- `tz4/app.h/.c` — дадатак ТЗ-4: forced з тайм-аўтам, абарона па максімуму
  галоўнае forced, debounce кнопкі па-за ISR, флагі FAULT асобна ад рэжыму.
- `tz4/test_tz4.c` — host-тэсты PID і дадатка.
- `tz5/split_range.h/.c` — split-range ТЗ-5: deadband з гістэрэзісам,
  узаемная блакіроўка з выдзержкой, рампы, клапан, бяспечны FAULT.
- `tz5/test_tz5.c` — host-тэсты split-range і семантыкі паказальнікаў/масіва.
- `tz6/menu.h/.c` — меню ТЗ-6: debounce апытаннем, доўгія націскання і
  комбінацыі, рэдагаванне setpoint з save/cancel, manual з тайм-аўтам.
- `tz6/test_tz6.c` — host-тэсты меню.
- `tz7/modbus_rtu.h/.c` — чыстая логіка Modbus RTU slave ТЗ-7: карта
  рэгістраў, 0x03/0x06/0x10, exception, broadcast, атомарная запіс,
  CRC і таймінгі t1.5/t3.5.
- `tz7/test_tz7.c` — host-тэсты пратакола.
- `tz8/settings_record.h/.c` — запіс наладаў 32 байта, дзве копіі,
  пакаленне, CRC32, валідацыя дыяпазонаў.
- `tz8/boot_proto.h/.c` — recovery-bootloader пратакол: маніфест, пакеты
  па offset, паўторы, двухфазны commit пасля запісу Flash.
- `tz8/flash_sender.py` — адправіцель вобраза з паўторамі і `--self-test`
  без жалеза; pyserial патрэбны толькі для рэальнай адпраўкі.
- `tz8/test_tz8.c` — host-тэсты наладаў і boot-пратакола.
- `tz9/can_app_logic.h/.c` — кодзек CAN даных/каманд, свежасць па
  counter/timeout, разлік bit timing ад kernel clock.
- `tz9/test_tz9.c` — host-тэсты CAN-логікі.
- `tz10/autotune.h/.c` — рэлейная аўтонастройка з лімітамі/адменай,
  ацэнка FOPDT па step-тэсту.
- `tz10/pid_advanced.h/.c` — мадэль з ambient offset, feedforward,
  Smith predictor, Kalman тэмпература/хуткасць.
- `tz10/test_tz10.c` — host-тэсты на навучальнай мадэлі, не на жалезе.

## Праверка

Запускаць з гэтай папкі (`examples/`):

```sh
gcc -std=c11 -Wall -Wextra -Werror thermo_logic.c test_thermo_logic.c -o /tmp/test_thermo_logic
/tmp/test_thermo_logic
gcc -std=c11 -Wall -Wextra -Werror thermo_logic.c tz4/pid.c tz4/app.c tz4/test_tz4.c -o /tmp/test_tz4
/tmp/test_tz4
gcc -std=c11 -Wall -Wextra -Werror tz5/split_range.c tz5/test_tz5.c -o /tmp/test_tz5
/tmp/test_tz5
gcc -std=c11 -Wall -Wextra -Werror tz6/menu.c tz6/test_tz6.c -o /tmp/test_tz6
/tmp/test_tz6
gcc -std=c11 -Wall -Wextra -Werror tz7/modbus_rtu.c tz7/test_tz7.c -o /tmp/test_tz7
/tmp/test_tz7
gcc -std=c11 -Wall -Wextra -Werror tz8/settings_record.c tz8/boot_proto.c tz8/test_tz8.c -o /tmp/test_tz8
/tmp/test_tz8
python3 tz8/flash_sender.py --self-test
gcc -std=c11 -Wall -Wextra -Werror tz9/can_app_logic.c tz9/test_tz9.c -o /tmp/test_tz9
/tmp/test_tz9
gcc -std=c11 -Wall -Wextra -Werror tz10/autotune.c tz10/pid_advanced.c tz10/test_tz10.c -lm -o /tmp/test_tz10
/tmp/test_tz10
```

## Тонкасці

Апаратная частка ADC/DMA/EXTI/UART/RS485/PWM/OLED/Flash/CAN у гэтыя файлы не ўваходзіць і
правяраецца на плаце па крытэрыях урокаў. Драйвер SSD1306 і шрыфт — TODO
асобнага пласта, см. урок ТЗ-6. Прошедшые host-тэсты азначаюць «логіка
лічыць як задумано», а не «прылада працуе»: на жалезе не правяралася.
