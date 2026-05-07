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
// Foo (기존 smoke test)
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
    ASSERT_TRUE(f.is_open()) << "docs/golden_master.txt not found — run from project root";
    std::string expected((std::istreambuf_iterator<char>(f)),
                          std::istreambuf_iterator<char>());
    expected.erase(std::remove(expected.begin(), expected.end(), '\r'), expected.end());

    EXPECT_EQ(expected, oss.str());
}

// ------------------------------------------------------------
// Normal Item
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
// Aged Brie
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
// Sulfuras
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
// Backstage Passes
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
// Conjured (Phase 4에서 활성화)
// ------------------------------------------------------------

TEST_F(GildedRoseTest, DISABLED_Conjured_QualityDecreasesBy2) {
    auto item = updateOnce("Conjured Mana Cake", 5, 10);
    EXPECT_EQ(8, item.quality);
}

TEST_F(GildedRoseTest, DISABLED_Conjured_QualityDegradesTwiceAsFastAfterSellDate) {
    auto item = updateOnce("Conjured Mana Cake", 0, 10);
    EXPECT_EQ(6, item.quality);
}

TEST_F(GildedRoseTest, DISABLED_Conjured_QualityNeverNegative) {
    auto item = updateOnce("Conjured Mana Cake", 5, 1);
    EXPECT_EQ(0, item.quality);
}
