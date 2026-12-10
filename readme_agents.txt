readme_agents.txt - GameMYX agent notes

## Purpose of this file
This file explains the agent-facing .md files in this repository and gives quick context for the current AI working on the project.

## Files for agents

### spec.md
- What it is: project specification / source-of-truth summary.
- Use it for: understanding what GameMYX is, target platform, toolchain, build commands, code layout, asset pipeline, memory/banking rules, and current gameplay scope.
- Update when: architecture, build process, asset pipeline, memory layout, or supported features change.

### plan.md
- What it is: current implementation plan and priorities.
- Use it for: picking next work items, understanding what is done vs pending, and keeping changes aligned with priorities.
- Update when: tasks are completed, reprioritized, added, or blocked.

### progress.md
- What it is: factual progress log / current state.
- Use it for: seeing what was recently changed, what was verified (build/emulator), and known remaining issues.
- Update when: a meaningful fix/feature is completed, verification is run, or a new blocker/gap is discovered.

### AGENTS.md (if present)
- What it is: detailed project handoff/context document for coding agents.
- Use it for: deep onboarding before making changes.
- Note: may be local/untracked depending on repo state; do not overwrite without intent.

## How an agent should use these files
1. Read spec.md first for constraints (Windows/z88dk 20210207, ZXNext memory/banking rules).
2. Read plan.md to choose the next task.
3. Read progress.md to avoid repeating completed work and to see latest verification status.
4. After changes, update plan.md/progress.md (and spec.md if the project behavior/structure changed).

## Current AI / working context
- Assistant: opencode (CLI coding agent).
- Model: big-pickle (opencode/big-pickle).
- Working style expected by this project: concise, minimal diffs, follow existing conventions, no unnecessary comments, do not commit unless explicitly asked.
- Environment used for this work: Windows (win32), PowerShell shell, repo at C:\Users\User\MyPrograms\develop\old_comps\zx_next\gamemyx.
- Main verified build command: cmd /c build_next.cmd
- Main artifact: Build/CMake.Next/gamemyx.nex
- Current focus: ZX Spectrum Next build stability and gameplay/engine bug fixes.

## Safety / project rules
- Build via .cmd scripts (they set PATH/ZCCCFG).
- Do not mix Engine/**/ZXNext and Engine/**/SDL2 code.
- Do not put non-extern data definitions in shared headers.
- When assets/banks change, verify -startbank, generated bank files, mmap.inc coverage, and 16KB bank limits.