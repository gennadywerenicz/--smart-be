# Цэны прац аўтаэлектрыка

Апублікавана на GitHub па рашэнні Генадзя 2026-12-17 (ранейшае рашэнне не публікаваць адменена ім жа). Ідэя і зыходны матэрыял: Gennady Werenicz.

- `CENY-AVTOELEKTRIKA.md` / `.txt` — метад фарміравання цэн, дыягностыка,
  запчасткі, гарантыя, прашыўка і ключы асобным раздзелам.
- `calculator_hour.py` — калькулятар сабекошту гадзіны і каштарысу адной працы.
- `templates/raschot-chasa.csv` — уваход калькулятара гадзіны, свае лічбы.
- `templates/smeta.md`, `templates/prajs.md` — шаблоны каштарысу і прайса.

Праверка калькулятара:
`python3 calculator_hour.py hour --input templates/raschot-chasa.csv`
