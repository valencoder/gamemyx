# progress.md

## Current Status
- Project builds for ZX Spectrum Next with bundled z88dk toolchain.
- Last verified build: cmd /c build_next.cmd passed ([100%] Built target Game).
- Main artifact: Build/CMake.Next/gamemyx.nex.

## Completed
- Analyzed repository structure, build pipeline, memory map, and runtime code paths.
- Fixed build-system fragility:
  - Build/CMakeLists.txt: auto-discovers generated Data/DialogAssets/bank*.c (CONFIGURE_DEPENDS + fallback list); removed hardcoded/manual generated bank entries; added .pt3/.fnt importer dependency tracking.
  - mmap.inc: added SECTION BANK_16..BANK_31.
  - uild_next.cmd: always runs CMake configure; copies .nex to Z:\ only when drive exists.
- Fixed importer bug:
  - Importer/output.c: corrected shadowed loop index when emitting bank include C files.
- Fixed gameplay/engine bugs:
  - Engine/Dialogs/drawbubble.c: right bubble uses BUBBLERIGHT_BANK.
  - Game/character.c: walk animation uses walk flags; melee hitbox initialized; zero-size hitbox not registered; default case added; added 1px wall-slide movement fallback (TryMove).
  - Engine/Maps/_common.c: bounds guard in MYX_IsSmallTileBlocking.
  - Engine/Collisions/tilemap16x16.c: collision checks use real 10x10 hitbox against overlapped 8x8 tiles.
  - Engine/Collisions/add.c: runtime guard for invalid collision tag / rect-buffer overflow.
  - Game/player.c: initializes playerCurLives and playerInvincible on spawn.
  - Game/level.c: silenced unused-param warning in placeholder MapObjectHandler.
  - Game/main.c: loads tileset before loading map.
- Fixed TMX object-function parsing:
  - Importer/util.c: accepts case-insensitive unc, optional FUNC_ prefix, and 
pc/FUNC_NPC alias (prevents dropped map objects such as NPC markers).

## Verified
- Build passes after fixes.
- User confirmed in CSpect emulator: movement works with Q/A (up/down) and O/P (left/right).

## Agent Docs
- Created `spec.md`, `plan.md`, `progress.md`, and `readme_agents.txt`.
- Rule: after completing any task, update `spec.md`, `plan.md`, and `progress.md` so they stay current.

## Known Remaining Issues / Gaps
- Game/level.c MapObjectHandler does not spawn NPC/enemy/item objects yet (TMX objects are parsed but not instantiated into gameplay).
- Movement/collision is improved but not a full half-tile/sliding collision system; edge cases may remain.
- Some TMX source values still use legacy naming style (FUNC_NPC, FUNC_NPC2) though importer now accepts them.
- 	odo.txt items remain: half-tile collisions, real-hardware scroll artifacts, assert-screen improvements, colored dialog words, SDL2 cleanup items.
- AGENTS.md is currently an untracked local file (left untouched).

## Suggested Next Task
- Implement minimal object spawning in Game/level.c (FUNC_PLAYERSTART fallback handling already exists; add NPC/enemy/item creation path) and add a small smoke-test checklist for both maps in CSpect.