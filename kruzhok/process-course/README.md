# Курс «Што вакол кода»

Поўны курс, модулі 1–10: эканоміка і ТЗ, Git і адкат, логі і тэсты/HIL,
KiCad ERC/DRC/BOM, бяспека ШІ, прыватнасць SearXNG, людзі і працэс,
CI/CD, бяспека чалавека, здача праекта. На GitHub не апублікаваны.

Файлы:
- `KURS-VOKRUG-KODA.md` / `.txt` — курс цалкам, з раздзелам выпраўленняў.
- `templates/` — ТЗ на адным лісце, `budget.py`, `.gitignore`, README
  праекта, `ROLES.md`, `DEMO.md`, `soglasie-roditelej.md` (шаблон,
  праверыць лакальна).
- `examples/` — логер і графік, pytest з маркерам `hardware` і мокам,
  `hil_safe.py`, `check_bom.py`, `build_pcb.py` (патрэбны KiCad >= 7),
  `clean_secrets.py`, `check_ai_answer.py`, `searx_filter.py`,
  `demo_check.py`, `check_docs.py`, `log_action.py`,
  `check_delivery.py`, `check_before_push.sh`, `make_archive.sh`,
  шаблон CI `.github/workflows/build.yml`, `test_logic.py`.
- `requirements.txt` — залежнасці прыкладаў, ставіць у venv.

Бяспека: практыка толькі на стэндзе нізкага напружання з абмежаваннем
току і чалавекам побач. HIL без нагляду забаронены, `hil_safe.py` патрабуе
сцяг `--i-am-present`. Тэсты матор не запускаюць. CD прыладу не прашывае.

Праверка без жалеза:
```sh
python3 -m py_compile templates/budget.py examples/*.py
bash -n examples/*.sh
cd examples && python3 -m pytest -m "not hardware" -v   # патрэбны pytest у venv
python3 templates/budget.py
python3 examples/build_pcb.py --dry-run
```
