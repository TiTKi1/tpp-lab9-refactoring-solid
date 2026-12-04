// Text-test фікстура Kata (cpp/test/cpp_texttest/GildedRoseTextTests.cc),
// адаптована для запуску обох реалізацій:
//   GildedRoseTextTest [legacy|refactored|fresh-milk] [days]
// legacy      – початкова реалізація (еталон "до рефакторингу");
// refactored  – реалізація після рефакторингу (виведення має збігатися);
// fresh-milk  – реалізація після рефакторингу з розширенням "Fresh Milk".

#include "gildedrose/GildedRose.h"
#include "GildedRoseLegacy.h"
#include "FreshMilkUpdater.h"

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace {

void print_item(Item& item)
{
    std::cout << item.name << ", " <<  item.sellIn << ", " << item.quality << '\n';
}

std::vector<Item> makeItems(bool withFreshMilk)
{
    std::vector<Item> items;

    items.push_back({"+5 Dexterity Vest", 10, 20});
    items.push_back({"Aged Brie", 2, 0});
    items.push_back({"Elixir of the Mongoose", 5, 7});
    items.push_back({"Sulfuras, Hand of Ragnaros", 0, 80});
    items.push_back({"Sulfuras, Hand of Ragnaros", -1, 80});
    items.push_back({"Backstage passes to a TAFKAL80ETC concert", 15, 20});
    items.push_back({"Backstage passes to a TAFKAL80ETC concert", 10, 49});
    items.push_back({"Backstage passes to a TAFKAL80ETC concert", 5, 49});

    // this Conjured item doesn't yet work properly
    items.push_back({"Conjured Mana Cake", 3, 6});

    if (withFreshMilk)
    {
        items.push_back({gildedrose::extension::kFreshMilk, 5, 20});
    }
    return items;
}

template <class App>
void run(App& app, std::vector<Item>& items, int days)
{
    std::cout << "OMGHAI!" << '\n';
    for (int day = 0; day <= days; day++)
    {
        std::cout << "-------- day " << day << " --------" << '\n';
        std::cout << "name, sellIn, quality" << '\n';
        for (auto& item : items)
        {
            print_item(item);
        }
        std::cout << '\n';
        app.updateQuality();
    }
}

} // namespace

int main(int argc, char** argv)
{
    const std::string mode = argc > 1 ? argv[1] : "refactored";
    const int days = argc > 2 ? std::atoi(argv[2]) : 30;

    if (mode == "legacy")
    {
        auto items = makeItems(false);
        legacy::GildedRose app(items);
        run(app, items, days);
    }
    else if (mode == "fresh-milk")
    {
        auto items = makeItems(true);
        gildedrose::GildedRose app(items, gildedrose::extension::makeRegistryWithFreshMilk());
        run(app, items, days);
    }
    else
    {
        auto items = makeItems(false);
        gildedrose::GildedRose app(items);
        run(app, items, days);
    }
    return 0;
}
