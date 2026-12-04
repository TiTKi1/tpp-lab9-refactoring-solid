#include "gildedrose/UpdaterRegistry.h"

#include <utility>

namespace gildedrose {

UpdaterRegistry::UpdaterRegistry()
    : defaultUpdater_(std::make_unique<NormalItemUpdater>())
{
}

UpdaterRegistry UpdaterRegistry::withStandardRules()
{
    UpdaterRegistry registry;
    registry.registerUpdater(names::kAgedBrie, std::make_unique<AgedBrieUpdater>())
        .registerUpdater(names::kSulfuras, std::make_unique<SulfurasUpdater>())
        .registerUpdater(names::kBackstagePasses, std::make_unique<BackstagePassUpdater>());
    return registry;
}

UpdaterRegistry& UpdaterRegistry::registerUpdater(const std::string& itemName,
                                                  std::unique_ptr<ItemUpdater> updater)
{
    updaters_[itemName] = std::move(updater);
    return *this;
}

const ItemUpdater& UpdaterRegistry::updaterFor(const std::string& itemName) const
{
    const auto it = updaters_.find(itemName);
    return it != updaters_.end() ? *it->second : *defaultUpdater_;
}

} // namespace gildedrose
