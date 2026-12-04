#pragma once

#include "gildedrose/ItemUpdater.h"

#include <map>
#include <memory>
#include <string>

namespace gildedrose {

// Відповідність "назва товару -> правило оновлення". Замінює ланцюги
// порівнянь name != "..." у початковому коді. Невідомі назви обробляються
// правилом звичайного товару (як і в початковій реалізації).
class UpdaterRegistry
{
public:
    UpdaterRegistry();

    // Реєстр із правилами, визначеними умовою Kata.
    static UpdaterRegistry withStandardRules();

    // Додає або замінює правило для товару з указаною назвою. Дає змогу
    // розширювати систему ззовні, не змінюючи наявні класи (OCP).
    UpdaterRegistry& registerUpdater(const std::string& itemName, std::unique_ptr<ItemUpdater> updater);

    const ItemUpdater& updaterFor(const std::string& itemName) const;

private:
    std::map<std::string, std::unique_ptr<ItemUpdater>, std::less<>> updaters_;
    std::unique_ptr<ItemUpdater> defaultUpdater_;
};

} // namespace gildedrose
