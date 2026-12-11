# Milionár – sprievodný dokument

**Predmet:** MTMP – zadanie č. 3, variant 2
**Autor:** _[meno a priezvisko]_
**Dátum:** _[dátum odovzdania]_
**Engine:** Unreal Engine 5.8.4 (C++ + UMG)
**Repozitár:** https://github.com/disl3xic/MTMP-Zad3

---

## 1. Úvod a téma

**Milionár** je 2D vedomostná hra na motívy televíznej súťaže „Who Wants to Be a Millionaire“. Hráč odpovedá na 15 otázok so stúpajúcou obťažnosťou, každá má štyri možnosti (A–D) a práve jedna je správna. Za každú správnu odpoveď postúpi o stupeň vyššie vo výhernom rebríčku, až k 1 000 000 €. Pomôcť si môže tromi žolíkmi a kedykoľvek môže odstúpiť s doteraz vyhranou sumou.

Celé používateľské rozhranie je 2D (UMG widgety) a všetky texty v hre sú po slovensky. Herná logika je napísaná v C++, otázky sa načítavajú za behu z externého JSON súboru (bonusová úloha).

| Požiadavka zadania | Riešenie |
|---|---|
| Vedomostná hra typu Milionár | 15 úrovní, výherný rebríček, istoty, 4 odpovede, 3 žolíky, odstúpenie |
| 2D UI | UMG widgety v `Content/UI/` |
| Slovenský jazyk | Všetky texty v hre, otázky aj hlášky |
| Zvuky | Hudba v pozadí, potlesk pri správnej a reakcia publika pri nesprávnej odpovedi |
| **Bonus:** otázky z externého súboru | `Content/Data/Questions.json`, načítanie za behu, validácia, zmena bez rebuildu |

---

## 2. Ovládanie a pravidlá

### Ovládanie
Hra sa ovláda **myšou**. Po spustení sa zobrazí hlavné menu:
- **Hrať** – nová hra,
- **Pravidlá** – popis pravidiel a žolíkov,
- **Koniec** – ukončenie hry.

V menu je zobrazená aj **najlepšia doteraz dosiahnutá výhra** (ukladá sa medzi spusteniami hry).

### Herná obrazovka
- V strede je otázka, pod ňou 4 odpovede A–D v mriežke 2 × 2.
- Vpravo je výherný rebríček – aktuálna úroveň je zvýraznená zlatou, istoty (1 000 € a 32 000 €) a milión sú bielou.
- Vľavo hore sú žolíky **50:50**, **Publikum** a **Telefón**, vľavo dole tlačidlo **Odstúpiť**.
- Nad otázkou je informácia „Otázka N z 15 • hrá sa o X €“.

### Priebeh odpovede
1. Hráč klikne na odpoveď – zafarbí sa **oranžovo** (konečná odpoveď). Žolíky, odstúpenie aj ostatné odpovede sa zablokujú.
2. Po 2 s napätia sa správna odpoveď zafarbí **zeleno**; ak hráč odpovedal zle, jeho odpoveď je **červená**. Zaznie potlesk alebo reakcia publika.
3. Po ďalších 2 s hra pokračuje ďalšou otázkou alebo obrazovkou výsledku.

### Výherný rebríček (€)
100 – 200 – 300 – 500 – **1 000** – 2 000 – 4 000 – 8 000 – 16 000 – **32 000** – 64 000 – 125 000 – 250 000 – 500 000 – **1 000 000**

- **Istoty:** 1 000 € a 32 000 €. Pri nesprávnej odpovedi hráč dostane poslednú dosiahnutú istotu, inak 0 €.
- **Odstúpenie:** hráč odchádza so sumou za už zodpovedané otázky.
- **Výhra:** správna odpoveď na 15. otázku = 1 000 000 €.

### Žolíky (každý iba raz za hru)
- **50:50** – skryje dve náhodné nesprávne odpovede.
- **Publikum** – stĺpcový graf hlasovania pre A–D (súčet 100 %). Publikum má pravdu s pravdepodobnosťou od cca 90 % pri ľahkých otázkach po cca 50 % pri najťažších. Odpovede skryté žolíkom 50:50 majú 0 %.
- **Telefón** – „priateľ“ povie svoj tip slovenskou vetou a podľa nej je zrejmé, ako si je istý („určite je to…“, „myslím, že…“, „neviem, možno…“). Pravdepodobnosť správneho tipu klesá s obťažnosťou (95 % → 45 %).

Použitý žolík je označený **červeným X** a stlmeným textom až do konca hry.

### Výsledok
Obrazovka výsledku zobrazí, či hráč vyhral, prehral alebo odstúpil, vyhranú sumu a pri prekonaní rekordu nápis **„Nový rekord!“**. Tlačidlá: **Hrať znova** a **Menu**.

---

## 3. Architektúra

Hra je rozdelená na **logiku v C++** a **zobrazenie v UMG**. Widgety (Blueprinty) iba volajú funkcie C++ subsystému a reagujú na jeho udalosti – všetky pravidlá a všetka náhoda sú v C++.

```
Questions.json ──► UQuestionDatabase ──► UMillionaireGameSubsystem ──► udalosti ──► UMG widgety
                   (načítanie, validácia,  (stav hry, pravidlá, žolíky,      ▲
                    výber otázok)           časovače, zvuky, rekord)         │
                                                    ▲                        │
                                                    └───── volania z UI ─────┘
UMillionaireSettings (Project Settings > Game > Milionár): zvuky, hlasitosť hudby, oneskorenia
```

### C++ triedy (`Source/Zadanie3/`)
| Trieda | Typ | Zodpovednosť |
|---|---|---|
| `FMillionaireQuestion` | USTRUCT | Jedna otázka (id, obťažnosť, kategória, text, 4 odpovede, index správnej) |
| `EMillionairePhase`, `EMillionaireOutcome` | UENUM | Fáza hry (čaká na odpoveď, odpoveď zamknutá, odhalená, koniec) a výsledok (výhra, prehra, odstúpenie) |
| `UQuestionDatabase` | UObject | Načítanie a validácia JSON, výber náhodnej nepoužitej otázky podľa obťažnosti |
| `UMillionaireGameSubsystem` | UGameInstanceSubsystem | Celý stav hry, rebríček, istoty, žolíky, časovanie odhalenia, prehrávanie zvukov, najlepšia výhra |
| `UMillionaireSettings` | UDeveloperSettings | Zvukové sloty, hlasitosť hudby a oneskorenia, nastaviteľné v Project Settings bez úpravy kódu |
| `UMillionaireSaveGame` | USaveGame | Uloženie najlepšej výhry (`Saved/SaveGames/Millionaire.sav`) |

### Komunikácia s UI
- **Funkcie** (BlueprintCallable / BlueprintPure): `StartNewGame`, `SubmitAnswer`, `WalkAway`, `UseFiftyFifty`, `UseAudience`, `UsePhoneFriend`, `GetPrizeForLevel`, `IsSafeLevel`, `GetGuaranteedPrize`, `GetBestPrize` a ďalšie.
- **Udalosti** (delegáty): `OnQuestionChanged`, `OnAnswerLocked`, `OnAnswerRevealed`, `OnGameOver`.

Priebeh odpovede je stavový automat v subsystéme: po `SubmitAnswer` sa spustí časovač odhalenia (2 s), potom časovač pokračovania (2 s). Počas týchto fáz subsystém ignoruje ďalšie kliknutia, takže hru nemožno „rozbiť“ rýchlym klikaním.

### UMG widgety (`Content/UI/`)
| Widget | Obsah |
|---|---|
| `WBP_MainMenu` | Nadpis, Hrať / Pravidlá / Koniec, najlepšia výhra, chybová hláška pri chybe otázok |
| `WBP_Rules` | Pravidlá a žolíky |
| `WBP_Game` | Otázka, odpovede A–D, rebríček, žolíky, Odstúpiť |
| `WBP_AudienceChart` | Graf hlasovania publika |
| `WBP_PhoneFriend` | Okno s vetou priateľa |
| `WBP_Result` | Výsledok, suma, „Nový rekord!“, Hrať znova / Menu |

Pozadie je vlastný materiál `M_UI_Background` (tmavomodrý radiálny prechod). Hru spúšťa mapa `L_Millionaire` s `BP_MillionaireGameMode`, ktorý zobrazí menu, prepne vstup len na UI a zobrazí kurzor.

---

## 4. Formát otázok (bonus)

Otázky sú v súbore `Content/Data/Questions.json` (UTF-8) a načítavajú sa **za behu** pri štarte hry. Databázu teda možno meniť bez rebuildu – aj v zabalenej hre, kde súbor leží ako obyčajný súbor v `Zadanie3/Content/Data/Questions.json` vedľa spustiteľného súboru.

```json
{
  "questions": [
    { "id": 3, "difficulty": 1, "category": "Príroda",
      "question": "Ktoré zviera mňauká?",
      "answers": ["Pes", "Krava", "Mačka", "Koza"],
      "correct": 2 }
  ]
}
```

| Pole | Pravidlo |
|---|---|
| `id` | povinné, jedinečné číslo |
| `difficulty` | 1–15 (úroveň v rebríčku) |
| `category` | nepovinné |
| `question` | neprázdny text |
| `answers` | presne 4 neprázdne odpovede (A, B, C, D) |
| `correct` | 0–3 (0 = A … 3 = D) |

**Validácia:** každý neplatný záznam (zlý počet odpovedí, `correct` mimo 0–3, `difficulty` mimo 1–15, prázdny text, duplicitné `id`) sa preskočí a do logu sa zapíše varovanie s dôvodom. Ak súbor chýba alebo je poškodený, hra nespadne – hlavné menu zobrazí slovenskú chybovú hlášku a tlačidlo Hrať sa zablokuje.

**Výber otázky:** úroveň N vyberie náhodnú otázku s obťažnosťou N; ak žiadna nie je, použije sa najbližšia nižšia obťažnosť. V jednej hre sa otázka nikdy neopakuje.

**Databáza:** 45 otázok, 3 na každú z 15 úrovní, kategórie všeobecné vedomosti, príroda, geografia, veda, matematika, literatúra, história, umenie a hudba.

---

## 5. Čo som urobil nad rámec tutoriálov

- **Herná logika v C++** namiesto Blueprintov – vlastný C++ modul doplnený do pôvodne Blueprint-only projektu, `GameInstanceSubsystem` ako centrálny „herný manažér“ a komunikácia s UI cez delegáty.
- **Načítanie otázok z JSON za behu s validáciou** (bonus) – vrátane zrozumiteľných chybových hlášok namiesto pádu hry.
- **Pravdepodobnostné žolíky** – presnosť publika a priateľa klesá s obťažnosťou, percentá publika vždy dávajú súčet presne 100 % (metóda najväčšieho zvyšku), veta priateľa vyjadruje jeho istotu.
- **Stavový automat s časovačmi** pre napätie pri odhaľovaní odpovede a ochrana pred viacnásobným klikaním.
- **Vlastné nastavenia v Project Settings** (`UDeveloperSettings`) – zvuky, hlasitosť hudby a oneskorenia sa menia bez zásahu do kódu.
- **Ukladanie najlepšej výhry** (`USaveGame`) a „Nový rekord!“ na obrazovke výsledku.
- **Vizuálne stavy** – farebné odpovede (oranžová / zelená / červená), zvýraznený rebríček, označenie vyčerpaných žolíkov.
- **Agentický vývoj** – UI widgety, materiál a Blueprint grafy vznikli cez Unreal MCP (Model Context Protocol), ktorým AI agent ovládal Unreal Editor. Projekt bol vedený v gite (GitHub) a dokumentovaný priebežne vo wiki (`Docs/wiki/`).

---

## 6. Zdroje

| Zdroj | Použité na | Licencia / odkaz |
|---|---|---|
| Unreal Engine 5.8.4 (Epic Games) | Herný engine, šablóna projektu | Unreal Engine EULA |
| Písmo Roboto (súčasť enginu) | Všetky texty UI | Apache 2.0, dodané s Unreal Engine |
| Formát súťaže „Who Wants to Be a Millionaire“ | Inšpirácia pravidiel (rebríček, istoty, žolíky) | Iba herný koncept, žiadne prevzaté grafické ani zvukové prvky |
| „Epic Games“ – Ahjay Stelino (Mixkit) | Hudba v pozadí | https://mixkit.co/free-stock-music/tag/games/ – Mixkit Stock Music Free License (https://mixkit.co/license/#musicFree) |
| „Small group moderate applause“ (Mixkit) | Potlesk pri správnej odpovedi | https://mixkit.co/free-sound-effects/applause/ – Mixkit Sound Effects Free License (https://mixkit.co/license/#sfxFree) |
| „Crowd Shocked Reaction“ – Universfield (Pixabay) | Reakcia publika pri nesprávnej odpovedi | https://pixabay.com/sound-effects/people-crowd-shocked-reaction-352766/ – Pixabay Content License (https://pixabay.com/service/license-summary/) |
| Claude Code (Anthropic), Unreal MCP | Vývoj s pomocou AI agenta – pozri kapitolu 7 | https://claude.com/claude-code |

Otázky v `Questions.json` sú vlastné (vytvorené pri vývoji s pomocou AI a skontrolované), nie sú prevzaté z existujúcej databázy. Pôvodné zvukové súbory sú uložené v priečinku `Audio_src/`.

---

## 7. Deklarácia využitia AI

Tento projekt bol mojím **prvým projektom vyvíjaným agentickým spôsobom**. Jeho cieľom bolo okrem samotnej hry aj **zoznámiť sa s agentickým vývojom** – teda so spôsobom práce, pri ktorom AI agent nielen radí, ale sám píše kód, spúšťa build, ovláda editor a vedie dokumentáciu, zatiaľ čo vývojár zadáva ciele, robí rozhodnutia, kontroluje výsledky a testuje.

### Použité nástroje
- **Claude Code** (Anthropic, model Claude Opus 5.5) – AI agent v aplikácii Claude (desktop), pracujúci priamo v priečinku projektu.
- **Unreal MCP** (plugin „Model Context Protocol“ + „All Toolsets“ v Unreal Engine 5.8) – cez neho agent vytváral a upravoval widgety, materiál, Blueprint grafy a nastavenia projektu a spúšťal hru v editore na testovanie.

### Ako prebiehala práca
Projekt bol rozdelený na fázy (príprava a wiki → C++ jadro → UI → zvuky a vylepšenia → dokumentácia). Na začiatku som pripravil zadanie pre agenta (`START_PROMPT.md`) a pravidlá práce v projekte (`CLAUDE.md`) – napr. jazyk, rozdelenie C++ / editor, pravidlá pre build a git, povinnosť viesť wiki a evidovať zdroje. Po každej fáze agent zhrnul zmeny a povedal, čo mám skontrolovať, a ďalej pokračoval až po mojom súhlase.

### Čo urobila AI
- Návrh architektúry a napísanie celého C++ kódu (databáza otázok, herný subsystém, žolíky, nastavenia, ukladanie rekordu), build a oprava chýb.
- 45 otázok v slovenčine v súbore `Questions.json`.
- Vytvorenie všetkých UMG widgetov, materiálu pozadia, GameMode a Blueprint grafov cez Unreal MCP a ich testovanie v editore.
- Návrh zdrojov zvukov, overenie názvov, autorov a odkazov, priradenie zvukov a nastavenie balenia.
- Vedenie gitu (commity, push na GitHub), wiki v `Docs/wiki/` a tento dokument.
- Návrhy vylepšení (najlepšia výhra, potvrdenie odstúpenia, klávesové skratky, animácie).

### Čo som urobil ja
- Zadanie projektu, špecifikácia hry a pravidlá pre agenta (`START_PROMPT.md`, `CLAUDE.md`).
- Rozhodnutia počas vývoja: pridanie C++ modulu, čo sledovať v gite, logika UI v Blueprintoch (nie v C++ triedach widgetov), výber vylepšení (zvuky, označenie vyčerpaných žolíkov, najlepšia výhra).
- Nastavenie prostredia: GitHub repozitár a prihlásenie, zapnutie pluginov, spustenie MCP servera, vytvorenie mapy `L_Millionaire`, zatváranie a otváranie editora pri buildoch.
- Výber a stiahnutie zvukov a ich import do projektu.
- Testovanie hry, kontrola výsledkov a dokumentácie, hlásenie chýb (napr. problém s otvorením projektu, chýbajúce zvuky, vzhľad použitých žolíkov).

### Čo som sa naučil
- Ako zadávať prácu AI agentovi – jasná špecifikácia, rozdelenie na fázy a kontrolné body sú dôležitejšie než jednotlivé príkazy.
- Že agent potrebuje pravidlá a „pamäť“ projektu (`CLAUDE.md`, wiki), inak by v dlhšom projekte strácal kontext.
- Ako sa Unreal Engine dá ovládať cez MCP a kde má tento prístup limity (napr. import súborov alebo vytvorenie mapy bolo treba urobiť ručne, zmeny C++ hlavičiek vyžadujú zatvorený editor).
- Že výstupy AI treba kontrolovať a testovať – počas vývoja sa našli a opravili chyby v rozložení UI aj v nastaveniach projektu.

Za odovzdaný projekt, jeho obsah a správnosť zodpovedám ja. Podrobný záznam využitia AI po jednotlivých fázach je v `Docs/wiki/08-sources-and-ai.md`, priebeh vývoja v `Docs/wiki/09-devlog.md`.
