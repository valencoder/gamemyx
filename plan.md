# plan.md

## Goal
Maintain a stable ZX Spectrum Next build of GameMYX and incrementally evolve the sample game/engine without breaking the fixed z88dk 20210207 toolchain.

## Current Plan

### 1. Build/asset pipeline stability (high priority)
- [x] Remove hardcoded bank source list from Build/CMakeLists.txt; auto-discover generated bank C files with fallback.
- [x] Extend mmap.inc bank sections up to BANK_31.
- [x] Make uild_next.cmd always reconfigure CMake before build; make Z: copy conditional.
- [x] Fix importer bank include emission bug (shadowed loop index).
- [ ] Verify bank auto-discovery on a fully clean configure when new bank numbers appear mid-pipeline (known edge case).
- [ ] Consider generating/validating mmap.inc bank sections automatically from actual generated banks.

### 2. Engine/runtime correctness (high priority)
- [x] Fix dialog bubble right-side bank selection (BUBBLERIGHT_BANK).
- [x] Fix walk animation to use walk flags.
- [x] Fix melee attack hitbox initialization and guard zero-size registration.
- [x] Add map-bounds guard in small-tile blocking check.
- [x] Make tile collision checks use actual 10x10 hitbox against overlapped 8x8 tiles.
- [x] Add player wall-sliding movement fallback.
- [x] Add runtime guard for collision-rect buffer overflow / invalid tag.
- [ ] Decide and implement collision behavior outside visible screen (ENABLE_COLLISION_OUTSIDE_SCREEN is currently enabled; review intended behavior).

### 3. Asset/map data correctness
- [x] Make importer unc parsing accept FUNC_ prefix / case-insensitive / 
pc alias so TMX objects are not dropped.
- [x] Normalize Home TMX NPC property to FUNC_NPC1 for clarity.
- [ ] Add importer diagnostics summary for dropped/unknown object properties in CI-like build logs.

### 4. Gameplay completion (medium priority)
- [x] Initialize player lives/invincibility on spawn.
- [x] Implement minimal MapObjectHandler in Game/level.c to spawn NPC/item objects from TMX (with one forest fallback pickup).
- [x] Add basic interaction loop: NPC dialog, pickup collection (hearts/lives), level exits, win/death flow.
- [x] Remove accidental visible NPC "hero double" artifact (NPCs are interaction points, not drawn characters).
- [x] Add basic test enemy spawn/movement/damage in forest (temporary: reuses player sprite set).
- [ ] Replace test enemy with dedicated enemy sprites/logic and authored map placement.
- [ ] Hook quest/inventory systems into gameplay content (APIs exist, minimal usage now).
- [ ] Add authored map transition markers/objects instead of position heuristics.

### 5. Polish / tech debt (lower priority)
- [ ] Implement half-tile/sloped collision behavior where intended (	odo.txt).
- [ ] Investigate ZX Next scrolling visual artifacts on real hardware (one emulator glitch reported once but not reproducible).
- [ ] Improve assert screen (visual/font isolation) as noted in 	odo.txt.
- [ ] Support colored words in dialog bubbles.
- [ ] Review/fix SDL2-only paths and TODO/FIXME items when touching PC target.

## Working Rules
- Build with cmd /c build_next.cmd.
- Do not mix ZXNext/SDL2 platform code.
- Do not define non-extern data in headers shared by multiple TUs.
- When adding assets, verify -startbank, generated bank files, mmap.inc coverage, and 16KB bank usage.
- After completing any task, update spec.md, plan.md, and progress.md so they stay current.