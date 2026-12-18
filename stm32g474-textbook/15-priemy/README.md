# 15. Прыёмы: зборнік з ТЗ-1…ТЗ-6

Ідэя і зыходнікі: Генадзь Вярэніч (Gennady Werenicz).

Уяві: вентылятар шчоўкае на мяжы 60° туды-сюды кожную секунду.
Ці тэмпература на дзіспляе скача 54,8 → 55,3 → 54,9, хоць у комнаце
нічога не мянялось. Ці награвальнік з вентылятарам уключаныя адначасова
і чэсна борюцца адзін з адным за падлік электрычества. Усё гэта — не
паломкі жалеза. Гэта адсутствіе маленькіх прыёмаў, якія ў прашыўцы
стаяць па пяць радкоў, а без іх прыбор вядзе сябе як нервны.

Тут сабраныя такія пераносімыя прыёмы з тэрмакантролера ТЗ-1…ТЗ-6.
Кожны файл уладкаваны аднолькава: спачатку простая карціна і прыклад з
лічбамі, потым формула ці механізм, потым код, у канцы — тонкасці і
тыповыя памылкі. Падробнасці, схемы і поўная логіка застаюцца ў
[уроках ТЗ](../06-projects/termokontroller-tz/tz1-tz2/README.md);
гэты зборнік — шпаргалка «успомніць прыём і ўнесці ў свой праект».

Не ведаеш, які файл патрэбны, — шукай па сімптому:

## Хуткі пошук па сімптому

| Сімптом | Прыём | Файл |
|---|---|---|
| Значэнне паміж кропкамі табліцы | лінейная інтэрпаляцыя, цана дзялення | [01](01-interpolyaciya-cena-deleniya.md) |
| Дробь губляецца ў цэлых ліках | fixed-point: спачатку ўмножыць, потым дзяліць | [02](02-fixed-point.md) |
| Стрэлка/паказанне торгаецца ад шуму | EMA — дэмпфер | [03](03-ema-oversampling.md) |
| Не хапае дазволу АЛП | oversampling пры шуме/dither | [03](03-ema-oversampling.md) |
| Выхад шчоўкае на мяжы | гістэрэзіс | [04](04-gisterezis-mertvaya-zona-fault.md) |
| Награвальнік і вентылятар дзеруцца | мёртвая зона + узаемная блакіроўка | [04](04-gisterezis-mertvaya-zona-fault.md) |
| Датчык адвалілся | FAULT, бяспечны стан, самовосстаноўленне па N замерам | [04](04-gisterezis-mertvaya-zona-fault.md) |
| Два датчыка расходзяцца | сярэдняе для рэгулявання, максімум для абароны | [05](05-srednee-maksimum-rampa.md) |
| Выхад скача рыўкам | рампа / slew-rate | [05](05-srednee-maksimum-rampa.md) |
| Трэба трымаць роўна заданне | PID і яго налада | [06](06-pid-nastroyka.md), падрабязна [10](10-pid-tau-podrobno/README.md) |
| Ёлка ўложенных if | state machine, guard clause | [07](07-state-machine-debounce.md) |
| Адно націсканне лічыцца пяць разоў | debounce устойчывым станам | [07](07-state-machine-debounce.md) |
| Непонятны `*`, `&`, `(uint32_t*)` | паказальнікі, касты, адрас масіва для DMA | [08](08-ukazateli-kasty-dma-fayly.md) |
| Адзін файл на 800 радкоў | разбіўка па файлах .h/.c | [08](08-ukazateli-kasty-dma-fayly.md) |
| Выкіды, затрымка, нелінейносць паверх PID | медыяна, Калман, feedforward, каскад, gain scheduling, Smith, fuzzy, autotune | [09](09-tau-dlya-mk.md), падрабязна [10](10-pid-tau-podrobno/README.md) |

## Файлы

1. [Лінейная інтэрпаляцыя і цана дзялення](01-interpolyaciya-cena-deleniya.md)
2. [Fixed-point без float](02-fixed-point.md)
3. [EMA і oversampling](03-ema-oversampling.md)
4. [Гістэрэзіс, мёртвая зона, FAULT](04-gisterezis-mertvaya-zona-fault.md)
5. [Сярэдняе супраць максімума, рампа](05-srednee-maksimum-rampa.md)
6. [PID і налада](06-pid-nastroyka.md)
7. [State machine і debounce](07-state-machine-debounce.md)
8. [Паказальнікі, касты, DMA, файлы праекта](08-ukazateli-kasty-dma-fayly.md)
9. [ТАК-нішцякі для МК](09-tau-dlya-mk.md)
10. [PID і ТАК падрабязна: мадэль, формы, структуры, устойчывосць](10-pid-tau-podrobno/README.md)
11. [Прыклады і тэсты](examples/README.md)

Ключавыя словы: інтэрпаляцыя, цана дзялення, нахіл, кусочно-лінейная,
fixed-point, праміле, сатые градуса, Q4, Q8, EMA, alpha, tau,
oversampling, dither, гістэрэзіс, мёртвая зона, FAULT, самовосстаноўленне,
сярэдняе, максімум, разыходжанне датчыкаў, рампа, slew-rate, PID, Kp, Ki, Kd,
anti-windup, state machine, debounce, паказальнік, каст, DMA, scan, .h, .c, ТАК,
медзіанны фільтр, Калман, feedforward, каскадны PID, gain scheduling,
rate limiter, bumpless, Smith predictor, fuzzy, autotune, FOPDT, ISA,
parallel, series, Tustin, back-calculation, setpoint weighting, SIMC,
Tyreus-Luyben, lead-lag, phase margin, gain margin, IAE, ISE.

Статус: прыклады — чыстая логіка з host-тэстамі. Апаратнай праверкі
зборніка не было; піны, табліцы і парогі задае канкрэтны праект.
