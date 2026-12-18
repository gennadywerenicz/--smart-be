#!/usr/bin/env python3
"""Структурная праверка адказу ШІ перад выкарыстаннем у прашыўцы.

Праверка не ўстанаўлівае ісціннасць: яна шукае прыкметы, што адказ можна
праверыць (код, спасылка на крыніцу/даташыт, план праверкі на жалезе) і
вядомыя выдуманыя імёны. Словы няўпэўненасці («магчыма») не бракуецца:
сумленная няўпэўненасць лепш за ўпэўненую выдумку. Ісціннасць рэгістраў і
функцый правяраюць па даташыце і загалоўках HAL уручную.
"""
from __future__ import annotations

import argparse
import re
import sys
from dataclasses import dataclass, field

# Імёны, якіх няма ў HAL STM32G4 і якія мадэлі часта выдумляюць.
# Спіс пашыраюць пад свой чып, звяраючыся з загалоўкамі, а не па памяці.
KNOWN_FAKE = (
    "HAL_TIM_SetDeadTime",
    "HAL_ADC_SetDeadTime",
    "HAL_GPIO_ToggleFast",
)


@dataclass
class Report:
    errors: list[str] = field(default_factory=list)
    warnings: list[str] = field(default_factory=list)

    @property
    def ok(self) -> bool:
        return not self.errors


def check_ai_answer(answer: str, known_fake: tuple[str, ...] = KNOWN_FAKE) -> Report:
    report = Report()
    low = answer.lower()
    if "```" not in answer and not re.search(r"\b(HAL_|LL_|__HAL_)\w+\s*\(", answer):
        report.errors.append("няма кода: перапытаць з просьбай даць код")
    for name in known_fake:
        if name in answer:
            report.errors.append(f"вядомае выдуманае імя: {name}")
    if not any(w in low for w in ("даташы", "даташыт", "reference manual", "rm0440",
                                  "errata", "загалоў", "заголовок", "header")):
        report.warnings.append("няма спасылкі на даташыт/RM/загаловак: рэгістры праверыць уручную")
    if not any(w in low for w in ("асцыл", "осцилл", "мульты", "мульти", "правер", "провер", "лог", "вымяр", "вымер", "измер")):
        report.warnings.append("няма плана праверкі на жалезе: запытаць, што вымераць")
    if re.search(r"\b(rm\s+-rf|format\s+[a-z]:|del\s+/[sq])\b", low):
        report.errors.append("у адказе каманда выдалення: не выконваць без разбору ўручную")
    return report


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("file", nargs="?", help="файл з адказам; без яго stdin")
    args = parser.parse_args(argv)
    text = (open(args.file, encoding="utf-8", errors="replace").read()
            if args.file else sys.stdin.read())
    report = check_ai_answer(text)
    for e in report.errors:
        print("ПАМЫЛКА:", e)
    for w in report.warnings:
        print("Папярэджанне:", w)
    print("Вынік:", "можна правяраць далей па даташыце" if report.ok
          else "не выкарыстоўваць да выпраўлення")
    return 0 if report.ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
