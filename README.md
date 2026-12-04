# Лабораторна робота №9. Рефакторинг програмного коду. Принципи SOLID

C++20, CMake, Visual Studio 2026, GoogleTest (vcpkg, CTest).

Робота містить обов'язковий рефакторинг системи управління бібліотекою та
Kata **Gilded Rose** з індивідуальним розширенням — новим типом товару
**Fresh Milk**.

## Структура

```
library/
  legacy/library_original.cpp   – початковий код дослівно (не компілюється: C2662)
  legacy/library_legacy.cpp     – той самий код + const (еталон поведінки "до")
  include/library, src/         – після рефакторингу (LibraryCore)
  demo/main.cpp                 – LibraryDemo
gildedrose/
  include/gildedrose/Item.h     – клас Item з Kata без змін
  legacy/                       – GildedRose::updateQuality() з Kata без змін
  include/gildedrose, src/      – після рефакторингу (GildedRoseCore)
  extension/FreshMilkUpdater.*  – індивідуальне розширення
  demo/texttest.cpp             – text-test фікстура Kata (legacy|refactored|fresh-milk)
tests/                          – Lab9Tests (30 тестів)
```

## Бібліотека: що змінено

| Проблема початкового коду | Рішення |
|---|---|
| `Book` зберігає дані, виводить їх, "зберігає в БД" і "надсилає email" (SRP) | `Book` – лише дані з закритими полями; `BookPrinter`, `IBookRepository`, `INotifier` |
| `Library` залежить від конкретних дій `Book` (DIP) | `Library(IBookRepository&, INotifier&)` – впровадження залежностей |
| Новий канал сповіщення/сховище вимагає змін `Book`/`Library` (OCP) | нова реалізація інтерфейсу (`SmsNotifier`, `InMemoryBookRepository`) |
| Публічні поля `title`, `author` | інкапсуляція: `title()`, `author()` |
| Код не компілюється (виклик неконстантних методів через `const Book&`) | const-коректні інтерфейси |

LSP та ISP у початковому коді прямо не порушуються (немає ієрархій та
інтерфейсів); нові інтерфейси зроблено вузькими (ISP), реалізації –
взаємозамінними (LSP, перевірено тестами з fake-об'єктами).

## Gilded Rose: що змінено

`updateQuality()` з глибоко вкладеними `if/else` та "магічними рядками"
замінено на стратегії `ItemUpdater` (`NormalItemUpdater`, `AgedBrieUpdater`,
`SulfurasUpdater`, `BackstagePassUpdater`), які вибирає `UpdaterRegistry`.
Клас `Item` і властивість `items` збережено за умовою Kata.

Збереження поведінки перевірено:
- типізованими тестами вимог R1–R7, що виконуються і для початкової, і для
  нової реалізації;
- golden master: 30 днів фікстури Kata та 5 775 комбінацій
  (назва × sellIn × quality) – стан ідентичний;
- `fc` виведення text-test фікстури обох реалізацій – без відмінностей.

## Розширення: Fresh Milk

SellIn −1 щодня; Quality −2, поки SellIn ≥ 3; −3 в останні дні
(0 ≤ SellIn < 3); 0 після завершення терміну; не < 0. Реалізовано окремим
класом `FreshMilkUpdater` і реєстрацією в `makeRegistryWithFreshMilk()` –
жоден наявний клас не змінювався.

## Збирання та запуск

```powershell
cmake --preset default
cmake --build --preset debug
ctest --preset debug
.\build\Debug\LibraryLegacy.exe
.\build\Debug\LibraryDemo.exe
.\build\Debug\GildedRoseTextTest.exe legacy 30
.\build\Debug\GildedRoseTextTest.exe refactored 30
.\build\Debug\GildedRoseTextTest.exe fresh-milk 6
```

Помилки компіляції дослівного початкового коду бібліотеки:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts\show_original_errors.ps1
```
