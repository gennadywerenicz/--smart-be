# Прыклады прыёмаў

← [Зборнік прыёмаў](../README.md)

Тут ляжыць код, на які ссылаюцца файлы зборніка. Усё — чыстая
логіка без HAL: яе можна сабраць і прагнаць на звычайным камп'ютаре,
жалеза для праверкі не трэба.

`priemy_logic.h/.c` — самі прыёмы: інтэрпаляцыя, EMA Q4, oversampling,
гістэрэзіс, лічыльнік FAULT, лінейная рампа, PID з anti-windup, debounce.
`test_priemy_logic.c` — host-тэсты да іх.

Праверка:

```sh
gcc -std=c11 -Wall -Wextra -Werror priemy_logic.c test_priemy_logic.c -o /tmp/test_priemy
/tmp/test_priemy
```

Поўная логіка ТЗ з табліцамі датчыкаў і станамі —
у [прыкладах урокаў ТЗ](../../06-projects/termokontroller-tz/tz1-tz2/examples/README.md).
Апаратнай праверкі прыкладаў не было: тэсты правяраюць логіку, а не
паведзенне на рэальным датчыку і матары.
