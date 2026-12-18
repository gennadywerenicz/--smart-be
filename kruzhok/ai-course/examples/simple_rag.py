"""Самы просты RAG без вектараў: пошук па словах у сваіх .md файлах.

Для маленькай базы (дзясяткі файлаў) гэтага хапае і гэта празрыста:
відаць, які кавалак і з якога файла трапіў у кантэкст.
"""
import glob
import re


def load_chunks(pattern: str = "doc/*.md", max_chars: int = 1500):
    chunks = []
    for path in sorted(glob.glob(pattern)):
        with open(path, encoding="utf-8") as f:
            text = f.read()
        # Рэжам па загалоўках, а не па словах: код і табліцы не рвуцца.
        parts = re.split(r"\n(?=#{1,3} )", text)
        for part in parts:
            part = part.strip()
            if part:
                chunks.append({"source": path, "text": part[:max_chars]})
    return chunks


def search(chunks, query: str, limit: int = 3):
    words = set(re.findall(r"[a-z0-9а-яёіў]+", query.lower()))
    scored = []
    for chunk in chunks:
        text_words = set(re.findall(r"[a-z0-9а-яёіў]+", chunk["text"].lower()))
        score = len(words & text_words)
        if score:
            scored.append((score, chunk))
    scored.sort(key=lambda x: x[0], reverse=True)
    return [c for _, c in scored[:limit]]


if __name__ == "__main__":
    for hit in search(load_chunks(), "dead time TIM1"):
        print(hit["source"], hit["text"][:200])
