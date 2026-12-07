# Prehľad

**Milionár** je 2D vedomostná hra na motívy televíznej súťaže „Who Wants to Be a Millionaire“, vytvorená v **Unreal Engine 5.8.4** (projekt `Zadanie3`) ako zadanie č. 3, variant 2 z predmetu MTMP.

Hráč odpovedá na 15 otázok so stúpajúcou obťažnosťou. Každá otázka má 4 možnosti (A–D), práve jedna je správna. Za správne odpovede postupuje po výherných stupňoch až k 1 000 000 €. K dispozícii má tri žolíky: 50:50, Publikum a Telefón.

## Mapovanie na požiadavky zadania

| Požiadavka | Riešenie |
|---|---|
| Vedomostná hra typu Milionár | 15 úrovní, výherný rebríček, istoty, 4 odpovede, žolíky |
| 2D používateľské rozhranie | Celé UI v UMG (`Content/UI/WBP_*`) |
| Hra v slovenčine | Všetky texty v hre sú po slovensky |
| Herná logika | C++ (`UMillionaireGameSubsystem`, `UQuestionDatabase`) |
| **Bonus:** otázky z externého súboru | `Content/Data/Questions.json`, načítané za behu, s validáciou; dá sa meniť bez rebuildu |
| Zvuky | Prípojné body (`USoundBase`) pre hudbu a efekty; hra funguje aj bez nich |

## Technológie
- Unreal Engine 5.8.4, C++ modul `Zadanie3`, UMG widgety
- Moduly `Json` a `JsonUtilities` na čítanie otázok
- Unreal MCP (editor) na tvorbu widgetov pomocou AI asistenta
