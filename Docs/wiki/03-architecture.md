# Architektúra

> Doplní sa vo fáze 1 (C++ jadro).

## Plán
- `FMillionaireQuestion` (USTRUCT, BlueprintType) – jedna otázka.
- `UQuestionDatabase` – načítanie a validácia JSON, výber otázky podľa obťažnosti bez opakovania.
- `UMillionaireGameSubsystem` (UGameInstanceSubsystem) – stav hry, pravidlá, žolíky, rebríček, delegáty pre UI.
- UI (UMG) volá iba funkcie subsystému a počúva jeho delegáty; všetka náhoda a pravidlá sú v C++.
