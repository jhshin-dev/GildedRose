#include "gilded_rose.h"

using std::vector;
using std::string;

GildedRose::GildedRose(vector<Item>& items) : items(items)
{
}

void GildedRose::updateQuality()
{
    for (auto& item : items)
    {
        const bool isAgedBrie      = item.name == "Aged Brie";
        const bool isBackstagePass = item.name == "Backstage passes to a TAFKAL80ETC concert";
        const bool isSulfuras      = item.name == "Sulfuras, Hand of Ragnaros";

        if (!isAgedBrie && !isBackstagePass)
        {
            if (item.quality > 0)
            {
                if (!isSulfuras)
                {
                    item.quality = item.quality - 1;
                }
            }
        }
        else
        {
            if (item.quality < 50)
            {
                item.quality = item.quality + 1;

                if (isBackstagePass)
                {
                    if (item.sellIn < 11)
                    {
                        if (item.quality < 50)
                        {
                            item.quality = item.quality + 1;
                        }
                    }

                    if (item.sellIn < 6)
                    {
                        if (item.quality < 50)
                        {
                            item.quality = item.quality + 1;
                        }
                    }
                }
            }
        }

        if (!isSulfuras)
        {
            item.sellIn = item.sellIn - 1;
        }

        if (item.sellIn < 0)
        {
            if (!isAgedBrie)
            {
                if (!isBackstagePass)
                {
                    if (item.quality > 0)
                    {
                        if (!isSulfuras)
                        {
                            item.quality = item.quality - 1;
                        }
                    }
                }
                else
                {
                    item.quality = 0;
                }
            }
            else
            {
                if (item.quality < 50)
                {
                    item.quality = item.quality + 1;
                }
            }
        }
    }
}
