# Formát otázok

Súbor: `Content/Data/Questions.json` (UTF-8). Načítava sa **za behu** pri štarte hry (`UMillionaireGameSubsystem::Initialize`), takže otázky sa dajú meniť bez rebuildu. V zabalenej hre je súbor v `<Build>/Zadanie3/Content/Data/Questions.json` (pozri [06-build-and-run.md](06-build-and-run.md)).

```json
{
  "questions": [
    { "id": 1, "difficulty": 1, "category": "Veda", "question": "…?", "answers": ["…","…","…","…"], "correct": 0 }
  ]
}
```

| Pole | Typ | Pravidlo |
|---|---|---|
| `id` | číslo | povinné, jedinečné |
| `difficulty` | číslo | povinné, 1–15 (úroveň v rebríčku) |
| `category` | text | nepovinné |
| `question` | text | povinné, neprázdne |
| `answers` | pole textov | povinné, presne 4 neprázdne odpovede (A, B, C, D) |
| `correct` | číslo | povinné, 0–3 (0 = A … 3 = D) |

## Validácia
- Každý neplatný záznam sa **preskočí** a do Output Logu sa zapíše varovanie (kategória `LogMillionaire`) s dôvodom, napr. `Question id 12: "correct" must be 0..3, skipped.`
- Duplicitné `id` → druhý záznam sa preskočí.
- Ak pre niektorú obťažnosť nie je žiadna otázka, zapíše sa varovanie.
- Ak súbor chýba, nie je platný JSON, nemá pole `questions` alebo neobsahuje žiadnu platnú otázku, hra nespadne – hlavné menu zobrazí slovenskú hlášku z `GetQuestionsLoadError()`.

## Výber otázky
Úroveň N → náhodná nepoužitá otázka s `difficulty` = N. Ak žiadna nie je, skúsi sa N−1, N−2, … až 1; ak ani tak, najbližšia vyššia obťažnosť. V jednej hre sa otázka (podľa `id`) nikdy neopakuje.

## Ako pridať otázky
1. Otvoriť `Content/Data/Questions.json` v textovom editore (uložiť ako UTF-8).
2. Pridať nový objekt do poľa `questions` s novým `id`.
3. Skontrolovať, že je JSON platný (čiarky medzi objektmi, úvodzovky).
4. Spustiť hru – v Output Logu je riadok `Loaded N valid questions…` a prípadné varovania.

## Aktuálna databáza
45 otázok, 3 na každú úroveň 1–15. Kategórie: Všeobecné, Príroda, Geografia, Veda, Matematika, Literatúra, História, Umenie, Hudba.
