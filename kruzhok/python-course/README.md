# Курс Python: звязка ПК і МК — рабочыя прыклады

Праграма курса: ../KURS-PYTHON.md (копія ў гэтай папцы пасля публікацыі).
Прыклады: examples/ (Python), firmware/ (C-сніпеты G474),
esp32-gateway/ (шлюз UART→MQTT, config.example.h скапіраваць у
config.h лакальна, у Git не класці).

Запуск: python3 -m venv .venv && .venv/bin/pip install -r requirements.txt
Порт: --port /dev/ttyACM0 (Nucleo) або KRUZHOK_PORT. Практыка толькі
на стэндзе нізкага напружання; дыстанцыйнае кіраванне прывадам не робіцца.
