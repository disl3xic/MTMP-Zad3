# Build a spustenie

## Požiadavky
- Unreal Engine 5.8.4 (`C:\Program Files\Epic Games\UE_5.8`)
- Visual Studio 2022 Community s workloadom „Game development with C++“

## Build z príkazového riadku (editor musí byť zatvorený)
```
"C:\Program Files\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat" Zadanie3Editor Win64 Development -Project="C:\Users\zorva\Documents\Unreal Projects\Zadanie3\Zadanie3.uproject" -WaitMutex
```

## Spustenie
Otvoriť `Zadanie3.uproject` (otvorí sa mapa `L_Millionaire`), stlačiť Play. Hra začína hlavným menu.

## Balenie (package)
Nastavené (2026-12-11) v `Config/DefaultGame.ini`:
- Project Settings > Packaging > **„Additional Non-Asset Directories To Copy“**: `Data` – `Questions.json` sa skopíruje ako obyčajný súbor do `<Build>/Zadanie3/Content/Data/`, takže otázky sa dajú meniť aj v zabalenej hre (pôvodne bolo „…to Package“, čo by súbor zabalilo do .pak).
- „Additional Asset Directories to Cook“: `/Game/Audio` (zvuky sú v nastaveniach iba ako soft referencie, bez toho by sa nezabalili).

## Zabalenie z príkazového riadku (použité pri odovzdaní)
```
"C:\Program Files\Epic Games\UE_5.8\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun -project="<cesta>\Zadanie3.uproject" -noP4 -platform=Win64 -clientconfig=Shipping -build -cook -map=/Game/Maps/L_Millionaire -stage -pak -compressed -prereqs -archive -archivedirectory="<cesta>\Odovzdanie\Build" -nocompileeditor
```
- `-map` – cookne sa iba herná mapa (nie mapy šablóny).
- `-nocompileeditor` – dá sa spustiť aj pri otvorenom editore.
- Výsledok: `Odovzdanie/Build/Windows/Zadanie3.exe`, otázky v `Windows/Zadanie3/Content/Data/Questions.json` (dajú sa meniť).

## Prvé otvorenie po pridaní C++
Po pridaní modulu `Zadanie3` treba projekt najprv zbuildovať príkazom vyššie (alebo potvrdiť rebuild pri otvorení `.uproject`). Build trvá cca 2 minúty prvýkrát, potom sekundy.

> Pozor v Git Bash: cesta k `Build.bat` obsahuje medzeru – spúšťať cez PowerShell (`& "C:\Program Files\...\Build.bat" ...`).

## Nastavenia hry
Project Settings > Game > **Milionár**: zvuky (MenuMusic = QuestionMusic = `S_Music_EpicGames`, CorrectSound = `S_Correct_Applause`, WrongSound = `S_Wrong_CrowdShocked`, ostatné prázdne), `MusicVolume` 0,4 a oneskorenia (`RevealDelay`, `NextQuestionDelay`, predvolene 2 s).
