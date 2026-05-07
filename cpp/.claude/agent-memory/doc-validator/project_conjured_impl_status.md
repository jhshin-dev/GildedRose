---
name: Conjured implementation status
description: ConjuredUpdater is fully implemented in gilded_rose.cpp as of Phase 4; CLAUDE.md still marks it "(미구현)"
type: project
---

`ConjuredUpdater` is fully implemented in `gilded_rose.cpp` (Phase 4 complete).
CLAUDE.md line 56 still reads `"Conjured (미구현)"` — this is a known stale label that has not been updated since Phase 4 landed.

**Why:** CLAUDE.md was written before Phase 4 and was never updated after Conjured was implemented.
**How to apply:** When validating CLAUDE.md against the code, always flag the Conjured row as stale until CLAUDE.md is explicitly updated. Do not treat it as a genuine conflict between design intent and code — the code is correct.
