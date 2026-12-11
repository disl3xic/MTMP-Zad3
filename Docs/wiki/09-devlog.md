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

## 2026-12-11 – Fáza 3 (časť 1): najlepšia výhra, hudba, vyčerpané žolíky
- C++: `UMillionaireSaveGame` (`BestPrize`), `GetBestPrize`, `WasNewBestPrize`, uloženie v `FinishGame`; nastavenie `MusicVolume`; rovnaká hudba sa nereštartuje; hudba sa na konci hry zastaví iba pri výhre. Build bez chýb a varovaní.
- `WBP_Game`: žolíky zabalené do `Overlay` s červeným „X“, po použití X + priehľadný text.
- `WBP_MainMenu`: `TxtBest` „Najlepšia výhra“. `WBP_Result`: `TxtRecord` „Nový rekord!“.
- Test v PIE: najlepšia výhra v menu, X po 50:50 ostáva aj na ďalšej otázke, výsledok bez rekordu pri nižšej výhre.
- Zvuky: čaká sa na súbory od študenta (Mixkit/Pixabay).
- Súbory: `Source/Zadanie3/**`, `Content/UI/WBP_Game, WBP_MainMenu, WBP_Result`, `Docs/wiki/03, 05, 07, 09`.

## 2026-12-11 – Fáza 3 (časť 2): zvuky a balenie
- Študent vybral a stiahol zvuky (Mixkit, Pixabay) do `Audio_src/` a importoval ich do `Content/Audio/`.
- Premenované na `S_Music_EpicGames` (Looping), `S_Correct_Applause`, `S_Wrong_CrowdShocked`; priradené v Project Settings > Game > Milionár.
- Packaging: `Data` ako non-asset adresár, `/Game/Audio` v „Directories to Always Cook“.
- Zdroje, autori, odkazy a licencie zvukov zapísané v `08-sources-and-ai.md`.
- Súbory: `Audio_src/*`, `Content/Audio/*`, `Config/DefaultGame.ini`, `Docs/wiki/06, 07, 08, 09`.

## 2026-12-11 – Fáza 4: dokumentácia
- `Docs/Sprievodny_dokument.md` – sprievodný dokument (úvod, ovládanie a pravidlá, architektúra, formát otázok, nad rámec, zdroje, deklarácia AI ako prvý agentický projekt).
- Balenie: `Data` presunuté z „Non-Asset Directories to Package“ na „…To Copy“, aby bol `Questions.json` v zabalenej hre editovateľný.
- Wiki: 00 (odkaz na dokument), 02 (rozsah – rekord), 06, 08, 10 (prezentácia).
- Súbory: `Docs/**`, `Config/DefaultGame.ini`.
- Sprievodný dokument prevedený do Wordu: `Docs/Sprievodny_dokument.docx` (A4, Calibri, číslovanie strán, 6 strán). Vygenerovaný z Markdown skriptom (knižnica `docx` pre Node.js), skontrolovaný prevodom do PDF. Ďalej sa upravuje iba vo Worde.

## 2026-12-11 – Odovzdanie
- Oprava cooku: `GameFeatureData` v Asset Manager (`Config/DefaultGame.ini`).
- Zabalená hra Win64 Shipping (`BuildCookRun`), otestovaná: menu, otázka z JSON, rebríček, žolíky; slovenská diakritika v poriadku.
- Súbory na odovzdanie v `Odovzdanie/` (mimo gitu): `Zadanie3_build.zip` (410 MB), `Zadanie3_projekt.zip` (108 MB, bez Binaries/Intermediate/Saved/DerivedDataCache), `Zadanie3_screenshot.png`, `Zadanie3_opis.pdf` (+ `.docx`).
