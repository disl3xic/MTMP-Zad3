Build a complete "Milionár" (Who Wants to Be a Millionaire) quiz game in this Unreal Engine 5.8.4 project. First read CLAUDE.md in the project root and follow it throughout.

Work in the phases below.
- At the end of each phase:
  - update the wiki;
  - commit to git;
  - give me a short summary;
  - tell me exactly what to check or do in the editor.
- Then STOP and wait for my "ok" before starting the next phase.
- If something blocks you (MCP not connected, build error you can't fix), say so clearly instead of working around it silently.

## Game spec

**Screens** (all UI is UMG, 2D, Slovak text):
- **Main menu:** title "Milionár", buttons "Hrať", "Pravidlá", "Koniec".
- **Rules screen:** short Slovak description of the rules and the lifelines, with a back button.
- **Game screen:**
  - question text in the center;
  - 4 answer buttons labeled A, B, C, D in a 2x2 grid;
  - prize ladder on the right side, current level highlighted, safe levels in a different color;
  - 3 lifeline buttons: 50:50, Publikum, Telefón;
  - an "Odstúpiť" button (walk away with the current winnings).
- **Result screen:** won or lost, amount won, "Hrať znova" and "Menu" buttons.

**Rules:**
- **Prize ladder:** 15 levels in €: 100, 200, 300, 500, 1 000, 2 000, 4 000, 8 000, 16 000, 32 000, 64 000, 125 000, 250 000, 500 000, 1 000 000.
- **Safe levels:** 1 000 € and 32 000 €. A wrong answer drops you to the last safe level you reached, or 0 €.
- **Question selection:** level N draws a random question of difficulty N from the JSON. If none exists for that level, take one from the nearest lower difficulty. Never repeat a question within one game.
- **Answer flow:**
  1. The player clicks an answer, which highlights orange (the "final answer").
  2. After about 2 s of suspense, the correct answer turns green. If the player was wrong, their answer turns red.
  3. After about 2 s, the game moves to the next question or the result screen.
  - Answer buttons are disabled during the reveal.
- **Lifelines** (each usable once per game):
  - **50:50:** hides two random wrong answers.
  - **Publikum:** shows a bar chart of percentages for A–D that adds up to 100. The correct answer gets the highest share with a probability that decreases with level, from about 90% on easy questions to about 50% on the hardest. Hidden answers (after 50:50) get 0%.
  - **Telefón:** a popup with a Slovak sentence from a "friend". The friend names the correct answer with a probability that decreases with level, and the sentence states how confident they are.
- **Sounds:** hook points for menu music, question background music, final-answer tension, correct, wrong, lifeline used and win.
  - Use `USoundBase` properties that can be left empty. The game must work silently if they're not assigned.
  - I will add the actual sound files myself.

**Questions** (this is the bonus task):
- Loaded at runtime from `Content/Data/Questions.json`, so the question database can be changed without rebuilding.
- **Format:**
  ```json
  { "questions": [ { "id": 1, "difficulty": 1, "category": "Veda", "question": "…?", "answers": ["…","…","…","…"], "correct": 0 } ] }
  ```
- **Validation:** check that there are exactly 4 answers, `correct` is between 0 and 3, and `difficulty` is between 1 and 15. Log a clear warning for every invalid entry and skip it.
- If the file is missing or broken, show a Slovak error message in the menu instead of crashing.

## Phases

### Phase 0 – Setup and wiki
1. Inspect the project: name, module, .uproject, Build.cs, and whether git exists (if not, run `git init` with a proper Unreal `.gitignore`).
2. Check that the Unreal MCP tools are available. If they aren't, give me the exact setup steps from CLAUDE.md and wait.
3. Create the wiki in `Docs/wiki/` (in Slovak) with these pages:
   - `00-index.md`: table of contents with a one-line summary per page;
   - `01-overview.md`: what the game is and how it maps to the assignment requirements;
   - `02-rules-and-scope.md`: the spec above, plus a "Mimo rozsahu" (out of scope) list;
   - `03-architecture.md`: C++ classes, responsibilities, data flow and the UI ↔ C++ API (fill in during Phase 1);
   - `04-questions-format.md`: the JSON schema, validation rules and how to add questions;
   - `05-ui-widgets.md`: every widget, what it shows, which C++ functions and events it uses;
   - `06-build-and-run.md`: how to build, run, package, and where the JSON goes in the build;
   - `07-decisions-and-gotchas.md`;
   - `08-sources-and-ai.md`: two tables, "Zdroje" (source, used for, license or link) and "Využitie AI" (date, task, what AI did, what the student did);
   - `09-devlog.md`;
   - `10-presentation.md`: talking points for presenting the project (fill in at the end).

### Phase 1 – C++ core (editor closed)
1. Add `Json` and `JsonUtilities` to Build.cs.
2. Create:
   - `FMillionaireQuestion`: a USTRUCT, BlueprintType.
   - `UQuestionDatabase`: loads and validates the JSON, and picks questions by difficulty without repeats. Use `FJsonObjectConverter` or manual parsing.
   - `UMillionaireGameSubsystem`: a UGameInstanceSubsystem holding the full game state and rules, including lifelines and the prize ladder. It exposes BlueprintCallable functions:
     - StartNewGame
     - GetCurrentQuestion
     - SubmitAnswer
     - UseFiftyFifty
     - UseAudience
     - UsePhoneFriend
     - WalkAway
     - GetPrizeForLevel
     - GetCurrentLevel
     - IsSafeLevel
     - GetGuaranteedPrize
     - getters for which lifelines have been used
   - Delegates: OnQuestionChanged, OnAnswerRevealed (selected, correct, wasCorrect), OnGameOver (won, prize).
   - Put all randomness and rules in C++, not in Blueprints.
3. Write `Content/Data/Questions.json` with **at least 45 Slovak questions**: 3 per difficulty level 1–15. Use real, factually correct, unambiguous general-knowledge questions that are clearly harder at higher levels. Double-check every answer.
4. Build from the command line and fix every error and warning in our code.
5. Fill in `03-architecture.md` and `04-questions-format.md`.

### Phase 2 – UI via Unreal MCP (editor open)
1. Using the MCP tools, create the widgets in `Content/UI/`:
   - `WBP_MainMenu`
   - `WBP_Rules`
   - `WBP_Game`
   - `WBP_AudienceChart`
   - `WBP_PhoneFriend`
   - `WBP_Result`
2. Wire them to the subsystem functions and delegates.
3. Style it like the TV show:
   - dark blue gradient background;
   - answer buttons with a hexagon or angled shape, or rounded if shapes are hard;
   - gold for the highlighted ladder level;
   - orange, green and red states for answers;
   - large readable fonts.
4. Create a simple level `L_Millionaire` (or use the existing default map), plus a GameMode or Level Blueprint that shows the main menu, sets the input mode to UI only and shows the mouse cursor. Set it as the default map.
5. Compile and save everything. Check the Output Log. Then tell me to press Play and list what to test.

### Phase 3 – Polish and sounds
1. Add sound hooks in the right places, and a short fade or scale animation on question change and answer reveal.
2. Add the packaging setting for the `Data` folder.
3. Tell me which sounds to find, list them in `08-sources-and-ai.md` as TODO rows, and explain how to import and assign them.

### Phase 4 – Final check and documentation
1. Walk through a full game in your head against the spec and list any gaps. Fix them.
2. Give me the packaging steps (File > Package Project > Windows) and tell me what to verify in the built `.exe`, especially that questions load from the JSON next to the build.
3. Finish `10-presentation.md` and make sure `08-sources-and-ai.md` is complete and honest.
4. Generate `Docs/Sprievodny_dokument.md` from the wiki. Write it in Slovak and structure it as:
   - Úvod a téma
   - Ovládanie a pravidlá
   - Architektúra
   - Formát otázok (bonus)
   - Čo som urobil nad rámec tutoriálov
   - Zdroje
   - Deklarácia využitia AI

Start with Phase 0 now.
