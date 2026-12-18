#!/usr/bin/env python3
"""Чэкліст перад штотыднёвым дэма: каміты, нататкі, логі.

Колькасць камітаў — не мера ўнёску і не ацэнка вучня; скрыпт толькі
паказвае, ці ёсць што паказаць і дзе прабелы ў матэрыялах.
"""
from __future__ import annotations

import argparse
import subprocess
from pathlib import Path

from check_docs import stale_docs


def recent_commits(repo: str | Path = ".", limit: int = 5) -> list[str]:
    proc = subprocess.run(
        ["git", "-C", str(repo), "log", "--oneline", f"-{limit}"],
        capture_output=True, text=True)
    if proc.returncode != 0:
        return []
    return [line for line in proc.stdout.splitlines() if line.strip()]


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repo", default=".")
    parser.add_argument("--docs", default="docs")
    parser.add_argument("--logs", default=".")
    args = parser.parse_args(argv)
    commits = recent_commits(args.repo)
    print("Апошнія каміты:")
    print("\n".join(commits) if commits else "  няма камітаў або не Git-рэпазіторый")
    docs = Path(args.docs)
    if docs.is_dir():
        stale = stale_docs(docs)
        print("Састарэлых нататак:", len(stale))
    else:
        print("Папкі нататак няма:", docs)
    logs = sorted(Path(args.logs).glob("log_*.csv"))
    print("Файлаў лога:", len(logs), logs[-1].name if logs else "")
    print("Дэма: пакажы працуючае рукамі, сумленна назаві непрацуючае,")
    print("наступны крок адной фразай. Непрацуючае з логам — нармальны вынік.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
