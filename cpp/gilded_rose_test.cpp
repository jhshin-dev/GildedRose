#include "gmock/gmock.h"
#include "gilded_rose.h"
#include <sstream>
#include <fstream>
#include <algorithm>

using std::vector;
using std::string;

TEST(GildedRoseTest, Foo) {
    //Arrange
    vector<Item> items;
    //items.push_back(Item("Foo", 0, 0));
    items.emplace_back("Foo", 0, 0);
    GildedRose app(items);

    //Act
    app.updateQuality();

    //Arrange
    EXPECT_EQ("Foo", app.items[0].name);
}

TEST(GildedRoseTest, GoldenMaster) {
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

