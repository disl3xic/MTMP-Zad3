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
JSON musí byť v Project Settings > Packaging > „Additional Non-Asset Directories to Package“ ako `Data`.

## Prvé otvorenie po pridaní C++
Po pridaní modulu `Zadanie3` treba projekt najprv zbuildovať príkazom vyššie (alebo potvrdiť rebuild pri otvorení `.uproject`). Build trvá cca 2 minúty prvýkrát, potom sekundy.

> Pozor v Git Bash: cesta k `Build.bat` obsahuje medzeru – spúšťať cez PowerShell (`& "C:\Program Files\...\Build.bat" ...`).

## Nastavenia hry
Project Settings > Game > **Milionár**: zvuky a oneskorenia (`RevealDelay`, `NextQuestionDelay`, predvolene 2 s).
