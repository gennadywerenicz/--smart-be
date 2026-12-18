#!/usr/bin/env python3
"""Праверка архіва здачы праекта: склад і кантрольныя сумы.

Архіў лічыцца гатовым толькі пасля праверкі распакоўкай і зборкай з
яго ў чыстай папцы; гэты скрыпт правярае склад і SHA256SUMS.
"""
from __future__ import annotations

import argparse
import hashlib
from pathlib import Path

REQUIRED = ("README.md", "bom.csv", "SHA256SUMS")
REQUIRED_DIRS = ("gerber", "release")
RECOMMENDED = ("LICENSE", "VERSION")


def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(65536), b""):
            h.update(chunk)
    return h.hexdigest()


def check_delivery(root: str | Path) -> tuple[list[str], list[str]]:
    root = Path(root)
    errors: list[str] = []
    warnings: list[str] = []
    if not root.is_dir():
        return [f"няма папкі архіва: {root}"], warnings
    for name in REQUIRED:
        if not (root / name).is_file():
            errors.append(f"няма файла {name}")
    for name in REQUIRED_DIRS:
        d = root / name
        if not d.is_dir() or not any(d.iterdir()):
            errors.append(f"няма файлаў у папцы {name}/")
    for name in RECOMMENDED:
        if not (root / name).is_file():
            warnings.append(f"няма {name} (рэкамендуецца)")
    if not list(root.glob("*.kicad_sch")) and not list(root.glob("hw/*.kicad_sch")):
        warnings.append("няма схемы KiCad у архіве: зыходнікі важней за адзін .bin")
    sums = root / "SHA256SUMS"
    if sums.is_file():
        for line in sums.read_text(encoding="utf-8").splitlines():
            line = line.strip()
            if not line:
                continue
            parts = line.split(None, 1)
            if len(parts) != 2:
                errors.append(f"дрэнны радок SHA256SUMS: {line!r}")
                continue
            expected, rel = parts[0].lower(), parts[1].lstrip("*").strip()
            target = root / rel
            if not target.is_file():
                errors.append(f"у SHA256SUMS ёсць, на дыску няма: {rel}")
            elif sha256(target) != expected:
                errors.append(f"сума не сыходзіцца: {rel}")
    return errors, warnings


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archive", nargs="?", default="archive/v1.0")
    args = parser.parse_args(argv)
    errors, warnings = check_delivery(args.archive)
    for e in errors:
        print("ПАМЫЛКА:", e)
    for w in warnings:
        print("Папярэджанне:", w)
    print("Архіў поўны па складзе" if not errors else "Архіў не поўны")
    print("Далей: распакаваць у чыстую папку і сабраць толькі па README.")
    return 1 if errors else 0


if __name__ == "__main__":
    raise SystemExit(main())
