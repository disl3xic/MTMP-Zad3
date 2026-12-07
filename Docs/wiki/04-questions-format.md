# Formát otázok

> Podrobnosti sa doplnia vo fáze 1.

Súbor: `Content/Data/Questions.json`

```json
{ "questions": [ { "id": 1, "difficulty": 1, "category": "Veda", "question": "…?", "answers": ["…","…","…","…"], "correct": 0 } ] }
```

| Pole | Typ | Pravidlo |
|---|---|---|
| `id` | číslo | jedinečný identifikátor |
| `difficulty` | číslo | 1–15 (zodpovedá úrovni v rebríčku) |
| `category` | text | ľubovoľná kategória (napr. „Veda“) |
| `question` | text | znenie otázky |
| `answers` | pole textov | presne 4 odpovede (A, B, C, D) |
| `correct` | číslo | index správnej odpovede 0–3 |
