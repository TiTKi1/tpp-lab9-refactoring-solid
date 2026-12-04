#include "gildedrose/ItemUpdater.h"

#include <algorithm>

namespace gildedrose {

namespace {

bool hasExpired(const Item& item)
{
    return item.sellIn < 0;
}

} // namespace

// Як і в початковому коді, якість змінюється лише в межах [0; 50]: значення,
// що вже перебуває за межами (наприклад, 80 у Sulfuras), не "обрізається".
void increaseQuality(Item& item, int amount)
{
    if (item.quality < kMaxQuality)
    {
        item.quality = std::min(kMaxQuality, item.quality + amount);
    }
}

void decreaseQuality(Item& item, int amount)
{
    if (item.quality > 0)
    {
        item.quality = std::max(0, item.quality - amount);
    }
}

void NormalItemUpdater::update(Item& item) const
{
    --item.sellIn;
    decreaseQuality(item, hasExpired(item) ? 2 : 1);
}

void AgedBrieUpdater::update(Item& item) const
{
    --item.sellIn;
    increaseQuality(item, hasExpired(item) ? 2 : 1);
}

void SulfurasUpdater::update(Item& /*item*/) const
{
    // Легендарний товар: нічого не змінюється.
}

void BackstagePassUpdater::update(Item& item) const
{
    // Приріст визначається кількістю днів ДО концерту (до зменшення sellIn),
    // як у початковій реалізації.
    int increase = 1;
    if (item.sellIn <= 10)
    {
        ++increase;
    }
    if (item.sellIn <= 5)
    {
        ++increase;
    }
    increaseQuality(item, increase);

    --item.sellIn;
    if (hasExpired(item))
    {
        item.quality = 0;
    }
}

} // namespace gildedrose
