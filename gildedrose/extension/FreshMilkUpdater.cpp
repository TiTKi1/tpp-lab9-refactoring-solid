#include "FreshMilkUpdater.h"

#include <memory>

namespace gildedrose::extension {

void FreshMilkUpdater::update(Item& item) const
{
    --item.sellIn;

    if (item.sellIn < 0)
    {
        item.quality = 0;   // правило 4: зіпсований товар
        return;
    }

    constexpr int kLastDays = 3;
    decreaseQuality(item, item.sellIn < kLastDays ? 3 : 2);   // правила 2, 3, 5
}

UpdaterRegistry makeRegistryWithFreshMilk()
{
    UpdaterRegistry registry = UpdaterRegistry::withStandardRules();
    registry.registerUpdater(kFreshMilk, std::make_unique<FreshMilkUpdater>());
    return registry;
}

} // namespace gildedrose::extension
