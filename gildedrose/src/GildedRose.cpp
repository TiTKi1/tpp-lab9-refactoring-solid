#include "gildedrose/GildedRose.h"

#include <utility>

namespace gildedrose {

GildedRose::GildedRose(std::vector<Item> & items)
    : GildedRose(items, UpdaterRegistry::withStandardRules())
{
}

GildedRose::GildedRose(std::vector<Item> & items, UpdaterRegistry registry)
    : items(items), registry_(std::move(registry))
{
}

void GildedRose::updateQuality()
{
    for (Item& item : items)
    {
        registry_.updaterFor(item.name).update(item);
    }
}

} // namespace gildedrose
