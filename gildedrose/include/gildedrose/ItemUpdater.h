#pragma once

#include "gildedrose/Item.h"

#include <string>

namespace gildedrose {

// Назви товарів зі спеціальними правилами (раніше – "магічні рядки",
// повторені в updateQuality() по кілька разів).
namespace names {
inline const std::string kAgedBrie = "Aged Brie";
inline const std::string kSulfuras = "Sulfuras, Hand of Ragnaros";
inline const std::string kBackstagePasses = "Backstage passes to a TAFKAL80ETC concert";
} // namespace names

inline constexpr int kMaxQuality = 50;

// Абстракція правила щоденного оновлення одного товару (патерн Strategy).
// Кожен тип товару має власну реалізацію з одною причиною для зміни (SRP);
// новий тип додається новим класом без зміни наявних (OCP). Усі реалізації
// взаємозамінні для GildedRose (LSP): контракт – змінити sellIn/quality
// згідно з правилами типу.
class ItemUpdater
{
public:
    virtual ~ItemUpdater() = default;
    virtual void update(Item& item) const = 0;
};

// Спільні операції над якістю з урахуванням меж (усунення дублювання
// перевірок quality > 0 / quality < 50).
void increaseQuality(Item& item, int amount);
void decreaseQuality(Item& item, int amount);

// Звичайний товар: -1 щодня, -2 після завершення терміну продажу, не < 0.
class NormalItemUpdater final : public ItemUpdater
{
public:
    void update(Item& item) const override;
};

// Aged Brie: +1 щодня, +2 після завершення терміну, не > 50.
class AgedBrieUpdater final : public ItemUpdater
{
public:
    void update(Item& item) const override;
};

// Sulfuras: легендарний товар – sellIn і quality не змінюються.
class SulfurasUpdater final : public ItemUpdater
{
public:
    void update(Item& item) const override;
};

// Backstage passes: +1 (>10 днів), +2 (≤10), +3 (≤5), 0 після концерту.
class BackstagePassUpdater final : public ItemUpdater
{
public:
    void update(Item& item) const override;
};

} // namespace gildedrose
