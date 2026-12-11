# Architektúra

## Prehľad
Logika hry je v C++ module `Zadanie3` (`Source/Zadanie3/`). UMG widgety iba volajú funkcie subsystému a počúvajú jeho udalosti (delegáty). Všetka náhoda a pravidlá sú v C++.

```
Questions.json ──► UQuestionDatabase ──► UMillionaireGameSubsystem ──► delegáty ──► UMG widgety
                    (načítanie, validácia,   (stav hry, pravidlá,          ▲
                     výber otázok)            žolíky, časovače, zvuky)     │
                                                     ▲                     │
                                                     └──── volania z UI ───┘
UMillionaireSettings (Project Settings > Game > Milionár): zvuky, oneskorenia
```

## Triedy
| Súbor | Trieda | Zodpovednosť |
|---|---|---|
| `MillionaireTypes.h` | `FMillionaireQuestion` (USTRUCT) | Jedna otázka: `Id`, `Difficulty`, `Category`, `Question`, `Answers[4]`, `CorrectIndex` |
| `MillionaireTypes.h` | `EMillionairePhase` (UENUM) | Fáza hry: `Idle`, `AwaitingAnswer`, `AnswerLocked`, `Revealed`, `GameOver` |
| `MillionaireTypes.h` | `EMillionaireOutcome` (UENUM) | Výsledok: `None`, `Won`, `Lost`, `WalkedAway` |
| `QuestionDatabase.h/.cpp` | `UQuestionDatabase` (UObject) | Načíta JSON, validuje záznamy, vyberá náhodnú nepoužitú otázku podľa obťažnosti |
| `MillionaireGameSubsystem.h/.cpp` | `UMillionaireGameSubsystem` (UGameInstanceSubsystem) | Celý stav hry, rebríček, istoty, žolíky, časovanie odhalenia, zvuky |
| `MillionaireSettings.h/.cpp` | `UMillionaireSettings` (UDeveloperSettings) | Zvukové sloty (`TSoftObjectPtr<USoundBase>`) a oneskorenia, uložené v `Config/DefaultGame.ini` |
| `Zadanie3.h/.cpp` | modul | Log kategória `LogMillionaire` |

Subsystém sa vytvorí automaticky s GameInstance a pri inicializácii načíta otázky. V Blueprinte sa získa uzlom **Get Game Instance Subsystem** (trieda `MillionaireGameSubsystem`).

## Priebeh hry (stavový automat)
1. `StartNewGame()` → úroveň 1, reset žolíkov, vyberie otázku → `OnQuestionChanged(Level, Question)`, fáza `AwaitingAnswer`, hudba otázky.
2. `SubmitAnswer(i)` → fáza `AnswerLocked`, `OnAnswerLocked(i)` (oranžová), zvuk napätia.
3. Po `RevealDelay` (2 s) → fáza `Revealed`, `OnAnswerRevealed(Selected, Correct, bWasCorrect)` (zelená / červená), zvuk správne / zle.
4. Po `NextQuestionDelay` (2 s):
   - správne a úroveň < 15 → ďalšia úroveň, `OnQuestionChanged`;
   - správne na úrovni 15 → `OnGameOver(true, 1 000 000, Won)`;
   - nesprávne → `OnGameOver(false, GetGuaranteedPrize(), Lost)`.
5. `WalkAway()` (iba vo fáze `AwaitingAnswer`) → `OnGameOver(false, GetCurrentWinnings(), WalkedAway)`.

Časovače bežia na `GameInstance->GetTimerManager()`. Počas fáz `AnswerLocked` a `Revealed` subsystém ignoruje kliknutia (`CanInteract()` = false).

## API pre UI
### Otázky
| Funkcia | Typ | Popis |
|---|---|---|
| `AreQuestionsLoaded()` | Pure | Či sú otázky načítané |
| `GetQuestionsLoadError()` | Pure | Slovenská chybová hláška pre menu (prázdna pri úspechu) |
| `ReloadQuestions()` | Callable | Znova načíta JSON |

### Priebeh hry
| Funkcia | Typ | Popis |
|---|---|---|
| `StartNewGame()` | Callable | Nová hra, vráti `false` ak nie sú otázky |
| `GetCurrentQuestion()` | Pure | Aktuálna otázka |
| `SubmitAnswer(int32)` | Callable | Konečná odpoveď 0–3 (A–D) |
| `WalkAway()` | Callable | Odstúpiť s aktuálnou výhrou |
| `AbortGame()` | Callable | Zruší hru bez výsledku (návrat do menu) |
| `GetPhase()`, `CanInteract()` | Pure | Stav pre zapínanie/vypínanie tlačidiel |
| `GetOutcome()`, `GetFinalPrize()` | Pure | Výsledok poslednej hry |
| `IsAnswerHidden(int32)` | Pure | Odpoveď skrytá žolíkom 50:50 |
| `GetBestPrize()`, `WasNewBestPrize()` | Pure | Najlepšia výhra (uložená v `Saved/SaveGames/Millionaire.sav` cez `UMillionaireSaveGame`) a či ju posledná hra prekonala |

### Rebríček
| Funkcia | Typ | Popis |
|---|---|---|
| `GetCurrentLevel()` | Pure | Aktuálna úroveň 1–15 |
| `GetNumLevels()` | Pure, static | 15 |
| `GetPrizeForLevel(int32)` | Pure, static | Suma pre úroveň |
| `IsSafeLevel(int32)` | Pure, static | Úrovne 5 a 10 |
| `GetGuaranteedPrize()` | Pure | Istá suma pri prehre |
| `GetCurrentWinnings()` | Pure | Suma za už zodpovedané otázky |
| `FormatPrize(int32)` | Pure, static | Text „1 000 000 €“ |

### Žolíky
| Funkcia | Typ | Popis |
|---|---|---|
| `UseFiftyFifty()` | Callable | Vráti indexy 2 skrytých nesprávnych odpovedí |
| `UseAudience()` | Callable | Vráti 4 percentá (A–D), súčet 100, skryté = 0 |
| `UsePhoneFriend()` | Callable | Vráti slovenskú vetu priateľa |
| `IsFiftyFiftyUsed()`, `IsAudienceUsed()`, `IsPhoneFriendUsed()` | Pure | Či bol žolík použitý |

Žolík ide použiť iba raz a iba vo fáze `AwaitingAnswer`; inak vráti prázdny výsledok.

### Zvuk
| Funkcia | Popis |
|---|---|
| `PlayMenuMusic()` | Spustí hudbu menu (volá hlavné menu) |
| `StopMusic()` | Zastaví hudbu |

Ostatné zvuky (hudba otázky, napätie, správne, zle, žolík, výhra) spúšťa subsystém sám. Ak je hudba menu a hry ten istý zvuk, hrá plynulo ďalej (nereštartuje sa); hlasitosť hudby určuje `MusicVolume` (predvolene 0,4). Hudba sa zastaví iba pri výhre milióna (fanfára).

### Udalosti (BlueprintAssignable)
| Delegát | Parametre |
|---|---|
| `OnQuestionChanged` | `Level`, `Question` |
| `OnAnswerLocked` | `SelectedIndex` |
| `OnAnswerRevealed` | `SelectedIndex`, `CorrectIndex`, `bWasCorrect` |
| `OnGameOver` | `bWon`, `Prize`, `Outcome` |

## Algoritmy žolíkov
- **50:50:** zo 3 nesprávnych odpovedí sa náhodne nechá jedna, ostatné dve sa skryjú.
- **Publikum:** „favorit“ je správna odpoveď s pravdepodobnosťou lineárne od 90 % (úroveň 1) po 50 % (úroveň 15), inak náhodná viditeľná nesprávna. Favorit dostane váhu 30–60 + (1 − α)·40, ostatné viditeľné 5–28 (α = 0 na úrovni 1, 1 na úrovni 15). Váhy sa prepočítajú na percentá metódou najväčšieho zvyšku, aby súčet bol presne 100. Skryté odpovede majú 0 %.
- **Telefón:** priateľ povie správnu odpoveď s pravdepodobnosťou od 95 % po 45 %. Istota = (1 − α) ± 0,25, pri nesprávnom tipe −0,2. Podľa istoty sa vyberie veta: istý (> 0,66), stredne istý (> 0,33), neistý.
