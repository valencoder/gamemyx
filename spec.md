# spec.md

## Project
- Name: GameMYX
- Type: 2D game engine + sample game for ZX Spectrum Next
- Repository: https://github.com/valencoder/gamemyx.git (master)
- License: 3-clause BSD (DrunkFly Team, 2021); some assets/files have own licenses (see README.md)

## Target / Runtime
- Primary target: ZX Spectrum Next, output .nex (NextV1.1), built with z88dk/SDCC (+zxn -clib=sdcc_iy).
- Optional host target: SDL2 (MinGW/MSVC) for PC debugging (separate build scripts; requires Build/SDL2/).
- Platform-specific code is isolated under Engine/**/ZXNext/ and Engine/**/SDL2/.

## Toolchain / Build
- OS: Windows / PowerShell. Build via .cmd scripts only.
- Bundled tools: Tools/z88dk/ (zcc 20210207), Tools/tcc/, Tools/cmake/, Tools/make/, Tools/nextsync/.
- Main build: cmd /c build_next.cmd -> configures Build/CMake.Next/ and builds gamemyx.nex.
- Artifacts: Build/CMake.Next/gamemyx.nex, Build/Sync/Build/GameMyx.nex, Build/CMake.Next/gamemyx.map, Build/MemoryMap.txt.
- Host utilities built with TinyCC: Importer (asset converter), MMapView (map report generator).

## Code Structure
- Engine/ - reusable engine (static libs Engine/Engine2): Core, Render, Maps, Sprites/AnimSprites, Collisions, Text, Dialogs, Music, Input, Quests, Inventory, Asserts. Public API prefix: MYX_.
- Game/ - sample game logic: main.c, level.c, player.c, character.c, Data/.
- Data/ - source assets (PNG/TMX/TSX/FNT/PT3) and Data/CMakeLists.txt import rules.
- Importer/ - console tool that converts assets into generated C banks/headers.
- config.h - engine limits/feature flags; mmap.h/mmap.inc - memory map and bank sections.

## Asset Pipeline
- Data/CMakeLists.txt defines IMPORTER(...) runs. Each run generates banked C data (ankN.c) and headers with *_BANK macros.
- Importer options include image/palette/sprite/bitmap, TSX/TMX map+tiles+collision, fonts, PT3 music.
- Generated banks are auto-discovered by CMake (Build/*/Data/bank*.c, Build/*/DialogAssets/bank*.c) with a fallback list.
- Bank overflow inside one importer run increments bank number (16KB bank limit). Bank assignment is controlled by -startbank and asset sizes.

## Memory / Banking
- 16KB banked sections. mmap.inc declares BANK_1..BANK_31 (org 0xC000); generated bank sources use #pragma codeseg/constseg BANK_N.
- Key layout (current): bank 1 game/engine code+rodata (includes SwordsmanData), bank 3 PT3 player code/data, bank 6 dialog bubbles, bank 7 home tileset/map/fonts, bank 8/9 forest tileset/map, bank 14 music, bank 15 hearts.
- Runtime bank switching uses ZXNext MMU registers (MYXP_SetUpperMemoryBank / ZXN_WRITE_MMU*); code/stack bank must not be switched out.
- mmap.h sets CRT/startup/SP/heap pragmas (CRT_ORG_CODE=0x8184, REGISTER_SP=0x8300, no malloc/stdio heap).

## Gameplay / Current Content
- Sample: "New Year" game.
- Maps: New_Year_Home.tmx, New_Year_Forest.tmx (Tiled), with tilesets/fonts/music/heart UI assets.
- Player character: swordsman animation set (SwordsmanData), 4-direction movement, attack, death state, lives/hearts HUD.
- Controls (ZX Next): Q/A up/down, O/P left/right, Space action (per input mapping).
- Collisions: map tile blocking + rectangle collision callbacks/tags; player movement uses small-step wall sliding.
- Map objects: TMX FUNC_NPC1/FUNC_NPC2 create invisible NPC interaction points; FUNC_ITEM1 spawns pickups; FUNC_ENEMY1 can spawn an enemy. A temporary test enemy is also spawned near player start for verification; forest has one fallback pickup when map objects are absent.
- Interactions: touching NPC interaction point shows dialog; pickups restore lives; touching enemy damages player (invincibility frames); forest->home and home->forest exits by position; collecting gifts and returning to NPC gives win message; death resets to home.
- Systems present/used: dialogs bubbles, HUD hearts, collisions, music playback, asserts. Quests/inventory APIs exist but are not central to current flow.
- Tile/background rendering is static (no tile animation system in engine).

## Constraints / Non-Goals (current)
- No dynamic heap/stdio heap configured.
- Single player + simple NPC/pickup objects; no full enemy AI/combat encounter logic authored in maps.
- No automated test suite; correctness is verified by successful build and emulator/manual smoke checks.
- Keep changes compatible with bundled z88dk 20210207 and SDCC_iy calling/conventions used by engine.

## Agent Workflow
- spec.md, plan.md, and progress.md must be updated after every completed task to keep project context current.