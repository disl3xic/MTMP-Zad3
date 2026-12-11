# Prezentácia

Body na prezentáciu projektu (cca 5 minút).

1. **Téma** – Milionár, 2D vedomostná hra v UE 5.8.4, 15 otázok, rebríček do 1 000 000 €, istoty 1 000 € a 32 000 €.
2. **Ukážka hry** – menu (najlepšia výhra) → pravidlá → hra: konečná odpoveď (oranžová) → odhalenie (zelená/červená, zvuky) → žolíky 50:50, Publikum (graf), Telefón (veta s mierou istoty) → červené X na použitom žolíku → odstúpenie → výsledok („Nový rekord!“).
3. **Architektúra** – logika v C++ (`UMillionaireGameSubsystem`, `UQuestionDatabase`), UI v UMG, komunikácia cez delegáty; náhoda a pravidlá iba v C++.
4. **Bonus** – `Questions.json` načítaný za behu, validácia so správami v logu, chyba → slovenská hláška v menu. Ukážka: zmeniť otázku v JSON a spustiť hru znova bez rebuildu.
5. **Nad rámec** – pravdepodobnostné žolíky závislé od obťažnosti, stavový automat s časovačmi, nastavenia v Project Settings, SaveGame rekord.
6. **Agentický vývoj** – prvý projekt s AI agentom (Claude Code + Unreal MCP): zadanie a pravidlá (`START_PROMPT.md`, `CLAUDE.md`), fázy s kontrolou, agent ovládal editor cez MCP, wiki ako pamäť projektu, git. Čo fungovalo a kde boli limity (import súborov, mapa, build pri zmene hlavičiek).
7. **Zdroje a AI** – zvuky Mixkit/Pixabay (licencie), deklarácia AI v sprievodnom dokumente.
