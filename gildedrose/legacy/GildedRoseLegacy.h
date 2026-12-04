#pragma once

// Початкова реалізація GildedRose з Kata (cpp/src/GildedRose.h, коміт 73a51ef).
// Єдина адаптація: клас поміщено в простір імен legacy, щоб у тестах його
// можна було запускати поруч із рефакторинговою версією; клас Item винесено
// в спільний заголовок gildedrose/Item.h без змін.

#include "gildedrose/Item.h"

#include <vector>

namespace legacy {

class GildedRose
{
public:
    std::vector<Item> & items;
    GildedRose(std::vector<Item> & items);

    void updateQuality();
};

} // namespace legacy
