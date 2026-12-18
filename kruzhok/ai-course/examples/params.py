"""Параметры генерацыі на прыкладзе лакальнай Ollama і воблачнага API.

Набор і сэнс параметраў залежаць ад правайдара і мадэлі: правярайце
дакументацыю канкрэтнай мадэлі, а не пераносьце лічбы ўсляпую.
Ключ API — толькі з пераменнай асяроддзя, не ў кодзе.
"""
import os

import requests

# Для кода: нізкая тэмпература, ліміт адказу. Для ідэй: вышэй.
CODE_OPTIONS = {"temperature": 0.1, "top_p": 0.9, "num_predict": 1000}
IDEA_OPTIONS = {"temperature": 0.8, "top_p": 0.95, "num_predict": 500}


def ask_ollama(prompt: str, options: dict, model: str = "qwen2.5-coder:7b") -> str:
    r = requests.post(
        os.environ.get("OLLAMA_URL", "http://127.0.0.1:11434") + "/api/generate",
        json={"model": model, "prompt": prompt, "stream": False,
              "options": options},
        timeout=120,
    )
    r.raise_for_status()
    return r.json().get("response", "")


def ask_cloud(prompt: str, temperature: float = 0.1, max_tokens: int = 2000) -> str:
    """Воблачны варыянт. Патрэбны пакет openai і OPENAI_API_KEY у асяроддзі.
    Даступнасць сэрвісу, цэны і ўмовы акаўнта правярайце загадзя."""
    from openai import OpenAI

    client = OpenAI(api_key=os.environ["OPENAI_API_KEY"])
    r = client.chat.completions.create(
        model=os.environ.get("AI_MODEL", "gpt-4o-mini"),
        temperature=temperature,
        max_tokens=max_tokens,
        messages=[
            {"role": "system",
             "content": "Ты інжынер па STM32G474. Калі не ведаеш — скажы, што не ведаеш."},
            {"role": "user", "content": prompt},
        ],
        timeout=60,
    )
    return r.choices[0].message.content or ""


if __name__ == "__main__":
    print(ask_ollama("Функцыя чытання ADC1 на STM32G474, толькі код C.",
                     CODE_OPTIONS))
