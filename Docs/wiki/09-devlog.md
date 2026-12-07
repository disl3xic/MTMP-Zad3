# Denník vývoja

## 2026-12-07 – Fáza 0: príprava a wiki
- Kontrola projektu: `Zadanie3.uproject`, UE 5.8.4, Blueprint-only šablóna (bez `Source/`), git neexistoval.
- `git init`, `.gitignore` pre Unreal (vrátane `Content/DemoTemplate/`, `Content/Developers/`).
- Vytvorená wiki `Docs/wiki/00–10`.
- Unreal MCP nebolo pripojené (editor nebol spustený).
- Súbory: `.gitignore`, `Docs/wiki/*`.

## 2026-12-07 – Fáza 1: C++ jadro
- Pridaný C++ modul `Zadanie3` (`Source/`, záznam `Modules` v `Zadanie3.uproject`), závislosti `Json`, `JsonUtilities`, `DeveloperSettings`.
- `FMillionaireQuestion`, `EMillionairePhase`, `EMillionaireOutcome` (`MillionaireTypes.h`).
- `UQuestionDatabase` – načítanie a validácia JSON, výber otázok bez opakovania.
- `UMillionaireGameSubsystem` – pravidlá, rebríček, istoty, žolíky, časovanie odhalenia, zvuky, delegáty.
- `UMillionaireSettings` – zvukové sloty a oneskorenia v Project Settings.
- `Content/Data/Questions.json` – 45 otázok (3 × 15 úrovní).
- Build `Zadanie3Editor Win64 Development`: úspešný, bez varovaní.
- Pridaný GitHub remote `origin`.
- Súbory: `Source/**`, `Zadanie3.uproject`, `Content/Data/Questions.json`, `Docs/wiki/03, 04, 06, 07, 08, 09`.
