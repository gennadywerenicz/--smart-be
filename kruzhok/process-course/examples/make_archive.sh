#!/bin/bash
# Зборка архіва версіі праекта: archive/<версія>/ са схемай, платай,
# Gerber, прашыўкай, BOM, README і кантрольнымі сумамі.
# Выкарыстанне: ./make_archive.sh v1.0 [корань-праекта]
# Існуючы архіў не перазапісваецца.
set -euo pipefail

VERSION="${1:?укажы версію, напрыклад v1.0}"
SRC="${2:-.}"
ARCHIVE="$SRC/archive/$VERSION"

if [ -e "$ARCHIVE" ]; then
    echo "ПАМЫЛКА: $ARCHIVE ужо існуе, не перазапісваю" >&2
    exit 1
fi

required=(
    "$SRC/README.md"
    "$SRC/bom.csv"
    "$SRC/fw/build/fw.bin"
)
for f in "${required[@]}"; do
    if [ ! -f "$f" ]; then
        echo "ПАМЫЛКА: няма абавязковага файла $f" >&2
        exit 1
    fi
done
if ! compgen -G "$SRC/hw/*.kicad_sch" >/dev/null; then
    echo "ПАМЫЛКА: няма схемы $SRC/hw/*.kicad_sch" >&2
    exit 1
fi
if [ ! -d "$SRC/gerber" ] || [ -z "$(ls -A "$SRC/gerber")" ]; then
    echo "ПАМЫЛКА: няма Gerber у $SRC/gerber (спачатку build_pcb.py)" >&2
    exit 1
fi

mkdir -p "$ARCHIVE/hw" "$ARCHIVE/gerber" "$ARCHIVE/release"
cp "$SRC/README.md" "$SRC/bom.csv" "$ARCHIVE/"
cp "$SRC"/hw/*.kicad_sch "$ARCHIVE/hw/"
cp "$SRC"/hw/*.kicad_pcb "$ARCHIVE/hw/" 2>/dev/null || \
    echo "ПАПЯРЭДЖАННЕ: няма .kicad_pcb"
cp -r "$SRC/gerber/." "$ARCHIVE/gerber/"
cp "$SRC/fw/build/fw.bin" "$ARCHIVE/release/"
for opt in LICENSE VERSION; do
    if [ -f "$SRC/$opt" ]; then
        cp "$SRC/$opt" "$ARCHIVE/"
    else
        echo "ПАПЯРЭДЖАННЕ: няма $opt"
    fi
done
echo "$VERSION" > "$ARCHIVE/VERSION"

# Кантрольныя сумы ўсіх файлаў архіва, адносныя шляхі.
(
    cd "$ARCHIVE"
    find . -type f ! -name SHA256SUMS -print0 | sort -z | \
        xargs -0 sha256sum > SHA256SUMS
)

echo "Архіў гатовы: $ARCHIVE"
find "$ARCHIVE" -type f | sort
echo "Праверка: python3 check_delivery.py $ARCHIVE"
echo "Затым распакаваць у чыстую папку і сабраць толькі па README."
