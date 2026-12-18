# 14. Логіка на C: структуры, буферы, стану

Ідэя і зыходнікі: Генадзь Вярэніч (Gennady Werenicz).

Жывой прыклад. Батарэя села да 3,4 В — прылада ўшло ў сон. Салнце
падняло напружанне да 3,45 В — праснулось, уключло нагрузку,
напружанне прасело назад да 3,38 В — зноў сон. І так па кругу,
пакуль батарэя не ўмрёт окончацельно. Лечыцца двума парогамі замест
аднаго: сон пры 3,4 В, прабуждзенне пры 3,6 В. Такая мелочы — а гэта
і ёсць логіка прашыўкі: стану, парогі, буферы і час, оформленныя
так, каб іх можна было праверыць тэстам, а не ночным дзежурствам у
прылады.

Асобны модуль-шпаргалка: як оформляць логіку прашыўкі, каб
стан не расползалось па глобальным пераменным, а код можна было
правяраць host-тэстамі да жалеза. Гэта не падручнік языка C цалкам і не
замена модулю 11 пра памяць: тут структуры, масівы, кальцавай
буфер, стэк, умовы, цыклы, час і канчатковы аўтамат.

## Маршрут

Шпаргалка маршрута:

| Раздзел | Пытанне | Файл |
|---|---|---|
| 01 | Калі структура, калі масіў, як перадаваць і дзе `const`/`NULL`/`size_t`? | [01-struktury-massivy.md](01-struktury-massivy.md) |
| 02 | Як зрабіць SPSC ring без гонок і не згубіць адзін слот? | [02-koltsevoy-bufer.md](02-koltsevoy-bufer.md) |
| 03 | Калі патрэбны стэк LIFO і як не выйсці за мяжы? | [03-stek.md](03-stek.md) |
| 04 | Guard clause, гістэрэзіс, debounce, цыклы, тайм-аўты і перапаўненне часе | [04-usloviya-cikly-vremya.md](04-usloviya-cikly-vremya.md) |
| 05 | `enum`, state machine, wire-format пакета і шаблон модуля `.h/.c` | [05-state-machine-shablon-modulya.md](05-state-machine-shablon-modulya.md) |
| Прыклады | Чыстая логіка і host-тэсты | [examples/README.md](examples/README.md) |

## Ключавыя словы пошуку

C logic, struct, config vs state, const pointer, NULL check, size_t,
array count, span, enum state, state machine, guard clause, hysteresis,
debounce, timeout, uint32_t wraparound, periodic schedule, SPSC,
ring buffer, circular buffer, head tail, count, capacity N, atomic,
memory_order_acquire, memory_order_release, volatile is not atomic,
stack LIFO, packet padding, wire format, little endian, serialization,
pdMS_TO_TICKS, FreeRTOS delay, host tests.

## Вердзікт аўдыта зыходніка

Ценно: стан у структуры, перадача па паказальніку, масіў з даўжынёй,
ring для патоку, enum+switch, ранніе вяртанні, гістэрэзіс, debounce,
тайм-аўты і шаблон модуля.

Іспраўлено: `volatile` не робіць SPSC ring бяспечным; у прыкладзе з
`next == tail` ёмістасць была `N-1`, а не `N`; індэксы `uint8_t` ламаюцца
пры памеры болей 255 і пры перапаўненні; структура пакета не з'яўляецца
wire-format з-за padding і endianness; стан у структуры павінна
быць `enum`, а не `uint8_t` з магічнымі лікамі; getter/setter на
кожнае поле не дагма; debounce адным інтэрвалам не роўны ўстойчываму
стану; час сраўніваецца вычытаннем `now - start`, а не сложеннем
дзедлайна; затрымка FreeRTOS пішацца `pdMS_TO_TICKS(10)`, а не дзяленнем
на `portTICK_PERIOD_MS`.

Апаратнага тэсту модуля не было: логіка правераная host-тэстамі.
На жалезе не правяралася.
