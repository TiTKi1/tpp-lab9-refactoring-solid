#pragma once

#include "gildedrose/Item.h"
#include "gildedrose/UpdaterRegistry.h"

#include <vector>

namespace gildedrose {

// Рефакторингова версія GildedRose. Публічний інтерфейс Kata збережено:
// властивість items, конструктор GildedRose(std::vector<Item>&) та метод
// updateQuality(). Сам клас більше не знає правил окремих типів товарів –
// він лише делегує оновлення відповідній стратегії з реєстру (SRP, DIP).
class GildedRose
{
public:
    std::vector<Item> & items;

    // Стандартні правила Kata (сумісність із наявним кодом).
    explicit GildedRose(std::vector<Item> & items);

    // Правила передаються ззовні – зокрема з розширеннями.
    GildedRose(std::vector<Item> & items, UpdaterRegistry registry);

    void updateQuality();

private:
    UpdaterRegistry registry_;
};

} // namespace gildedrose
