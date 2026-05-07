#include "gmock/gmock.h"
#include "gilded_rose.h"
#include <sstream>
#include <fstream>
#include <algorithm>

using std::vector;
using std::string;

class GildedRoseTest : public ::testing::Test {
protected:
    Item updateOnce(const string& name, int sellIn, int quality) {
        vector<Item> items = { { name, sellIn, quality } };
        GildedRose app(items);
        app.updateQuality();
        return items[0];
    }
};

// ------------------------------------------------------------
// Foo (smoke test)
// ------------------------------------------------------------

TEST_F(GildedRoseTest, Foo) {
    auto item = updateOnce("Foo", 0, 0);
    EXPECT_EQ("Foo", item.name);
}

// ------------------------------------------------------------
// Golden Master
// ------------------------------------------------------------

TEST_F(GildedRoseTest, GoldenMaster) {
    vector<Item> items = {
        { "+5 Dexterity Vest",                             10, 20 },
        { "Aged Brie",                                      2,  0 },
        { "Elixir of the Mongoose",                         5,  7 },
        { "Sulfuras, Hand of Ragnaros",                     0, 80 },
        { "Sulfuras, Hand of Ragnaros",                    -1, 80 },
        { "Backstage passes to a TAFKAL80ETC concert",     15, 20 },
        { "Backstage passes to a TAFKAL80ETC concert",     10, 49 },
        { "Backstage passes to a TAFKAL80ETC concert",      5, 49 },
    };
    GildedRose app(items);

    std::ostringstream oss;
    for (int day = 0; day <= 30; day++) {
        oss << "-------- day " << day << " --------\n";
        oss << "name, sellIn, quality\n";
        for (const auto& item : items)
            oss << item.name << ", " << item.sellIn << ", " << item.quality << "\n";
        oss << "\n";
        app.updateQuality();
    }

    std::ifstream f("docs/golden_master.txt");
    ASSERT_TRUE(f.is_open()) << "docs/golden_master.txt not found -- run from project root";
    std::string expected((std::istreambuf_iterator<char>(f)),
                          std::istreambuf_iterator<char>());
    expected.erase(std::remove(expected.begin(), expected.end(), '\r'), expected.end());

    EXPECT_EQ(expected, oss.str());
}

// ------------------------------------------------------------
// Normal Item -- existing cases
// ------------------------------------------------------------

TEST_F(GildedRoseTest, NormalItem_QualityDecreasesBy1) {
    auto item = updateOnce("Normal Item", 10, 20);
    EXPECT_EQ(19, item.quality);
}

TEST_F(GildedRoseTest, NormalItem_SellInDecreasesBy1) {
    auto item = updateOnce("Normal Item", 10, 20);
    EXPECT_EQ(9, item.sellIn);
}

TEST_F(GildedRoseTest, NormalItem_QualityDegradesTwiceAfterSellDate) {
    auto item = updateOnce("Normal Item", 0, 20);
    EXPECT_EQ(18, item.quality);
}

TEST_F(GildedRoseTest, NormalItem_QualityNeverNegative) {
    auto item = updateOnce("Normal Item", 5, 0);
    EXPECT_EQ(0, item.quality);
}

TEST_F(GildedRoseTest, NormalItem_QualityNeverNegativeAfterSellDate) {
    auto item = updateOnce("Normal Item", 0, 0);
    EXPECT_EQ(0, item.quality);
}

// ------------------------------------------------------------
// Normal Item -- additional cases
// ------------------------------------------------------------

// sellIn=1: last day before sell date; after update sellIn=0, quality-1
TEST_F(GildedRoseTest, NormalItem_LastDayBeforeSellDate_SellInBecomesZero) {
    auto item = updateOnce("Normal Item", 1, 10);
    EXPECT_EQ(0, item.sellIn);
}

TEST_F(GildedRoseTest, NormalItem_LastDayBeforeSellDate_QualityDecreasesBy1) {
    auto item = updateOnce("Normal Item", 1, 10);
    EXPECT_EQ(9, item.quality);
}

// sellIn=-1: already past sell date -> quality -2
TEST_F(GildedRoseTest, NormalItem_AlreadyPastSellDate_QualityDecreasesByTwo) {
    auto item = updateOnce("Normal Item", -1, 20);
    EXPECT_EQ(18, item.quality);
}

// sellIn=-5: regardless of how far past sell date, always -2
TEST_F(GildedRoseTest, NormalItem_WellPastSellDate_QualityDecreasesByTwo) {
    auto item = updateOnce("Normal Item", -5, 20);
    EXPECT_EQ(18, item.quality);
}

// quality=1, sellIn=0: two decrements -> 0 (clamp)
TEST_F(GildedRoseTest, NormalItem_Quality1OnSellDate_ClampedToZero) {
    auto item = updateOnce("Normal Item", 0, 1);
    EXPECT_EQ(0, item.quality);
}

// quality=1, sellIn=5: normal decrement -> 0
TEST_F(GildedRoseTest, NormalItem_Quality1BeforeSellDate_DecreasesToZero) {
    auto item = updateOnce("Normal Item", 5, 1);
    EXPECT_EQ(0, item.quality);
}

// quality=50: normal items DO decrease from 50
TEST_F(GildedRoseTest, NormalItem_Quality50_DecreasesTo49) {
    auto item = updateOnce("Normal Item", 5, 50);
    EXPECT_EQ(49, item.quality);
}

// quality=2, sellIn=0: two decrements -> exactly 0
TEST_F(GildedRoseTest, NormalItem_Quality2OnSellDate_DecreasesToZero) {
    auto item = updateOnce("Normal Item", 0, 2);
    EXPECT_EQ(0, item.quality);
}

// quality=1, sellIn=-1: -2 but clamped to 0
TEST_F(GildedRoseTest, NormalItem_Quality1PastSellDate_ClampedToZero) {
    auto item = updateOnce("Normal Item", -1, 1);
    EXPECT_EQ(0, item.quality);
}

// multi-update: verify transition across sell date boundary
TEST_F(GildedRoseTest, NormalItem_MultiUpdate_TransitionAcrossSellDate) {
    vector<Item> items = { { "Normal Item", 1, 10 } };
    GildedRose app(items);

    // day1: sellIn=1->0, quality=10->9
    app.updateQuality();
    EXPECT_EQ(0, items[0].sellIn);
    EXPECT_EQ(9, items[0].quality);

    // day2: sellIn=0->-1, quality=9->7 (double decrement)
    app.updateQuality();
    EXPECT_EQ(-1, items[0].sellIn);
    EXPECT_EQ(7, items[0].quality);
}

// ------------------------------------------------------------
// Aged Brie -- existing cases
// ------------------------------------------------------------

TEST_F(GildedRoseTest, AgedBrie_QualityIncreasesBy1) {
    auto item = updateOnce("Aged Brie", 5, 10);
    EXPECT_EQ(11, item.quality);
}

TEST_F(GildedRoseTest, AgedBrie_QualityIncreasesTwiceAfterSellDate) {
    auto item = updateOnce("Aged Brie", 0, 10);
    EXPECT_EQ(12, item.quality);
}

TEST_F(GildedRoseTest, AgedBrie_QualityMaxes50) {
    auto item = updateOnce("Aged Brie", 5, 50);
    EXPECT_EQ(50, item.quality);
}

TEST_F(GildedRoseTest, AgedBrie_QualityDoesNotExceed50AfterSellDate) {
    auto item = updateOnce("Aged Brie", 0, 49);
    EXPECT_EQ(50, item.quality);
}

// ------------------------------------------------------------
// Aged Brie -- additional cases
// ------------------------------------------------------------

// sellIn=-1: already past sell date -> quality +2
TEST_F(GildedRoseTest, AgedBrie_AlreadyPastSellDate_QualityIncreasesByTwo) {
    auto item = updateOnce("Aged Brie", -1, 10);
    EXPECT_EQ(12, item.quality);
}

// quality=0, sellIn=5: increments normally from 0
TEST_F(GildedRoseTest, AgedBrie_Quality0BeforeSellDate_IncreasesToOne) {
    auto item = updateOnce("Aged Brie", 5, 0);
    EXPECT_EQ(1, item.quality);
}

// quality=48, sellIn=0: +2 -> exactly 50
TEST_F(GildedRoseTest, AgedBrie_Quality48OnSellDate_IncreasesTo50) {
    auto item = updateOnce("Aged Brie", 0, 48);
    EXPECT_EQ(50, item.quality);
}

// quality=49, sellIn=5: +1 -> 50 (cap)
TEST_F(GildedRoseTest, AgedBrie_Quality49BeforeSellDate_ClampedTo50) {
    auto item = updateOnce("Aged Brie", 5, 49);
    EXPECT_EQ(50, item.quality);
}

// quality=0, sellIn=0: two increments -> 2
TEST_F(GildedRoseTest, AgedBrie_Quality0OnSellDate_IncreasesToTwo) {
    auto item = updateOnce("Aged Brie", 0, 0);
    EXPECT_EQ(2, item.quality);
}

// quality=50, sellIn=-1: past sell date but still capped at 50
TEST_F(GildedRoseTest, AgedBrie_Quality50PastSellDate_StaysAt50) {
    auto item = updateOnce("Aged Brie", -1, 50);
    EXPECT_EQ(50, item.quality);
}

// quality=49, sellIn=0: both increments clamped to 50
TEST_F(GildedRoseTest, AgedBrie_Quality49OnSellDate_ClampedTo50) {
    auto item = updateOnce("Aged Brie", 0, 49);
    EXPECT_EQ(50, item.quality);
}

// sellIn decreases
TEST_F(GildedRoseTest, AgedBrie_SellInDecreasesBy1) {
    auto item = updateOnce("Aged Brie", 5, 10);
    EXPECT_EQ(4, item.sellIn);
}

// ------------------------------------------------------------
// Sulfuras -- existing cases
// ------------------------------------------------------------

TEST_F(GildedRoseTest, Sulfuras_SellInUnchanged) {
    auto item = updateOnce("Sulfuras, Hand of Ragnaros", 5, 80);
    EXPECT_EQ(5, item.sellIn);
}

TEST_F(GildedRoseTest, Sulfuras_QualityUnchanged) {
    auto item = updateOnce("Sulfuras, Hand of Ragnaros", 5, 80);
    EXPECT_EQ(80, item.quality);
}

// ------------------------------------------------------------
// Sulfuras -- additional cases
// ------------------------------------------------------------

// sellIn=0: unchanged even on sell date
TEST_F(GildedRoseTest, Sulfuras_SellInZero_SellInUnchanged) {
    auto item = updateOnce("Sulfuras, Hand of Ragnaros", 0, 80);
    EXPECT_EQ(0, item.sellIn);
}

TEST_F(GildedRoseTest, Sulfuras_SellInZero_QualityUnchanged) {
    auto item = updateOnce("Sulfuras, Hand of Ragnaros", 0, 80);
    EXPECT_EQ(80, item.quality);
}

// sellIn=-1: unchanged even when already past sell date
TEST_F(GildedRoseTest, Sulfuras_NegativeSellIn_SellInUnchanged) {
    auto item = updateOnce("Sulfuras, Hand of Ragnaros", -1, 80);
    EXPECT_EQ(-1, item.sellIn);
}

TEST_F(GildedRoseTest, Sulfuras_NegativeSellIn_QualityUnchanged) {
    auto item = updateOnce("Sulfuras, Hand of Ragnaros", -1, 80);
    EXPECT_EQ(80, item.quality);
}

// multi-update: still never changes
TEST_F(GildedRoseTest, Sulfuras_MultiUpdate_AlwaysUnchanged) {
    vector<Item> items = { { "Sulfuras, Hand of Ragnaros", 5, 80 } };
    GildedRose app(items);
    for (int i = 0; i < 10; i++)
        app.updateQuality();
    EXPECT_EQ(5, items[0].sellIn);
    EXPECT_EQ(80, items[0].quality);
}

// ------------------------------------------------------------
// Backstage Passes -- existing cases
// ------------------------------------------------------------

TEST_F(GildedRoseTest, BackstagePass_QualityIncreasesBy1_MoreThan10Days) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 15, 20);
    EXPECT_EQ(21, item.quality);
}

TEST_F(GildedRoseTest, BackstagePass_QualityIncreasesBy1_Exactly11Days) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 11, 20);
    EXPECT_EQ(21, item.quality);
}

TEST_F(GildedRoseTest, BackstagePass_QualityIncreasesBy2_Exactly10Days) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 10, 20);
    EXPECT_EQ(22, item.quality);
}

TEST_F(GildedRoseTest, BackstagePass_QualityIncreasesBy2_Between6And10Days) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 7, 20);
    EXPECT_EQ(22, item.quality);
}

TEST_F(GildedRoseTest, BackstagePass_QualityIncreasesBy2_Exactly6Days) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 6, 20);
    EXPECT_EQ(22, item.quality);
}

TEST_F(GildedRoseTest, BackstagePass_QualityIncreasesBy3_Exactly5Days) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 5, 20);
    EXPECT_EQ(23, item.quality);
}

TEST_F(GildedRoseTest, BackstagePass_QualityIncreasesBy3_Between1And5Days) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 3, 20);
    EXPECT_EQ(23, item.quality);
}

TEST_F(GildedRoseTest, BackstagePass_QualityDropsTo0_AfterConcert) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 0, 20);
    EXPECT_EQ(0, item.quality);
}

TEST_F(GildedRoseTest, BackstagePass_QualityMaxes50_In10DayRange) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 8, 49);
    EXPECT_EQ(50, item.quality);
}

TEST_F(GildedRoseTest, BackstagePass_QualityMaxes50_In5DayRange) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 3, 49);
    EXPECT_EQ(50, item.quality);
}

// ------------------------------------------------------------
// Backstage Passes -- additional cases
// ------------------------------------------------------------

// exactly 1 day left: +3
TEST_F(GildedRoseTest, BackstagePass_QualityIncreasesBy3_Exactly1Day) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 1, 20);
    EXPECT_EQ(23, item.quality);
}

// sellIn=-1: concert already passed -> quality=0
TEST_F(GildedRoseTest, BackstagePass_QualityDropsTo0_WhenSellInAlreadyNegative) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", -1, 20);
    EXPECT_EQ(0, item.quality);
}

// sellIn=5, quality=48: +3 but capped at 50
TEST_F(GildedRoseTest, BackstagePass_Quality48_In5DayRange_ClampedTo50) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 5, 48);
    EXPECT_EQ(50, item.quality);
}

// sellIn=10, quality=0: +2 -> 2
TEST_F(GildedRoseTest, BackstagePass_Quality0_Exactly10Days_IncreasesBy2) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 10, 0);
    EXPECT_EQ(2, item.quality);
}

// sellIn=5, quality=0: +3 -> 3
TEST_F(GildedRoseTest, BackstagePass_Quality0_Exactly5Days_IncreasesBy3) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 5, 0);
    EXPECT_EQ(3, item.quality);
}

// sellIn=0, quality=0: already 0, drops to 0
TEST_F(GildedRoseTest, BackstagePass_Quality0_OnConcertDay_DropsToZero) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 0, 0);
    EXPECT_EQ(0, item.quality);
}

// sellIn decreases
TEST_F(GildedRoseTest, BackstagePass_SellInDecreasesBy1) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 15, 20);
    EXPECT_EQ(14, item.sellIn);
}

// quality=50, sellIn=11: already at cap, stays at 50
TEST_F(GildedRoseTest, BackstagePass_Quality50_MoreThan10Days_StaysAt50) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 11, 50);
    EXPECT_EQ(50, item.quality);
}

// quality=50, sellIn=10: already at cap, stays at 50
TEST_F(GildedRoseTest, BackstagePass_Quality50_Exactly10Days_StaysAt50) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 10, 50);
    EXPECT_EQ(50, item.quality);
}

// quality=50, sellIn=5: already at cap, stays at 50
TEST_F(GildedRoseTest, BackstagePass_Quality50_Exactly5Days_StaysAt50) {
    auto item = updateOnce("Backstage passes to a TAFKAL80ETC concert", 5, 50);
    EXPECT_EQ(50, item.quality);
}

// multi-update: transition from +1 zone into +2 zone (11->10)
TEST_F(GildedRoseTest, BackstagePass_MultiUpdate_TransitionFrom11To10Days) {
    vector<Item> items = { { "Backstage passes to a TAFKAL80ETC concert", 11, 20 } };
    GildedRose app(items);

    // day1: sellIn=11->10, quality=20->21 (+1)
    app.updateQuality();
    EXPECT_EQ(10, items[0].sellIn);
    EXPECT_EQ(21, items[0].quality);

    // day2: sellIn=10->9, quality=21->23 (+2)
    app.updateQuality();
    EXPECT_EQ(9, items[0].sellIn);
    EXPECT_EQ(23, items[0].quality);
}

// multi-update: transition from +2 zone into +3 zone (6->5)
TEST_F(GildedRoseTest, BackstagePass_MultiUpdate_TransitionFrom6To5Days) {
    vector<Item> items = { { "Backstage passes to a TAFKAL80ETC concert", 6, 20 } };
    GildedRose app(items);

    // day1: sellIn=6->5, quality=20->22 (+2)
    app.updateQuality();
    EXPECT_EQ(5, items[0].sellIn);
    EXPECT_EQ(22, items[0].quality);

    // day2: sellIn=5->4, quality=22->25 (+3)
    app.updateQuality();
    EXPECT_EQ(4, items[0].sellIn);
    EXPECT_EQ(25, items[0].quality);
}

// ------------------------------------------------------------
// Conjured -- existing cases
// ------------------------------------------------------------

TEST_F(GildedRoseTest, Conjured_QualityDecreasesBy2) {
    auto item = updateOnce("Conjured Mana Cake", 5, 10);
    EXPECT_EQ(8, item.quality);
}

TEST_F(GildedRoseTest, Conjured_QualityDegradesTwiceAsFastAfterSellDate) {
    auto item = updateOnce("Conjured Mana Cake", 0, 10);
    EXPECT_EQ(6, item.quality);
}

TEST_F(GildedRoseTest, Conjured_QualityNeverNegative) {
    auto item = updateOnce("Conjured Mana Cake", 5, 1);
    EXPECT_EQ(0, item.quality);
}

// ------------------------------------------------------------
// Conjured -- additional cases
// ------------------------------------------------------------

// sellIn=1: last normal day -> quality-2, sellIn=0
TEST_F(GildedRoseTest, Conjured_LastDayBeforeSellDate_QualityDecreasesByTwo) {
    auto item = updateOnce("Conjured Mana Cake", 1, 10);
    EXPECT_EQ(8, item.quality);
}

TEST_F(GildedRoseTest, Conjured_LastDayBeforeSellDate_SellInBecomesZero) {
    auto item = updateOnce("Conjured Mana Cake", 1, 10);
    EXPECT_EQ(0, item.sellIn);
}

// sellIn=-1: already past sell date -> quality -4
TEST_F(GildedRoseTest, Conjured_AlreadyPastSellDate_QualityDecreasesByFour) {
    auto item = updateOnce("Conjured Mana Cake", -1, 20);
    EXPECT_EQ(16, item.quality);
}

// quality=2, sellIn=0: -2 first -> 0, then -2 -> clamp 0
TEST_F(GildedRoseTest, Conjured_Quality2OnSellDate_DecreasesToZero) {
    auto item = updateOnce("Conjured Mana Cake", 0, 2);
    EXPECT_EQ(0, item.quality);
}

// quality=3, sellIn=0: underflow prevented
TEST_F(GildedRoseTest, Conjured_Quality3OnSellDate_ClampedToZero) {
    auto item = updateOnce("Conjured Mana Cake", 0, 3);
    EXPECT_EQ(0, item.quality);
}

// quality=1, sellIn=0: -4 total but clamped to 0
TEST_F(GildedRoseTest, Conjured_Quality1OnSellDate_ClampedToZero) {
    auto item = updateOnce("Conjured Mana Cake", 0, 1);
    EXPECT_EQ(0, item.quality);
}

// quality=0, sellIn=5: already 0, stays 0
TEST_F(GildedRoseTest, Conjured_Quality0_NeverGoesNegative) {
    auto item = updateOnce("Conjured Mana Cake", 5, 0);
    EXPECT_EQ(0, item.quality);
}

// quality=0, sellIn=0: already 0, stays 0
TEST_F(GildedRoseTest, Conjured_Quality0OnSellDate_NeverGoesNegative) {
    auto item = updateOnce("Conjured Mana Cake", 0, 0);
    EXPECT_EQ(0, item.quality);
}

// quality=50, sellIn=5: starts at max, decreases normally by 2
TEST_F(GildedRoseTest, Conjured_Quality50_DecreasesNormally) {
    auto item = updateOnce("Conjured Mana Cake", 5, 50);
    EXPECT_EQ(48, item.quality);
}

// sellIn decreases
TEST_F(GildedRoseTest, Conjured_SellInDecreasesBy1) {
    auto item = updateOnce("Conjured Mana Cake", 5, 10);
    EXPECT_EQ(4, item.sellIn);
}

// prefix matching: "Conjured Item" is treated as Conjured
TEST_F(GildedRoseTest, Conjured_PrefixMatch_ConjuredItem) {
    auto item = updateOnce("Conjured Item", 5, 10);
    EXPECT_EQ(8, item.quality);
}

// prefix matching: "Conjured Sword" is treated as Conjured
TEST_F(GildedRoseTest, Conjured_PrefixMatch_ConjuredSword) {
    auto item = updateOnce("Conjured Sword", 5, 10);
    EXPECT_EQ(8, item.quality);
}

// bare "Conjured" name is treated as Conjured
TEST_F(GildedRoseTest, Conjured_ExactName_TreatedAsConjured) {
    auto item = updateOnce("Conjured", 5, 10);
    EXPECT_EQ(8, item.quality);
}

// lowercase "conjured" is NOT Conjured -- treated as Normal Item (-1)
TEST_F(GildedRoseTest, Conjured_LowercaseName_TreatedAsNormalItem) {
    auto item = updateOnce("conjured mana cake", 5, 10);
    EXPECT_EQ(9, item.quality);
}

// "ConjuredItem" (no space) still matches prefix -> ConjuredUpdater (-2)
TEST_F(GildedRoseTest, Conjured_PrefixMatch_ConjuredItemNoSpace) {
    auto item = updateOnce("ConjuredItem", 5, 10);
    EXPECT_EQ(8, item.quality);
}

// multi-update: verify transition across sell date boundary
TEST_F(GildedRoseTest, Conjured_MultiUpdate_TransitionAcrossSellDate) {
    vector<Item> items = { { "Conjured Mana Cake", 1, 10 } };
    GildedRose app(items);

    // day1: sellIn=1->0, quality=10->8 (-2)
    app.updateQuality();
    EXPECT_EQ(0, items[0].sellIn);
    EXPECT_EQ(8, items[0].quality);

    // day2: sellIn=0->-1, quality=8->4 (-4)
    app.updateQuality();
    EXPECT_EQ(-1, items[0].sellIn);
    EXPECT_EQ(4, items[0].quality);
}

// ------------------------------------------------------------
// Multiple items -- independence verification
// ------------------------------------------------------------

TEST_F(GildedRoseTest, MultipleItems_UpdatedIndependently) {
    vector<Item> items = {
        { "Normal Item",                                    5, 10 },
        { "Aged Brie",                                      5, 10 },
        { "Sulfuras, Hand of Ragnaros",                     5, 80 },
        { "Backstage passes to a TAFKAL80ETC concert",      5, 10 },
        { "Conjured Mana Cake",                             5, 10 },
    };
    GildedRose app(items);
    app.updateQuality();

    EXPECT_EQ(9,  items[0].quality);  // Normal: -1
    EXPECT_EQ(11, items[1].quality);  // Aged Brie: +1
    EXPECT_EQ(80, items[2].quality);  // Sulfuras: unchanged
    EXPECT_EQ(13, items[3].quality);  // Backstage (5 days): +3
    EXPECT_EQ(8,  items[4].quality);  // Conjured: -2
}

// two Normal items do not affect each other
TEST_F(GildedRoseTest, MultipleItems_TwoNormalItems_DoNotAffectEachOther) {
    vector<Item> items = {
        { "Normal Item", 5, 10 },
        { "Normal Item", 5, 10 },
    };
    GildedRose app(items);
    app.updateQuality();

    EXPECT_EQ(9, items[0].quality);
    EXPECT_EQ(9, items[1].quality);
    EXPECT_EQ(4, items[0].sellIn);
    EXPECT_EQ(4, items[1].sellIn);
}
