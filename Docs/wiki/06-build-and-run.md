# Build a spustenie

## Požiadavky
- Unreal Engine 5.8.4 (`C:\Program Files\Epic Games\UE_5.8`)
- Visual Studio 2022 Community s workloadom „Game development with C++“

## Build z príkazového riadku (editor musí byť zatvorený)
```
"C:\Program Files\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat" Zadanie3Editor Win64 Development -Project="C:\Users\zorva\Documents\Unreal Projects\Zadanie3\Zadanie3.uproject" -WaitMutex
```

## Spustenie
Otvoriť `Zadanie3.uproject`, stlačiť Play.

## Balenie (package)
> Doplní sa vo fáze 4. JSON musí byť v Project Settings > Packaging > „Additional Non-Asset Directories to Package“ ako `Data`.
