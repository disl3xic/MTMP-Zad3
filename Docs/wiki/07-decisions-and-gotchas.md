# Rozhodnutia a úskalia

## Rozhodnutia
- **Git:** `Content/DemoTemplate/` a `Content/Developers/` sú v `.gitignore`. Ostatný obsah šablóny (`Characters`, `FirstPerson`, `LevelPrototyping`) sa sleduje (rozhodnutie študenta). Najväčší súbor má 21 MB, Git LFS nie je potrebný.
- **Logika v C++, UI v UMG:** Blueprinty iba prepájajú UI so subsystémom.
- **Časovanie odhalenia odpovede je v C++** (časovače subsystému), nie v Blueprinte – UI iba reaguje na udalosti `OnAnswerLocked` → `OnAnswerRevealed` → `OnQuestionChanged` / `OnGameOver`.
- **Doplnená udalosť `OnAnswerLocked`** (nad rámec zadania), aby UI vedelo zafarbiť konečnú odpoveď na oranžovo.
- **`OnGameOver` má tretí parameter `Outcome`**, aby výsledková obrazovka rozlíšila výhru, prehru a odstúpenie.
- **Zvuky v `UMillionaireSettings` (Project Settings)** namiesto vlastností widgetov – dajú sa nastaviť bez Blueprintu a hlavičky sa už vo fáze 3 nemusia meniť. Sú to `TSoftObjectPtr`, prázdne = ticho.
- **Výber otázky:** ak niet otázky pre úroveň ani nižšie, berie sa vyššia obťažnosť, aby sa hra nezasekla.
- **Telefón:** priateľ povie správnu odpoveď s pravdepodobnosťou 95 % → 45 % (zadanie neurčuje čísla).

## Úskalia
- Projekt vznikol ako Blueprint-only šablóna (bez `Source/`) – C++ modul bol doplnený ručne (Target súbory podľa `Templates/TP_Blank`, `BuildSettingsVersion.V7`, `EngineIncludeOrderVersion.Unreal5_8`).
- Live Coding spoľahlivo nezvláda zmeny hlavičiek ani nové `UCLASS`/`USTRUCT`/`UFUNCTION` – pri takých zmenách zatvoriť editor a buildovať z príkazového riadku.
- `FString::Printf` v UE 5.8 vyžaduje formátovací reťazec ako literál (kontrola v čase kompilácie) – pre vety z poľa sa používa `FString::Format` s `{0}`.
- UBT kompiluje MSVC s `/utf-8`, preto môžu byť slovenské texty priamo v `.cpp` (UTF-8).
- Soft referencie na zvuky v konfigurácii sa pri balení nemusia automaticky zabaliť – vo fáze 3 pridať `Content/Audio` do „Additional Asset Directories to Cook“.
- Hudobné zvuky treba v ich nastaveniach označiť ako **Looping**, subsystém ich len spustí.
