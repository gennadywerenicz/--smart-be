#!/bin/bash
# Лакальная праверка перад push: тое ж, што CI, але без чакання сервера.
# Каманды падстройваюць пад праект; адсутныя этапы сумленна прапускаюцца
# з папярэджаннем, а не лічацца зялёнымі.
set -euo pipefail

echo "=== Праверка перад push ==="

if [ -f fw/Makefile ]; then
    make -C fw
else
    echo "ПАПЯРЭДЖАННЕ: няма fw/Makefile, зборка прашыўкі не праверана"
fi

if command -v python3 >/dev/null && [ -f test_logic.py ]; then
    python3 -m pytest test_logic.py -q -m "not hardware"
else
    echo "ПАПЯРЭДЖАННЕ: няма test_logic.py, тэсты логікі не запушчаны"
fi

if [ -f bom.csv ] && [ -f check_bom.py ]; then
    python3 check_bom.py bom.csv
fi

# Сакрэты ў staged-зменах: грубая праверка, не замена чытанню diff.
if git rev-parse --is-inside-work-tree >/dev/null 2>&1; then
    if git diff --cached | grep -Eiq '(api[_-]?key|password|secret|token)[[:space:]]*[:=][[:space:]]*["'"'"'][^"'"'"']+'; then
        echo "ПАМЫЛКА: у staged-зменах падобна на сакрэт. Не пушыць, праверыць diff." >&2
        exit 1
    fi
    git status --short
fi

echo "Лакальныя праверкі пройдзены. Чырвоны CI ўсё роўна не зліваем."
