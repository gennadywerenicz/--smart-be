"""База ведаў гуртка па ключах: SQLite FTS5, без вектараў.

Адна табліца FTS5 — няма расінхрону паміж звычайнай табліцай і індэксам.
Дублі адсякаем праверкай title+content перад устаўкай.
"""
import re
import sqlite3

SYNONYMS = {
    "дэдтайм": "deadtime",
    "брэйк": "break",
    "шім": "pwm",
    "перагрэў": "overheat",
}
STOP = {"як", "што", "для", "пры", "ці", "або", "гэта", "не", "на", "у", "і", "а"}


def normalize(text: str) -> str:
    text = text.lower().replace("ё", "е")
    words = re.findall(r"[a-z0-9а-яёіў]+", text)
    return " ".join(SYNONYMS.get(w, w) for w in words)


def connect(path: str = "kruzhok.db") -> sqlite3.Connection:
    conn = sqlite3.connect(path)
    conn.execute(
        "CREATE VIRTUAL TABLE IF NOT EXISTS knowledge USING fts5("
        "title, content, keys, source UNINDEXED, tokenize='unicode61')"
    )
    return conn


def add_knowledge(conn, keys, title, content, source="kruzhok") -> bool:
    """True калі дадалі, False калі такі запіс ужо ёсць (дубль)."""
    exists = conn.execute(
        "SELECT 1 FROM knowledge WHERE title = ? AND content = ? LIMIT 1",
        (title, content),
    ).fetchone()
    if exists:
        return False
    conn.execute(
        "INSERT INTO knowledge (title, content, keys, source) VALUES (?, ?, ?, ?)",
        (title, content, normalize(" ".join(keys)), source),
    )
    conn.commit()
    return True


def search_by_keys(conn, query: str, limit: int = 3):
    """Пошук па словах пытання. Кожнае слова ў двукоссі, злучаем OR:
    звычайнае пытанне са знакамі прыпынку не ламае сінтаксіс FTS5.
    rank у FTS5: менш = лепш, таму ORDER BY rank."""
    words = [w for w in normalize(query).split() if w not in STOP and len(w) > 1]
    if not words:
        return []
    match = " OR ".join(f'"{w}"' for w in words)
    rows = conn.execute(
        "SELECT title, content, source FROM knowledge "
        "WHERE knowledge MATCH ? ORDER BY rank LIMIT ?",
        (match, limit),
    ).fetchall()
    return [{"title": r[0], "content": r[1], "source": r[2]} for r in rows]


if __name__ == "__main__":
    db = connect()
    add_knowledge(db, ["G474", "ADC", "DMA"], "ADC DMA",
                  "ADC G474: DMA Circular, HAL_ADC_Start_DMA, інакш адно вымярэнне і стоп.")
    add_knowledge(db, ["G474", "TIM", "deadtime"], "Dead Time",
                  "TIM1 BDTR DTG: dead time лічыць па даташыце драйвера і ключоў, "
                  "правяраць асцылографам паўзу паміж верхнім і ніжнім ключом.")
    add_knowledge(db, ["G474", "fault", "break"], "Break",
                  "Break ад кампаратара напрамую ў TIM1, без працэсара.")
    print(search_by_keys(db, "дэдтайм для мосфета?!"))
