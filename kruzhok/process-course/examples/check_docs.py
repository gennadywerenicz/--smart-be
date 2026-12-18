#!/usr/bin/env python3
"""Праверка свежасці нататак праекта (папка markdown, любы рэдактар).

Глядзіць толькі час змены файлаў, змест не чытае і не ацэньвае.
Асабістыя дадзеныя дзяцей у нататках і Git не захоўваюць.
"""
from __future__ import annotations

import argparse
import time
from pathlib import Path


def stale_docs(root: str | Path, max_age_days: float = 7.0,
               now: float | None = None) -> list[tuple[Path, float]]:
    root = Path(root)
    now = time.time() if now is None else now
    out = []
    for p in sorted(root.rglob("*.md")):
        age_days = (now - p.stat().st_mtime) / 86400
        if age_days > max_age_days:
            out.append((p, age_days))
    return out


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("root", nargs="?", default="docs")
    parser.add_argument("--max-age-days", type=float, default=7.0)
    args = parser.parse_args(argv)
    root = Path(args.root)
    if not root.is_dir():
        print(f"няма папкі нататак: {root}")
        return 2
    stale = stale_docs(root, args.max_age_days)
    for p, age in stale:
        print(f"састарэла ({age:.0f} дз.): {p}")
    print("Нататак састарэла:", len(stale))
    return 1 if stale else 0


if __name__ == "__main__":
    raise SystemExit(main())
