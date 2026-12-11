# Zdroje a využitie AI

## Zdroje
| Zdroj | Použité na | Licencia / odkaz |
|---|---|---|
| Unreal Engine 5.8.4 (Epic Games) | Herný engine, šablóna projektu | Unreal Engine EULA |
| Písmo Roboto (`/Engine/EngineFonts/Roboto`) | Všetky texty UI | Súčasť Unreal Engine, dodané s enginom (Apache 2.0) |
| Formát hry „Who Wants to Be a Millionaire“ | Inšpirácia pravidiel (rebríček, žolíky) | Iba herný koncept, žiadne prevzaté assety |

## Zvuky
Pôvodné súbory sú v `Audio_src/`, importované assety v `Content/Audio/`: `S_Music_EpicGames` (Looping), `S_Correct_Applause`, `S_Wrong_CrowdShocked`.

| Súbor | Názov / autor | Použité na | Odkaz | Licencia |
|---|---|---|---|---|
| `mixkit-epic-games-76.mp3` | „Epic Games“ – Ahjay Stelino (Mixkit), 1:39 | Hudba v pozadí (menu aj hra, opakuje sa) | https://mixkit.co/free-stock-music/tag/games/ (zoznam skladieb; Mixkit nemá stránku pre jednotlivú skladbu) | Mixkit Stock Music Free License – https://mixkit.co/license/#musicFree |
| `mixkit-small-group-moderate-applause-505.wav` | „Small group moderate applause“ (Mixkit), 0:06 | Potlesk po správnej odpovedi | https://mixkit.co/free-sound-effects/applause/ | Mixkit Sound Effects Free License – https://mixkit.co/license/#sfxFree |
| `universfield-crowd-shocked-reaction-352766.mp3` | „Crowd Shocked Reaction“ – Universfield (Pixabay), 0:03 | Reakcia publika po nesprávnej odpovedi | https://pixabay.com/sound-effects/people-crowd-shocked-reaction-352766/ (autor: https://pixabay.com/users/universfield-28281460/) | Pixabay Content License – https://pixabay.com/service/license-summary/ (bezplatné použitie aj bez uvedenia autora, zakázaný samostatný predaj/distribúcia nezmeneného obsahu) |

Zvuky vybral a stiahol študent, AI (Claude Code) navrhla zdroje a overila názvy, autorov a odkazy (2026-12-11).

## Využitie AI
| Dátum | Úloha | Čo urobila AI (Claude Code) | Čo urobil študent |
|---|---|---|---|
| 2026-12-07 | Fáza 0 – príprava | Inicializácia gitu, `.gitignore`, vytvorenie kostry wiki v slovenčine | Zadanie, špecifikácia hry (START_PROMPT.md, CLAUDE.md), kontrola a schválenie |
| 2026-12-07 | Fáza 1 – C++ jadro | Návrh a napísanie C++ modulu (`UQuestionDatabase`, `UMillionaireGameSubsystem`, `UMillionaireSettings`), algoritmy žolíkov, 45 slovenských otázok, build a oprava chýb, dokumentácia | Schválenie pridania C++ modulu, rozhodnutia o gite, kontrola otázok a kódu |
| 2026-12-07 | Fáza 2 – UI | Vytvorenie všetkých UMG widgetov, materiálu pozadia, GameMode a grafov Blueprintov cez Unreal MCP; testovanie v PIE; oprava rozloženia | Výber prístupu (možnosť B), vytvorenie a uloženie mapy `L_Millionaire`, zapnutie pluginu All Toolsets, kontrola v editore |
| 2026-12-11 | Fáza 3 – zvuky a vylepšenia | Návrh vylepšení, C++ (najlepšia výhra – SaveGame, hlasitosť a plynulosť hudby), vzhľad vyčerpaných žolíkov, „Nový rekord!“, návrh zdrojov zvukov a overenie odkazov, nastavenie zvukov | Požiadavka na zvuky a vyčerpané žolíky, výber vylepšení, výber a stiahnutie zvukov, import do editora |
| 2026-12-11 | Fáza 4 – dokumentácia | Zostavenie `Docs/Sprievodny_dokument.md` z wiki vrátane deklarácie AI, body prezentácie, oprava nastavenia balenia otázok | Požiadavka na dokument a jeho zameranie (prvý agentický projekt), kontrola a doplnenie mena |
