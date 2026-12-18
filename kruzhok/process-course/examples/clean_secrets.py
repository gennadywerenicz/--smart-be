#!/usr/bin/env python3
"""Маскіраванне відавочных сакрэтаў перад адпраўкай тэксту вонкі.

Гэта апошні рубеж, а не гарантыя: рэгулярныя выразы не знойдуць сакрэт,
запісаны незвычайна. Перад адпраўкай тэкст усё роўна чытаюць вачамі.
IP-адрасы па змаўчанні не маскіруюцца: лакальны адрас сам па сабе звычайна
не сакрэт, а яго замена ламае дыягностыку. Для маскіравання ёсць --mask-ip.
"""
from __future__ import annotations

import argparse
import re
import sys

MASK = "***"

_PATTERNS: list[tuple[re.Pattern[str], str]] = [
    # Прыватны ключ цалкам.
    (re.compile(r"-----BEGIN [A-Z ]*PRIVATE KEY-----.*?-----END [A-Z ]*PRIVATE KEY-----", re.S),
     "-----BEGIN PRIVATE KEY-----***-----END PRIVATE KEY-----"),
    # Authorization: Bearer ...
    (re.compile(r"(?i)(authorization\s*:\s*bearer\s+)[A-Za-z0-9._\-+/=]+"), r"\1" + MASK),
    # Вядомыя фарматы токенаў.
    (re.compile(r"\bsk-[A-Za-z0-9_\-]{16,}\b"), "sk-" + MASK),
    (re.compile(r"\bgh[pousr]_[A-Za-z0-9]{20,}\b"), "ghp_" + MASK),
    (re.compile(r"\bAKIA[0-9A-Z]{16}\b"), MASK),
    # Уліковыя дадзеныя ў URL: https://user:pass@host
    (re.compile(r"(://[^/\s:@]+:)[^/\s@]+(@)"), r"\1" + MASK + r"\2"),
    # Прысвойванні: password = "...", api_key: '...', #define TOKEN ...
    (re.compile(
        r"(?i)\b(password|passwd|pwd|api[_-]?key|secret|token|access[_-]?key)\b"
        r"(\s*[:=]\s*)([\"'])(?:(?!\3).)*\3"),
     r"\1\2\3" + MASK + r"\3"),
    (re.compile(
        r"(?i)(#define\s+\w*(?:PASSWORD|PASSWD|API_KEY|SECRET|TOKEN)\w*\s+)"
        r"(?:\"[^\"]*\"|\S+)"),
     r"\1" + MASK),
    (re.compile(
        r"(?i)\b(password|passwd|api[_-]?key|secret|token)\b(\s*[:=]\s*)"
        r"(?![\"'])([^\s,;]+)"),
     r"\1\2" + MASK),
]

_IP = re.compile(r"\b(?:\d{1,3}\.){3}\d{1,3}\b")


def clean_secrets(text: str, mask_ip: bool = False) -> str:
    """Вярнуць копію тэксту з замаскіраванымі відавочнымі сакрэтамі."""
    out = text
    for pattern, repl in _PATTERNS:
        out = pattern.sub(repl, out)
    if mask_ip:
        out = _IP.sub("***.***.***.***", out)
    return out


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("file", nargs="?", help="файл; без яго чытаецца stdin")
    parser.add_argument("--mask-ip", action="store_true",
                        help="маскіраваць і IP-адрасы")
    args = parser.parse_args(argv)
    if args.file:
        with open(args.file, encoding="utf-8", errors="replace") as f:
            text = f.read()
    else:
        text = sys.stdin.read()
    sys.stdout.write(clean_secrets(text, mask_ip=args.mask_ip))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
