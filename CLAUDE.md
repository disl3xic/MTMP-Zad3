# Project: "Milionár" knowledge game (MTMP assignment 3, variant 2)

A 2D "Who Wants to Be a Millionaire" style quiz game, built in **Unreal Engine 5.8.4** for a university assignment.
- **Language:** all in-game text is in **Slovak**. Code, identifiers and comments are in English.
- **Goal:** a finished, polished, working build quickly. Don't add scope beyond `Docs/wiki/02-rules-and-scope.md` unless the user asks for it.

## How you work in this project

### 1. The wiki is your memory
- `Docs/wiki/` is the single source of truth about this project.
- **At the start of every session**, read `Docs/wiki/00-index.md` first, then only the pages you need for the task. Do not re-explore the whole project if the wiki already answers the question.
- **After every finished task**, update the affected wiki pages and add an entry to `Docs/wiki/09-devlog.md` (date, what changed, files and assets touched).
- If you discover something non-obvious (an engine quirk, a workaround, why a decision was made), record it in `07-decisions-and-gotchas.md`.
- Every external resource goes into `08-sources-and-ai.md` with its source and license. This includes sounds, music, fonts, images, tutorials and code snippets.
- AI usage also goes into `08-sources-and-ai.md`: what you did versus what the user did. The assignment requires declaring AI use, and missing sources count as plagiarism.
- **Write the wiki in Slovak.** It becomes the accompanying document (sprievodný dokument) later.

### 2. Split between C++ and editor assets
- **C++ (`Source/`)** holds the game logic: question loading, game state, lifelines and scoring. Everything the UI needs is exposed as `UFUNCTION(BlueprintCallable/BlueprintPure)` and `BlueprintAssignable` delegates.
- **Editor assets** are the UMG widgets, materials, the level and sound assets. Create and edit these through the **Unreal MCP** tools, connected via `.mcp.json` at `http://127.0.0.1:8000/mcp`.
- Keep Blueprint graphs thin: only UI wiring that calls into C++.

### 3. Rules for the Unreal MCP
- The editor must be open with the MCP server running. If the tools are missing, tell the user to:
  - open the project;
  - check that Edit > Plugins > "Unreal MCP" and "All Toolsets" are enabled;
  - run `ModelContextProtocol.StartServer` in the editor console.
- Use tool search first (`list_toolsets` / `describe_tools`). Don't guess tool names.
- Make **one MCP call at a time**. Calls run serially on the game thread, so never fire them in parallel.
- Keep each call short. Claude Code times out after about 120 s, so split big operations up.
- After creating or editing a widget or Blueprint: compile it, save the asset, and check the Output Log for errors.

### 4. C++ build rules
- Live Coding does **not** reliably handle header changes or new `UCLASS`, `USTRUCT` or `UFUNCTION` declarations.
- **When a task changes headers:** ask the user to close the editor, build from the command line, then reopen the editor. Batch header changes together so this happens rarely.
- Windows build command (adjust the engine path if needed):
  `"C:\Program Files\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat" <ProjectName>Editor Win64 Development -Project="<abs path>\<ProjectName>.uproject" -WaitMutex`
- Fix all warnings that come from our code.

### 5. Safety
- Before any MCP session or big change, make sure the work is committed to git (`git add -A && git commit`). Commit after each finished phase with a clear message.
- Never delete assets or folders without asking.
- Don't touch `Binaries/`, `Intermediate/`, `Saved/` or `DerivedDataCache/`.

## Key paths
| What | Where |
|---|---|
| Questions | `Content/Data/Questions.json`. Must be added to Project Settings > Packaging > "Additional Non-Asset Directories to Package" as `Data`. |
| C++ module | `Source/<ProjectName>/` (the folder whose name matches the `.uproject`) |
| Widgets | `Content/UI/` (`WBP_*`) |
| Sounds | `Content/Audio/` |
| Wiki | `Docs/wiki/` |
