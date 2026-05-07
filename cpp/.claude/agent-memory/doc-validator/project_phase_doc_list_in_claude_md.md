---
name: CLAUDE.md phase doc list gap
description: CLAUDE.md lists design docs only for N=1,2,3,4; Phase 0 and Phase 5 are omitted from the index line
type: project
---

CLAUDE.md line 69: `docs/phase-N-design.md (N = 1, 2, 3, 4)` — does not enumerate Phase 0 or Phase 5.
Phase 0 design doc exists at `docs/phase-0-design.md`.
Phase 5 design doc exists at `docs/phase-5-design.md`.

**Why:** The CLAUDE.md line was written before Phase 0 was added and has not been updated as new phases were added.
**How to apply:** Flag this gap every time PLAN.md adds a new Phase. The index line in CLAUDE.md should always cover all phases present on disk.
