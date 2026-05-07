---
name: Phase 5 test-gap pattern
description: Design doc tables with no corresponding TEST_F are the canonical gap signal; doc-validator warnings W2/W4 map directly to missing tests
type: project
---

In Phase 5 the doc-validator flagged two gaps (W2, W4) that translated to exactly two missing TEST_F entries:

- W4: `Conjured_Quality50_DecreasesNormally` — quality upper-boundary case absent from test file despite being in design doc boundary table (§5-1).
- W2: `Conjured_PrefixMatch_ConjuredItemNoSpace` — design doc §5-2 name-matching table had a `"ConjuredItem"` row with no corresponding test.

All other Phase 5 tests from the design doc were already written (most tests were pre-populated when the phase was authored).

**Why:** The design doc tables are the ground truth for coverage; any table row without a matching TEST_F is a gap.

**How to apply:** When running test-verifier, cross-reference every row of every design doc table against test names in gilded_rose_test.cpp. Flag rows without a matching TEST_F as gaps to add.
