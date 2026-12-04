#pragma once

// ІНДИВІДУАЛЬНЕ РОЗШИРЕННЯ: новий тип товару "Fresh Milk" (свіже молоко).
//
// Правила зміни якості (щоденне оновлення):
//   1. SellIn зменшується на 1.
//   2. Якщо після зменшення SellIn >= 3 – Quality зменшується на 2
//      (швидкопсувний товар псується вдвічі швидше за звичайний).
//   3. Якщо 0 <= SellIn < 3 (останні дні терміну) – Quality зменшується на 3.
//   4. Якщо SellIn < 0 (термін минув) – Quality = 0 (товар зіпсований і не
//      може бути проданий; на відміну від звичайних товарів, не "доживає").
//   5. Quality ніколи не стає від'ємною.
//
// Інтеграція: окремий клас-стратегія + реєстрація в UpdaterRegistry ззовні.
// Жоден наявний клас (GildedRose, UpdaterRegistry, інші стратегії, Item) для
// цього не змінювався.

#include "gildedrose/ItemUpdater.h"
#include "gildedrose/UpdaterRegistry.h"

#include <string>

namespace gildedrose::extension {

inline const std::string kFreshMilk = "Fresh Milk";

class FreshMilkUpdater final : public ItemUpdater
{
public:
    void update(Item& item) const override;
};

// Стандартні правила Kata + правило для "Fresh Milk".
UpdaterRegistry makeRegistryWithFreshMilk();

} // namespace gildedrose::extension
