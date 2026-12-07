# Zdroje a využitie AI

## Zdroje
| Zdroj | Použité na | Licencia / odkaz |
|---|---|---|
| Unreal Engine 5.8.4 (Epic Games) | Herný engine, šablóna projektu | Unreal Engine EULA |
| Písmo Roboto (`/Engine/EngineFonts/Roboto`) | Všetky texty UI | Súčasť Unreal Engine, dodané s enginom (Apache 2.0) |
| Formát hry „Who Wants to Be a Millionaire“ | Inšpirácia pravidiel (rebríček, žolíky) | Iba herný koncept, žiadne prevzaté assety |

## Využitie AI
| Dátum | Úloha | Čo urobila AI (Claude Code) | Čo urobil študent |
|---|---|---|---|
| 2026-12-07 | Fáza 0 – príprava | Inicializácia gitu, `.gitignore`, vytvorenie kostry wiki v slovenčine | Zadanie, špecifikácia hry (START_PROMPT.md, CLAUDE.md), kontrola a schválenie |
| 2026-12-07 | Fáza 1 – C++ jadro | Návrh a napísanie C++ modulu (`UQuestionDatabase`, `UMillionaireGameSubsystem`, `UMillionaireSettings`), algoritmy žolíkov, 45 slovenských otázok, build a oprava chýb, dokumentácia | Schválenie pridania C++ modulu, rozhodnutia o gite, kontrola otázok a kódu |
| 2026-12-07 | Fáza 2 – UI | Vytvorenie všetkých UMG widgetov, materiálu pozadia, GameMode a grafov Blueprintov cez Unreal MCP; testovanie v PIE; oprava rozloženia | Výber prístupu (možnosť B), vytvorenie a uloženie mapy `L_Millionaire`, zapnutie pluginu All Toolsets, kontrola v editore |
