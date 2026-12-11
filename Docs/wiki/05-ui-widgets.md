# UI widgety

Všetky widgety sú v `Content/UI/` a vytvorila ich AI cez Unreal MCP (UMG toolset + Blueprint DSL). Grafy Blueprintov iba prepájajú UI s `UMillionaireGameSubsystem` (uzol `Get Millionaire Game Subsystem`), herná logika je v C++.

## Spoločný vzhľad
- Pozadie: materiál `Content/UI/Materials/M_UI_Background` (doména User Interface, radiálny prechod tmavomodrá → takmer čierna).
- Písmo: `/Engine/EngineFonts/Roboto` (súčasť enginu, podporuje slovenskú diakritiku).
- Farby: navy tlačidlá, zlatá (aktuálna úroveň, nadpisy), oranžová (zamknutá odpoveď), zelená (správna), červená (nesprávna).
- Tlačidlá a panely: `RoundedBox` štetec so zaoblením.

## Spustenie a tok obrazoviek
- Mapa `Content/Maps/L_Millionaire` (prázdna) je nastavená ako Editor Startup Map aj Game Default Map.
- World Settings mapy → GameMode `Content/Blueprints/BP_MillionaireGameMode` (rodič `GameModeBase`, bez pawnu).
- `BeginPlay` v GameMode: vytvorí `WBP_MainMenu`, pridá do viewportu, `Set Input Mode UI Only`, zobrazí kurzor myši.

```
WBP_MainMenu ──Hrať──► WBP_Game ──OnGameOver──► WBP_Result ──Hrať znova──► WBP_Game
     │  ▲                 │  ├─ Publikum ─► WBP_AudienceChart (popup)        │
  Pravidlá│               │  └─ Telefón ──► WBP_PhoneFriend  (popup)          └─Menu─► WBP_MainMenu
     ▼  │
  WBP_Rules ──Späť──┘
```
Prechod = `Create Widget` novej obrazovky + `Add to Viewport` + `Remove from Parent` starej.

## Widgety

### `WBP_MainMenu`
- Prvky: `Background`, `TxtTitle` „MILIONÁR“, `TxtSubtitle`, `MenuBox` (`BtnPlay` „Hrať“, `BtnRules` „Pravidlá“, `BtnQuit` „Koniec“), `TxtBest` „Najlepšia výhra: X €“ (zlatý), `TxtError` (skrytý), `TxtFooter`.
- `Construct`: `PlayMenuMusic`, `TxtBest` = `GetBestPrize`; ak `AreQuestionsLoaded` = false → `TxtError` = `GetQuestionsLoadError`, zobrazí sa a `BtnPlay` sa zakáže.
- Hrať → `WBP_Game`, Pravidlá → `WBP_Rules`, Koniec → `Quit Game`.

### `WBP_Rules`
- `TxtTitle`, panel `RulesPanel` s textom `TxtRules` (pravidlá, istoty, žolíky, odstúpenie), `BtnBack` „Späť“ → `WBP_MainMenu`.

### `WBP_Game`
- Prvky:
  - `LadderPanel` vpravo: `LadderBox` s riadkami `Row15`…`Row1` (Border + `TxtRowN` „N  suma“). Istoty (5, 10) a milión sú biele, ostatné oranžové.
  - `LifelineBar` vľavo hore: `Btn5050`, `BtnAudience`, `BtnPhone`. V každom je `Overlay` s textom (`Txt5050`…) a červeným „X“ (`X5050`, `XAudience`, `XPhone`, predvolene skryté).
  - `BtnWalkAway` „Odstúpiť“ vľavo dole.
  - `TxtLevelInfo` „Otázka N z 15 • hrá sa o X €“.
  - `QuestionPanel` s `TxtQuestion`.
  - `AnswerGrid` (UniformGridPanel 2 × 2): `BtnA`–`BtnD`, v každom `AnsBoxX` s `LetterX` („A:“) a `TxtX`.
- Graf:
  - `Construct`: naviaže 4 udalosti subsystému, potom `StartNewGame`. Ak zlyhá → odviaže a vráti sa do menu.
  - `OnQuestionChanged`: nastaví texty otázky a odpovedí, info o úrovni, povolí nepoužité žolíky a Odstúpiť, zvýrazní aktuálny riadok rebríčka (zlatý podklad, tmavý text), odpovede vráti na navy a viditeľné.
  - `OnAnswerLocked`: zakáže žolíky a Odstúpiť, odpovede prestanú prijímať klik, vybraná je oranžová.
  - `OnAnswerRevealed`: správna zelená, zle zvolená červená.
  - `OnGameOver`: odviaže udalosti, otvorí `WBP_Result`.
  - `BtnA`–`BtnD` → `SubmitAnswer(0–3)`.
  - `Btn5050` → `UseFiftyFifty`, vrátené indexy odpovedí sa skryjú.
  - **Vyčerpaný žolík:** po použití sa zobrazí červené „X“ a text žolíka má priehľadnosť 0,35 (tlačidlo je zakázané). Platí až do konca hry.
  - `BtnAudience` / `BtnPhone` → ak `CanInteract` a žolík nie je použitý: zakáže tlačidlo a otvorí popup (Z-order 10).
  - `BtnWalkAway` → `WalkAway`.

### `WBP_AudienceChart`
- `Dim` (stmavenie), `Panel` s nadpisom „Hlasovanie publika“, 4 stĺpce `ColA`–`ColD` (`TxtPctX` „N %“, `BarX` – ProgressBar zdola nahor, zlatý, `TxtLetterX`), `BtnClose` „Zavrieť“.
- `Construct`: `UseAudience` → percentá do stĺpcov (`SetPercent(value / 100)`).

### `WBP_PhoneFriend`
- `Dim`, `Panel`, nadpis „Telefonát priateľovi“, `TxtMessage` (kurzíva, zalamovanie), `BtnClose`.
- `Construct`: `TxtMessage` = `UsePhoneFriend`.

### `WBP_Result`
- `TxtResultTitle`, `TxtPrize` „Vaša výhra: X €“, `TxtRecord` „Nový rekord!“ (zobrazí sa podľa `WasNewBestPrize`), `BtnAgain` „Hrať znova“, `BtnMenu` „Menu“.
- `Construct`: podľa `GetOutcome` – „Gratulujeme! Vyhrali ste milión!“ / „Nesprávna odpoveď. Koniec hry.“ / „Odstúpili ste z hry.“

## Overené v PIE (2026-12-07)
Menu → Hrať → otázka 1, správna odpoveď → otázka 2; 50:50 skryje 2 odpovede; Publikum ukáže graf (súčet 100 %, odstránené odpovede 0 %); Telefón ukáže vetu priateľa; Odstúpiť → výsledok s výhrou podľa úrovne; Hrať znova začne novú hru.
