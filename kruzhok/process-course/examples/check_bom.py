#!/usr/bin/env python3
"""Праверка BOM (CSV з KiCad або ручная табліца) перад заказам.

Правяраецца паўната палёў, а не наяўнасць у краме: наяўнасць і цану
правяраюць рукамі на дату заказу і запісваюць у калонкі Stock/Price/Date.
Калонкі распазнаюцца па некалькіх імёнах (англ./бел./рус.).
"""
from __future__ import annotations

import argparse
import csv
import sys
from dataclasses import dataclass, field
from pathlib import Path

ALIASES = {
    "designator": ("designator", "reference", "ref", "поз", "пазначэнне", "обозначение"),
    "value": ("value", "намінал", "значэнне", "номинал", "значение"),
    "footprint": ("footprint", "корпус", "пасадачнае месца", "посадочное место"),
    "mpn": ("mpn", "part number", "manufacturer part", "артыкул вытворцы", "артикул производителя"),
    "supplier": ("lcsc", "supplier part", "код пастаўшчыка", "код поставщика"),
    "qty": ("qty", "quantity", "кольк.", "колькасць", "кол-во", "количество"),
    "stock": ("stock", "наяўнасць", "наличие"),
    "price": ("price", "цана", "цена"),
    "date": ("date", "дата праверкі", "дата проверки"),
    "substitute": ("substitute", "замена", "аналаг", "аналог"),
}


@dataclass
class BomReport:
    errors: list[str] = field(default_factory=list)
    warnings: list[str] = field(default_factory=list)
    rows: int = 0

    @property
    def ok(self) -> bool:
        return not self.errors


def _norm(name: str) -> str:
    return name.strip().lower().lstrip("\ufeff")


def check_bom(path: str | Path) -> BomReport:
    report = BomReport()
    with open(path, newline="", encoding="utf-8-sig") as f:
        sample = f.read(4096)
        f.seek(0)
        try:
            dialect = csv.Sniffer().sniff(sample, delimiters=",;\t")
        except csv.Error:
            dialect = csv.excel
        reader = csv.DictReader(f, dialect=dialect)
        if not reader.fieldnames:
            report.errors.append("BOM пусты або без загалоўка")
            return report
        colmap: dict[str, str] = {}
        for raw in reader.fieldnames:
            n = _norm(raw)
            for key, names in ALIASES.items():
                if n in names and key not in colmap:
                    colmap[key] = raw
        for required in ("designator", "value", "footprint"):
            if required not in colmap:
                report.errors.append(f"няма калонкі {required}")
        if "mpn" not in colmap and "supplier" not in colmap:
            report.errors.append("няма ні MPN, ні кода пастаўшчыка: дэталь не заказаць адназначна")
        for i, row in enumerate(reader, start=2):
            if not any((v or "").strip() for v in row.values()):
                continue
            report.rows += 1

            def get(key: str) -> str:
                col = colmap.get(key)
                return (row.get(col) or "").strip() if col else ""

            ref = get("designator") or f"радок {i}"
            for required in ("designator", "value", "footprint"):
                if required in colmap and not get(required):
                    report.errors.append(f"{ref}: пустое поле {required}")
            if not get("mpn") and not get("supplier"):
                report.warnings.append(f"{ref}: няма MPN/кода пастаўшчыка")
            qty = get("qty")
            if qty:
                try:
                    if int(float(qty.replace(",", "."))) <= 0:
                        report.errors.append(f"{ref}: колькасць <= 0")
                except ValueError:
                    report.errors.append(f"{ref}: колькасць не лік: {qty!r}")
            if "stock" in colmap and not get("stock"):
                report.warnings.append(f"{ref}: наяўнасць не праверана")
            if "price" in colmap and not get("price"):
                report.warnings.append(f"{ref}: цана не запісана")
            if ("stock" in colmap or "price" in colmap) and not get("date"):
                report.warnings.append(f"{ref}: няма даты праверкі наяўнасці/цаны")
    if report.rows == 0:
        report.errors.append("у BOM няма пазіцый")
    return report


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bom", help="шлях да bom.csv")
    parser.add_argument("--strict", action="store_true",
                        help="папярэджанні таксама лічыць памылкай")
    args = parser.parse_args(argv)
    report = check_bom(args.bom)
    for e in report.errors:
        print("ПАМЫЛКА:", e)
    for w in report.warnings:
        print("Папярэджанне:", w)
    print(f"Пазіцый: {report.rows}; памылак: {len(report.errors)}; "
          f"папярэджанняў: {len(report.warnings)}")
    if report.errors or (args.strict and report.warnings):
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
