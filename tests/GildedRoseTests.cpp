// Тести Gilded Rose.
//
// 1. GildedRoseRequirements – типізовані тести функціональних вимог Kata.
//    Кожен тест виконується ДВІЧІ: для початкової реалізації (Legacy) та для
//    реалізації після рефакторингу (Refactored). Так отримуємо результати
//    тестування "до" і "після" однаковим набором перевірок.
// 2. GoldenMaster – порівняння повного стану товарів обох реалізацій:
//    30 днів text-test фікстури Kata та перебір комбінацій
//    (назва × sellIn × quality).

#include "gildedrose/GildedRose.h"
#include "GildedRoseLegacy.h"

#include <gtest/gtest.h>

#include <string>
#include <type_traits>
#include <vector>

namespace {

const std::string kBrie = "Aged Brie";
const std::string kSulfuras = "Sulfuras, Hand of Ragnaros";
const std::string kPasses = "Backstage passes to a TAFKAL80ETC concert";

struct Legacy
{
    static void updateQuality(std::vector<Item>& items)
    {
        legacy::GildedRose app(items);
        app.updateQuality();
    }
};

struct Refactored
{
    static void updateQuality(std::vector<Item>& items)
    {
        gildedrose::GildedRose app(items);
        app.updateQuality();
    }
};

struct ImplementationNames
{
    template <class T>
    static std::string GetName(int)
    {
        return std::is_same_v<T, Legacy> ? "Legacy" : "Refactored";
    }
};

template <class Impl>
class GildedRoseRequirements : public ::testing::Test
{
protected:
    static Item afterOneDay(Item item)
    {
        std::vector<Item> items{item};
        Impl::updateQuality(items);
        return items[0];
    }
};

using Implementations = ::testing::Types<Legacy, Refactored>;
TYPED_TEST_SUITE(GildedRoseRequirements, Implementations, ImplementationNames);

bool sameState(const std::vector<Item>& a, const std::vector<Item>& b)
{
    if (a.size() != b.size())
    {
        return false;
    }
    for (std::size_t i = 0; i < a.size(); ++i)
    {
        if (a[i].name != b[i].name || a[i].sellIn != b[i].sellIn || a[i].quality != b[i].quality)
        {
            return false;
        }
    }
    return true;
}

} // namespace

// Вимога 1: звичайний товар щодня втрачає 1 одиницю якості, SellIn -1.
TYPED_TEST(GildedRoseRequirements, R1_NormalItemDegradesByOneEachDay)
{
    const Item item = TestFixture::afterOneDay({"+5 Dexterity Vest", 10, 20});
    EXPECT_EQ(item.sellIn, 9);
    EXPECT_EQ(item.quality, 19);
}

// Вимога 2: після завершення терміну – удвічі швидше.
TYPED_TEST(GildedRoseRequirements, R2_NormalItemDegradesTwiceAsFastAfterSellDate)
{
    EXPECT_EQ(TestFixture::afterOneDay({"Elixir of the Mongoose", 0, 10}).quality, 8);
    EXPECT_EQ(TestFixture::afterOneDay({"Elixir of the Mongoose", -3, 10}).quality, 8);
    EXPECT_EQ(TestFixture::afterOneDay({"Elixir of the Mongoose", 1, 10}).quality, 9); // межа
}

// Вимога 3: якість не буває від'ємною.
TYPED_TEST(GildedRoseRequirements, R3_QualityIsNeverNegative)
{
    EXPECT_EQ(TestFixture::afterOneDay({"Elixir of the Mongoose", 5, 0}).quality, 0);
    EXPECT_EQ(TestFixture::afterOneDay({"Elixir of the Mongoose", 0, 1}).quality, 0);
}

// Вимога 4: Aged Brie з часом покращується (+2 після терміну, як у Kata).
TYPED_TEST(GildedRoseRequirements, R4_AgedBrieIncreasesInQuality)
{
    EXPECT_EQ(TestFixture::afterOneDay({kBrie, 2, 0}).quality, 1);
    EXPECT_EQ(TestFixture::afterOneDay({kBrie, 0, 10}).quality, 12);
    EXPECT_EQ(TestFixture::afterOneDay({kBrie, 2, 0}).sellIn, 1);
}

// Вимога 5: якість не перевищує 50.
TYPED_TEST(GildedRoseRequirements, R5_QualityNeverExceedsFifty)
{
    EXPECT_EQ(TestFixture::afterOneDay({kBrie, 5, 50}).quality, 50);
    EXPECT_EQ(TestFixture::afterOneDay({kBrie, -1, 49}).quality, 50);
    EXPECT_EQ(TestFixture::afterOneDay({kPasses, 5, 49}).quality, 50);
    EXPECT_EQ(TestFixture::afterOneDay({kPasses, 10, 48}).quality, 50);
}

// Вимога 6: Sulfuras – якість 80, нічого не змінюється.
TYPED_TEST(GildedRoseRequirements, R6_SulfurasNeverChanges)
{
    for (int sellIn : {0, -1, 10})
    {
        const Item item = TestFixture::afterOneDay({kSulfuras, sellIn, 80});
        EXPECT_EQ(item.sellIn, sellIn);
        EXPECT_EQ(item.quality, 80);
    }
}

// Вимога 7: Backstage passes.
TYPED_TEST(GildedRoseRequirements, R7_BackstagePassesIncreaseTowardsConcert)
{
    EXPECT_EQ(TestFixture::afterOneDay({kPasses, 15, 20}).quality, 21); // > 10 днів: +1
    EXPECT_EQ(TestFixture::afterOneDay({kPasses, 11, 20}).quality, 21); // межа 11: +1
    EXPECT_EQ(TestFixture::afterOneDay({kPasses, 10, 20}).quality, 22); // <= 10: +2
    EXPECT_EQ(TestFixture::afterOneDay({kPasses, 6, 20}).quality, 22);  // межа 6: +2
    EXPECT_EQ(TestFixture::afterOneDay({kPasses, 5, 20}).quality, 23);  // <= 5: +3
    EXPECT_EQ(TestFixture::afterOneDay({kPasses, 1, 20}).quality, 23);
    EXPECT_EQ(TestFixture::afterOneDay({kPasses, 0, 20}).quality, 0);   // після концерту
}

// Невідомі назви (зокрема "Conjured Mana Cake") – як звичайний товар.
TYPED_TEST(GildedRoseRequirements, UnknownItemBehavesAsNormal)
{
    const Item item = TestFixture::afterOneDay({"Conjured Mana Cake", 3, 6});
    EXPECT_EQ(item.sellIn, 2);
    EXPECT_EQ(item.quality, 5);
}

// Еталонне порівняння: 30 днів text-test фікстури Kata.
TEST(GoldenMaster, TextTestFixtureThirtyDaysIdentical)
{
    const std::vector<Item> fixture{
        {"+5 Dexterity Vest", 10, 20},
        {kBrie, 2, 0},
        {"Elixir of the Mongoose", 5, 7},
        {kSulfuras, 0, 80},
        {kSulfuras, -1, 80},
        {kPasses, 15, 20},
        {kPasses, 10, 49},
        {kPasses, 5, 49},
        {"Conjured Mana Cake", 3, 6},
    };
    std::vector<Item> before = fixture;
    std::vector<Item> after = fixture;
    legacy::GildedRose legacyApp(before);
    gildedrose::GildedRose refactoredApp(after);

    for (int day = 1; day <= 30; ++day)
    {
        legacyApp.updateQuality();
        refactoredApp.updateQuality();
        ASSERT_TRUE(sameState(before, after)) << "розбіжність на день " << day;
    }
}

// Еталонне порівняння: усі комбінації назва × sellIn ∈ [-5; 15] ×
// quality ∈ [-1; 52] та 80, по 3 дні оновлення.
TEST(GoldenMaster, ExhaustiveCombinationsIdentical)
{
    const std::vector<std::string> names{"Elixir of the Mongoose", kBrie, kSulfuras, kPasses,
                                         "Conjured Mana Cake"};
    std::vector<int> qualities;
    for (int q = -1; q <= 52; ++q)
    {
        qualities.push_back(q);
    }
    qualities.push_back(80);

    int compared = 0;
    for (const auto& name : names)
    {
        for (int sellIn = -5; sellIn <= 15; ++sellIn)
        {
            for (int quality : qualities)
            {
                std::vector<Item> before{{name, sellIn, quality}};
                std::vector<Item> after = before;
                for (int day = 0; day < 3; ++day)
                {
                    Legacy::updateQuality(before);
                    Refactored::updateQuality(after);
                    ASSERT_TRUE(sameState(before, after))
                        << name << " sellIn=" << sellIn << " quality=" << quality;
                }
                ++compared;
            }
        }
    }
    EXPECT_EQ(compared, 5 * 21 * 55);
}
