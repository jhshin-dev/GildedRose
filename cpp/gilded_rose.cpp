#include "gilded_rose.h"

using std::vector;
using std::string;

GildedRose::GildedRose(vector<Item>& items) : items(items)
{
}

// ------------------------------------------------------------
// Helpers
// ------------------------------------------------------------

static int clampQuality(int quality)
{
    if (quality < 0)  return 0;
    if (quality > 50) return 50;
    return quality;
}

// ------------------------------------------------------------
// ItemUpdater strategy interface
// ------------------------------------------------------------

struct ItemUpdater {
    virtual void update(Item& item) const = 0;
    virtual ~ItemUpdater() = default;
};

// ------------------------------------------------------------
// Concrete updaters
// ------------------------------------------------------------

struct NormalUpdater : ItemUpdater {
    void update(Item& item) const override {
        item.quality = clampQuality(item.quality - 1);
        item.sellIn--;
        if (item.sellIn < 0)
            item.quality = clampQuality(item.quality - 1);
    }
};

struct AgedBrieUpdater : ItemUpdater {
    void update(Item& item) const override {
        item.quality = clampQuality(item.quality + 1);
        item.sellIn--;
        if (item.sellIn < 0)
            item.quality = clampQuality(item.quality + 1);
    }
};

struct SulfurasUpdater : ItemUpdater {
    void update(Item& /*item*/) const override {}
};

struct BackstagePassUpdater : ItemUpdater {
    void update(Item& item) const override {
        item.quality = clampQuality(item.quality + 1);
        if (item.sellIn <= 10)
            item.quality = clampQuality(item.quality + 1);
        if (item.sellIn <= 5)
            item.quality = clampQuality(item.quality + 1);
        item.sellIn--;
        if (item.sellIn < 0)
            item.quality = 0;
    }
};

struct ConjuredUpdater : ItemUpdater {
    void update(Item& item) const override {
        item.quality = clampQuality(item.quality - 2);
        item.sellIn--;
        if (item.sellIn < 0)
            item.quality = clampQuality(item.quality - 2);
    }
};

// ------------------------------------------------------------
// Factory
// ------------------------------------------------------------

static const ItemUpdater& getUpdater(const string& name)
{
    static const NormalUpdater        normal;
    static const AgedBrieUpdater      agedBrie;
    static const SulfurasUpdater      sulfuras;
    static const BackstagePassUpdater backstagePass;
    static const ConjuredUpdater      conjured;

    if (name == "Aged Brie")                                  return agedBrie;
    if (name == "Sulfuras, Hand of Ragnaros")                 return sulfuras;
    if (name == "Backstage passes to a TAFKAL80ETC concert")  return backstagePass;
    if (name.rfind("Conjured", 0) == 0)                       return conjured;
    return normal;
}

// ------------------------------------------------------------
// GildedRose
// ------------------------------------------------------------

void GildedRose::updateQuality()
{
    for (auto& item : items)
        getUpdater(item.name).update(item);
}
