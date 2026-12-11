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
- Implemented minimal gameplay object/flow improvements:
  - Game/level.c: spawns NPC interaction points (FUNC_NPC1/2) and item pickups (FUNC_ITEM1) from TMX; adds one fallback forest pickup when no item objects exist.
  - Added HUD hearts rendering, pickup collection (life restore), NPC dialog interactions, simple home<->forest exits, win/death loop/reset.
  - Game/main.c: simplified to load data then run level loop.
  - Data/New_Year_Home.tmx: normalized NPC func value to FUNC_NPC1.
- Fixed visible NPC artifact:
  - Game/level.c: removed drawn NPC character using player sprites; NPC is now invisible collision/dialog trigger (fixes "hero double/ghost" artifact).
- Added test enemy for gameplay testing:
  - Game/level.c: spawns test enemy near player on level start (plus TMX FUNC_ENEMY1 support), patrols via Character_ForwardBackwardMove.
  - Game/player.h/.c: added GAME_DamagePlayer with invincibility frames and death handling; player starts with 3 lives.

## Verified
- Build passes after fixes.
- User confirmed in CSpect emulator: movement works with Q/A (up/down) and O/P (left/right).
- One-off background visual glitch observed once in emulator was not reproducible on next runs; treated as non-issue for now.
- Build passes after gameplay/object-flow changes (cmd /c build_next.cmd).

## Agent Docs
- Created spec.md, plan.md, progress.md, and 
eadme_agents.txt.
- Rule: after completing any task, update spec.md, plan.md, and progress.md so they stay current.

## Known Remaining Issues / Gaps
- No real enemy/NPC AI or combat encounters yet (NPCs are static/dialog only).
- Map transitions/win conditions are heuristic (position/lives) rather than authored object markers.
- Quests/inventory systems are not meaningfully integrated into gameplay.
- Movement/collision is improved but not a full half-tile/sloped system; edge cases may remain.
- 	odo.txt items remain: half-tile collisions, real-hardware scroll artifacts, assert-screen improvements, colored dialog words, SDL2 cleanup items.
- AGENTS.md is currently an untracked local file (left untouched).

## Suggested Next Task
- Add authored TMX transition/goal objects (instead of hardcoded position checks) and wire a minimal quest/inventory interaction in Game/level.c.

## Current Debug/Fix
- "4 hearts / enemy as heart" debug artifact: removed enemy debug heart marker and reduced forest fallback pickups to 1.
- Player gray-square ghost: likely stale hardware sprite attributes/frame-order. Fixes applied: Engine/Render/ZXNext/sprites.c clears unused sprite slots with 5 attribute bytes (was 4) and sets sprite index (NEXT_REG 0x34) before clearing tail; MYX_ClearSprites() clears 128 slots on level load; Game/level.c clears Layer2 each frame and updates/draws player before objects; Game/player.c moves then draws. Build passes; needs CSpect verification.

## Notes
- If a real visible NPC is needed later, use a dedicated NPC sprite/data set (not player SwordsmanData) and keep behavior separate from player.