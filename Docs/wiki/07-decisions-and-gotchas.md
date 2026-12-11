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

## Fáza 2 – UI cez Unreal MCP
### Rozhodnutia
- **Možnosť B:** logika UI je v Blueprint grafoch widgetov (písaných cez MCP DSL), nie v C++ základných triedach widgetov – nebolo treba meniť hlavičky ani rebuildovať.
- **Vlastná prázdna mapa `L_Millionaire`** s `BP_MillionaireGameMode` (bez pawnu) namiesto mapy šablóny. Mapu vytvoril študent ručne (File > New Level > Empty).
- **„Odstúpiť“ je vľavo dole**, nie vpravo hore – v užšom okne prekrývalo tlačidlo „Telefón“ a klik spustil odstúpenie.

### Úskalia (MCP a Blueprint DSL)
- Kopírovanie `/Engine/Maps/Entry` nejde uložiť („Illegal reference to private object … Model“) – novú mapu treba vytvoriť v editore.
- Text widgetu treba najprv označiť ako premennú (`ToggleWidgetAsVariable`), v DSL sa naň odkazuje `(Variables|WBP_X|GetNazov)`.
- Udalosti tlačidiel: najprv `BindToEventProperty`, potom v DSL `(event OnClicked(BtnX) ...)`.
- **Naviazanie delegáta subsystému** priamo v DSL vytvorí prázdnu custom udalosť. Funkčný postup: `create_node` „Assign <Delegát>“ (vytvorí udalosť so správnou signatúrou) → zmazať Assign uzol → v DSL `Bind Event to <Delegát>` → `connect_pins` výstup `OutputDelegate` udalosti na vstup `Delegate`. Kým nie je pin prepojený, kompilácia hlási „Event Dispatcher pin is not connected“.
- Za `switch` v DSL nesmie nasledovať ďalší príkaz („Unreachable code after branch“) – príkazy dať pred switch.
- Pri nejednoznačných pinoch (`SetShowMouseCursor`) použiť pomenované piny `:self pc :bShowMouseCursor true`.
- `Set Input Mode UI Only` s widgetom, ktorý nie je fokusovateľný (UserWidget), hlási chybu – widget na fokus sa nezadáva.
- Slot tlačidla odpovede musí mať `HAlign_Fill`, inak sa text zalamuje príliš skoro.
- `RoundedBox` štetec kreslí obrys aj pri šírke 0, ak má farba obrysu alfa 1 – pre riadky rebríčka je alfa obrysu 0.
- ObjectTools `set_properties` prijíma `values` ako JSON reťazec; sloty widgetov sú objekty `...:WidgetTree.<Rodič>.CanvasPanelSlot_N` (cestu vráti `GetWidgets`), nie `<Widget>.Slot`.
- SlateInspector `Click` v PIE tlačidlo iba zameria, aktivuje ho až `PressKey Enter`.
- Po zmene `Content/Data/Questions.json` sa editor môže pýtať na import – zvoliť „Don't Import“ (JSON nie je asset).
- **„Convert Project“ pri otváraní / verzia „?“:** `EngineAssociation` v `Zadanie3.uproject` bol GUID neregistrovaného zdrojového buildu enginu. Opravené na `"5.8"` (identifikátor enginu nainštalovaného cez Epic Launcher).

## Fáza 3 – zvuky a vylepšenia
- **Rozhodnutia študenta:** zvuky z Mixkit/Pixabay (stiahne študent), z navrhnutých vylepšení iba **najlepšia výhra** (SaveGame). Animácie, potvrdenie odstúpenia a klávesové skratky zatiaľ nie.
- **Jedna hudba pre menu aj hru:** `PlayMusic` nereštartuje rovnaký zvuk, ktorý už hrá.
- **Hlasitosť hudby 0,4** (`MusicVolume`), aby bol potlesk a vzdych počuť.
- **Vyčerpaný žolík = červené „X“ + priehľadný text**, nie iba zakázané tlačidlo – zakázaný štýl vyzerá skoro rovnako a žolíky sú zakázané aj počas odhaľovania odpovede.
- Mixkit nemá zvuk „vzdych“ – odporúčané hľadať na Pixabay („crowd aww“).
- V DSL `if` (vetvenie) za ktorým nasledujú ďalšie príkazy sa nedá spojiť – namiesto vetvenia `Widget|ToVisibility(Boolean)` a `Math|Conversions|ToFloat(Boolean)`.
- `StartPIE` nejde volať v `execute_tool_script` („PIE ended before warmup“) – volať samostatne.
- MCP nemá nástroj na import súborov – zvuky importoval študent pretiahnutím do Content Drawer. MP3 aj WAV sa v UE 5.8 importujú ako `SoundWave`.
- `AssetTools.create_folder` vytvoril priečinok `NewFolder` namiesto zadaného názvu – premenovaný cez `AssetTools.move`.
- Zvuky sa nastavujú cez ConfigSettingsToolset (Project / Game / sekcia `Millionaire`), zapisujú sa do `Config/DefaultGame.ini`.
- **Cook zlyhal (ExitCode 25):** „Asset Manager settings do not include an entry for assets of type GameFeatureData“ – plugin GameFeatures (zapnutý s nástrojmi MCP) vyžaduje v Project Settings > Asset Manager typ `GameFeatureData` (`/Script/GameFeatures.GameFeatureData`, adresár `/Game/Unused`, AlwaysCook). Doplnené do `Config/DefaultGame.ini`.
- Pri prvom balení Windows Firewall zobrazí výzvu pre UnrealPak – sieť nie je potrebná, stačí „Cancel“.
