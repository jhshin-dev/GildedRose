---
name: sellIn=0 boundary — "on-date" not "after-date"
description: sellIn=0 at the START of updateQuality() means the item is updated as if it IS expiring that call; after the call sellIn becomes -1
type: reference
---

Confirmed by code in `gilded_rose.cpp`:

For ConjuredUpdater (and NormalUpdater, AgedBrieUpdater):
1. Apply first delta (e.g., quality -= 2)
2. sellIn-- (so sellIn=0 becomes sellIn=-1 after this step)
3. if (item.sellIn < 0) — condition is now true because sellIn is already -1
4. Apply second delta

So "sellIn=0 at call time" = the item expires DURING this call. The post-update state is sellIn=-1.
The design docs' label "만료 당일 (sellIn=0)" is accurate for the INPUT sellIn value.

**Why:** Resolved definitively from code; avoids ambiguity when reading "sell date" conditions in docs.
**How to apply:** When a doc says "만료 당일" with sellIn=0, this means the INPUT value before the update call. The CONDITION `sellIn < 0` fires after `sellIn--`, so it fires when input sellIn was 0.
