#include "gilded_rose.h"

using std::vector;
using std::string;

GildedRose::GildedRose(vector<Item>& items) : items(items)
{
}

static int clampQuality(int quality)
{
    if (quality < 0)  return 0;
    if (quality > 50) return 50;
    return quality;
}

static void updateNormal(Item& item)
{
    item.quality = clampQuality(item.quality - 1);
    item.sellIn--;
    if (item.sellIn < 0)
        item.quality = clampQuality(item.quality - 1);
}

static void updateAgedBrie(Item& item)
{
    item.quality = clampQuality(item.quality + 1);
    item.sellIn--;
    if (item.sellIn < 0)
        item.quality = clampQuality(item.quality + 1);
}

static void updateSulfuras(Item& /*item*/)
{
    // sellIn과 quality 변화 없음
}

static void updateBackstagePass(Item& item)
{
    item.quality = clampQuality(item.quality + 1);
    if (item.sellIn <= 10)
        item.quality = clampQuality(item.quality + 1);
    if (item.sellIn <= 5)
        item.quality = clampQuality(item.quality + 1);

    item.sellIn--;

    if (item.sellIn < 0)
        item.quality = 0;
}

void GildedRose::updateQuality()
{
    for (auto& item : items)
    {
        if      (item.name == "Aged Brie")                                  updateAgedBrie(item);
        else if (item.name == "Sulfuras, Hand of Ragnaros")                 updateSulfuras(item);
        else if (item.name == "Backstage passes to a TAFKAL80ETC concert")  updateBackstagePass(item);
        else                                                                updateNormal(item);
    }
}
