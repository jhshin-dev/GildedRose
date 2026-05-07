---
name: Critical boundary values for GildedRose item types
description: BVA points per item type that are easy to miss and catch real mutation-test survivors
type: project
---

Key boundary values confirmed by the test suite (all verified green as of 2026-05-07).

**NormalUpdater (sellIn > 0 before decrement -> no extra decrement; sellIn <= 0 after decrement -> extra -1)**
- sellIn=1 input: after update sellIn=0, quality-1 (NOT double-decrement -- sellIn hits 0, not negative)
- sellIn=0 input: after update sellIn=-1, quality-2 (double-decrement fires because sellIn < 0 AFTER decrement)
- sellIn=-1 input: same double-decrement behavior; date value does not matter beyond the sign

**AgedBrieUpdater (mirror of Normal but +1 instead of -1)**
- sellIn=0 input: quality+2, sellIn becomes -1
- quality=48, sellIn=0: reaches exactly 50 (catches off-by-one in the cap)
- quality=49, sellIn=0: first +1 -> 50 (clamped), second +1 -> 50 (clamped) -- both clamp calls hit

**SulfurasUpdater**
- sellIn=-1 stays -1 (the updater is a no-op; it does NOT set sellIn=0)

**BackstagePassUpdater (checks sellIn BEFORE decrement)**
- sellIn=11 input: only first +1 fires (sellIn > 10, so <= 10 branch skipped) -> quality+1
- sellIn=10 input: first +1 then +1 (sellIn <= 10 fires, sellIn <= 5 does not) -> quality+2
- sellIn=6 input: sellIn <= 10 fires but sellIn <= 5 does not -> quality+2
- sellIn=5 input: both <= 10 and <= 5 fire -> quality+3
- sellIn=1 input: both fire -> quality+3
- sellIn=0 input: both fire, then sellIn-- makes it -1 < 0, quality set to 0
- sellIn=-1 input: same expiry path, quality=0

**ConjuredUpdater (sellIn=0 input triggers -4 total)**
- sellIn=0 input: -2 first, then sellIn becomes -1 < 0, -2 again = -4 total
- quality=3, sellIn=0: -2 -> 1, then -2 -> clamp 0 (not -1)
- "Conjured" prefix matching is case-sensitive (rfind at pos 0); "conjured" lowercase is Normal item

**Why:** The BackstagePass updater checks thresholds BEFORE the sellIn decrement, which differs from the spec language "6-10 days". Tests at sellIn=6 and sellIn=11 are the mutation-killer boundary tests for the <= vs < operators.
