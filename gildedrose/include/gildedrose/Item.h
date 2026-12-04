#pragma once

#include <string>

// Початкове представлення класу Item з Gilded Rose Refactoring Kata
// (emilybache/GildedRose-Refactoring-Kata, cpp/src/GildedRose.h) – залишено
// без змін відповідно до обмеження умови. Клас спільний для початкової
// (legacy) та рефакторингової реалізацій.
class Item
{
public:
    std::string name;
    int sellIn;
    int quality;
    Item(std::string name, int sellIn, int quality) : name(name), sellIn(sellIn), quality(quality)
    {}
};
