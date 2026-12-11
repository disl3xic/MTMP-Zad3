# Pravidlá a rozsah

## Obrazovky (všetko UMG, 2D, slovenský text)
- **Hlavné menu:** nadpis „Milionár“, tlačidlá „Hrať“, „Pravidlá“, „Koniec“. Ak sa nepodarí načítať otázky, zobrazí sa tu chybová hláška.
- **Pravidlá:** krátky popis pravidiel a žolíkov, tlačidlo späť.
- **Herná obrazovka:**
  - text otázky v strede;
  - 4 tlačidlá odpovedí A, B, C, D v mriežke 2×2;
  - výherný rebríček vpravo – aktuálna úroveň zvýraznená (zlatá), istoty inou farbou;
  - 3 žolíky: 50:50, Publikum, Telefón;
  - tlačidlo „Odstúpiť“ (odchod s aktuálnou výhrou).
- **Výsledok:** výhra alebo prehra, vyhraná suma, tlačidlá „Hrať znova“ a „Menu“.

## Výherný rebríček (15 úrovní, €)
100, 200, 300, 500, **1 000**, 2 000, 4 000, 8 000, 16 000, **32 000**, 64 000, 125 000, 250 000, 500 000, 1 000 000

**Istoty:** 1 000 € a 32 000 €. Pri nesprávnej odpovedi hráč klesne na poslednú dosiahnutú istotu, inak 0 €.

## Výber otázok
- Úroveň N vyberie náhodnú otázku s obťažnosťou N.
- Ak pre danú úroveň otázka neexistuje, zoberie sa z najbližšej nižšej obťažnosti.
- Otázka sa v rámci jednej hry nikdy neopakuje.

## Priebeh odpovede
1. Hráč klikne na odpoveď – zvýrazní sa oranžovo („konečná odpoveď“).
2. Po cca 2 s napätia sa správna odpoveď zafarbí na zeleno; ak hráč odpovedal zle, jeho odpoveď je červená.
3. Po ďalších cca 2 s hra prejde na ďalšiu otázku alebo na obrazovku výsledku.
- Počas odhaľovania sú tlačidlá odpovedí neaktívne.

## Žolíky (každý raz za hru)
- **50:50:** skryje dve náhodné nesprávne odpovede.
- **Publikum:** stĺpcový graf percent pre A–D (súčet 100 %). Správna odpoveď má najvyšší podiel s pravdepodobnosťou, ktorá klesá s úrovňou – od cca 90 % pri ľahkých po cca 50 % pri najťažších. Skryté odpovede (po 50:50) majú 0 %.
- **Telefón:** okno s vetou od „priateľa“. Priateľ uvedie správnu odpoveď s pravdepodobnosťou klesajúcou s úrovňou a veta vyjadruje, ako si je istý.

## Zvuky
Prípojné body: hudba v menu, hudba počas otázky, napätie pri konečnej odpovedi, správna odpoveď, nesprávna odpoveď, použitie žolíka, výhra. Sú to `USoundBase` vlastnosti, ktoré môžu zostať prázdne – hra potom beží potichu. Zvukové súbory dodá študent.

## Otázky (bonus)
- Načítané za behu z `Content/Data/Questions.json` – databázu možno meniť bez rebuildu.
- Validácia: presne 4 odpovede, `correct` 0–3, `difficulty` 1–15; neplatné záznamy sa preskočia s varovaním v logu.
- Chýbajúci alebo poškodený súbor → slovenská chybová hláška v menu, hra nespadne.
- Minimálne 45 otázok (3 na každú úroveň).

## Mimo rozsahu
- Multiplayer, online rebríčky (lokálne sa ukladá iba najlepšia výhra – doplnené vo fáze 3 na želanie študenta)
- Časový limit na odpoveď
- Hlasový moderátor, 3D scéna, animované postavy
- Ďalšie žolíky (napr. výmena otázky)
- Editor otázok v hre
- Lokalizácia do iných jazykov
- Podpora gamepadu / mobilu (ovládanie je myšou)
