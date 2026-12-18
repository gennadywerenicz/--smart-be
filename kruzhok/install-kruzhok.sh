#!/bin/bash
# Усталяванне мінімальнага набору софта гуртка на Debian 12.
# WhatsApp блакуе скрыпты, таму файл называецца .sh.txt.
# Выкарыстанне:
#   cp install-kruzhok.sh.txt install-kruzhok.sh
#   chmod +x install-kruzhok.sh
#   ./install-kruzhok.sh
# Скрыпт ставіць ТОЛЬКІ пакеты з афіцыйнага рэпазіторыя Debian.
# STM32CubeIDE/CubeProgrammer (сайт ST, рэгістрацыя) і VS Code/VSCodium
# (свае рэпазіторыі) ставяцца ўручную асобна, тут іх няма свядома.
set -euo pipefail

if [ ! -r /etc/os-release ]; then
  echo "Не знайшоў /etc/os-release, гэта не Debian. Стоп." >&2
  exit 1
fi
. /etc/os-release
if [ "${ID:-}" != "debian" ]; then
  echo "Гэта не Debian (ID=${ID:-?}). Скрыпт разлічаны на Debian 12. Стоп." >&2
  exit 1
fi
echo "Сістэма: $PRETTY_NAME"

PACKAGES=(
  git build-essential make cmake ninja-build
  gcc-arm-none-eabi binutils-arm-none-eabi gdb-multiarch
  openocd stlink-tools dfu-util
  picocom tio minicom can-utils
  python3 python3-venv pipx python3-matplotlib python3-serial
  mc htop nano
)

# Поўны набор вядучага: раскаменціраваць пры неабходнасці.
# PACKAGES+=(kicad pulseview sigrok-cli wireshark doxygen libreoffice)

sudo apt update
sudo apt install -y "${PACKAGES[@]}"

# Доступ да UART і USB-прылад без root.
sudo usermod -aG dialout,plugdev "$USER"
echo "Дададзены ў групы dialout і plugdev. Выйдзі і зайдзі нанова, правер: id"

echo
echo "Праверка версій:"
git --version
arm-none-eabi-gcc --version | head -1
openocd --version 2>&1 | head -1 || true
python3 --version
tio --version || true
echo "Гатова. Рэдактар (VS Code/VSCodium) і софт ST ставяцца ўручную."
