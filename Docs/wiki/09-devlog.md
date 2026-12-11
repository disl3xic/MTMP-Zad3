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

## 2026-12-07 – Fáza 2: UI (Unreal MCP)
- Materiál `M_UI_Background` (radiálny prechod).
- Widgety `WBP_MainMenu`, `WBP_Rules`, `WBP_Game`, `WBP_AudienceChart`, `WBP_PhoneFriend`, `WBP_Result` vrátane grafov (DSL cez MCP).
- `BP_MillionaireGameMode` (bez pawnu, UI-only vstup, kurzor), mapa `L_Millionaire` (vytvoril študent), nastavená ako štartovacia mapa editora aj hry (`Config/DefaultEngine.ini`).
- Test v PIE: menu, otázky, správna odpoveď, 50:50, Publikum, Telefón, Odstúpiť, výsledok, Hrať znova – funguje.
- Opravy: `Set Input Mode UI Only` bez fokus widgetu, zalamovanie textu odpovedí, obrysy riadkov rebríčka, tlačidlo „Odstúpiť“ presunuté vľavo dole (prekrývalo „Telefón“).
- Súbory: `Content/UI/**`, `Content/Blueprints/BP_MillionaireGameMode`, `Content/Maps/L_Millionaire`, `Config/DefaultEngine.ini`, `Docs/wiki/05, 06, 07, 08, 09`.

## 2026-12-11 – Oprava asociácie enginu
- Projekt sa pri otváraní pýtal na konverziu (verzia „?“). `EngineAssociation` zmenený z GUID na `"5.8"`.
- Súbory: `Zadanie3.uproject`, `Docs/wiki/07, 09`.
