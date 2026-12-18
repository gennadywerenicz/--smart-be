#!/usr/bin/env python3
"""Бюджэт праекта гуртка: дэталі + дастаўка + запас + агульныя выдаткі.

Цэны правяраюцца на дату закупкі. Валюта — параметр, не зашыта ў код.
Запас выбіраюць па рызыцы: паўтор вядомай платы ~10%, першая сілавая
плата 30-50% або запасны камплект ключоў асобным радком.
"""

CURRENCY = "BYN"  # памяняць пад свае цэны

PARTS = [
    # назва, цана за штуку, колькасць
    ("плата G474", 80.0, 1),
    ("MOSFET", 5.0, 6),
    ("ESP32", 25.0, 1),
    ("шунт", 2.0, 3),
    ("рэзістары/кандэнсатары, набор", 20.0, 1),
]
DELIVERY = 30.0        # дастаўка і магчымыя плацяжы пры атрыманні
SHARED = 0.0           # доля агульных стэндаў/інструментаў, калі лічым яе сюды
RESERVE_PCT = 20.0     # запас на брак, па рызыцы праекта
LIMIT = 200.0          # ліміт гуртка на праект


def total(parts=PARTS, delivery=DELIVERY, shared=SHARED,
          reserve_pct=RESERVE_PCT):
    parts_sum = sum(price * qty for _, price, qty in parts)
    reserve = (parts_sum + delivery) * reserve_pct / 100.0
    return parts_sum, reserve, parts_sum + delivery + shared + reserve


def main():
    parts_sum, reserve, grand = total()
    print(f"Дэталі:   {parts_sum:.2f} {CURRENCY}")
    print(f"Дастаўка: {DELIVERY:.2f} {CURRENCY}")
    print(f"Агульныя: {SHARED:.2f} {CURRENCY}")
    print(f"Запас {RESERVE_PCT:.0f}%: {reserve:.2f} {CURRENCY}")
    print(f"Разам:    {grand:.2f} {CURRENCY}")
    print(f"Ліміт:    {LIMIT:.2f} {CURRENCY}")
    if grand <= LIMIT:
        print(f"ХАПАЕ, рэшта {LIMIT - grand:.2f} {CURRENCY}")
    else:
        print(f"НЕ ХАПАЕ {grand - LIMIT:.2f} {CURRENCY}: "
              "прыбраць лішняе, узяць танней або дзяліць на этапы")


if __name__ == "__main__":
    main()
