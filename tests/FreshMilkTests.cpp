// Тести індивідуального розширення "Fresh Milk".

#include "gildedrose/GildedRose.h"
#include "FreshMilkUpdater.h"
#include "GildedRoseLegacy.h"

#include <gtest/gtest.h>

#include <vector>

using gildedrose::extension::kFreshMilk;

namespace {

Item afterOneDay(Item item)
{
    std::vector<Item> items{item};
    gildedrose::GildedRose app(items, gildedrose::extension::makeRegistryWithFreshMilk());
    app.updateQuality();
    return items[0];
}

} // namespace

// Правила 1–2: SellIn -1; поки після зменшення SellIn >= 3 – Quality -2.
TEST(FreshMilkTest, DegradesByTwoWhileFresh)
{
    const Item item = afterOneDay({kFreshMilk, 10, 20});
    EXPECT_EQ(item.sellIn, 9);
    EXPECT_EQ(item.quality, 18);
    EXPECT_EQ(afterOneDay({kFreshMilk, 4, 20}).quality, 18); // межа: SellIn стає 3
}

// Правило 3: останні дні терміну (0 <= SellIn < 3) – Quality -3.
TEST(FreshMilkTest, DegradesByThreeInLastDays)
{
    EXPECT_EQ(afterOneDay({kFreshMilk, 3, 20}).quality, 17); // SellIn стає 2
    EXPECT_EQ(afterOneDay({kFreshMilk, 1, 20}).quality, 17); // SellIn стає 0
}

// Правило 4: після завершення терміну товар зіпсований – Quality = 0.
TEST(FreshMilkTest, SpoilsAfterSellDate)
{
    EXPECT_EQ(afterOneDay({kFreshMilk, 0, 20}).quality, 0);
    EXPECT_EQ(afterOneDay({kFreshMilk, -2, 5}).quality, 0);
}

// Правило 5: Quality не стає від'ємною.
TEST(FreshMilkTest, QualityIsNeverNegative)
{
    EXPECT_EQ(afterOneDay({kFreshMilk, 10, 1}).quality, 0);
    EXPECT_EQ(afterOneDay({kFreshMilk, 2, 2}).quality, 0);
}

// Повний життєвий цикл: 20 -> 18 -> 15 -> 12 -> 9 -> 0.
TEST(FreshMilkTest, FullLifecycle)
{
    std::vector<Item> items{{kFreshMilk, 4, 20}};
    gildedrose::GildedRose app(items, gildedrose::extension::makeRegistryWithFreshMilk());
    const std::vector<int> expected{18, 15, 12, 9, 0};
    for (int expectedQuality : expected)
    {
        app.updateQuality();
        EXPECT_EQ(items[0].quality, expectedQuality) << "sellIn=" << items[0].sellIn;
    }
}

// Розширення ізольоване: без реєстрації правило не діє (товар звичайний),
// а стандартні товари з розширеним реєстром поводяться як у початковому коді.
TEST(FreshMilkIntegrationTest, ExtensionDoesNotAffectExistingRules)
{
    std::vector<Item> plain{{kFreshMilk, 10, 20}};
    gildedrose::GildedRose standardApp(plain);
    standardApp.updateQuality();
    EXPECT_EQ(plain[0].quality, 19);

    const std::vector<Item> fixture{{"Elixir of the Mongoose", 5, 7},
                                    {"Aged Brie", 2, 0},
                                    {"Sulfuras, Hand of Ragnaros", 0, 80},
                                    {"Backstage passes to a TAFKAL80ETC concert", 11, 30}};
    std::vector<Item> before = fixture;
    std::vector<Item> after = fixture;
    legacy::GildedRose legacyApp(before);
    gildedrose::GildedRose extendedApp(after, gildedrose::extension::makeRegistryWithFreshMilk());
    for (int day = 0; day < 15; ++day)
    {
        legacyApp.updateQuality();
        extendedApp.updateQuality();
    }
    for (std::size_t i = 0; i < fixture.size(); ++i)
    {
        EXPECT_EQ(after[i].sellIn, before[i].sellIn) << after[i].name;
        EXPECT_EQ(after[i].quality, before[i].quality) << after[i].name;
    }
}
