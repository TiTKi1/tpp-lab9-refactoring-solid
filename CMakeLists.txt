cmake_minimum_required(VERSION 3.21)

project(RefactoringSolidLab9 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    # C4458: параметри конструктора Item мають ті самі імена, що й поля.
    # Клас Item за умовою Kata змінювати не можна, тому попередження вимкнено.
    add_compile_options(/utf-8 /W4 /wd4458)
endif()

# ---------------------------------------------------------------------------
# 1. Система управління бібліотекою
# ---------------------------------------------------------------------------
# Початковий код з мінімальним виправленням const (еталон поведінки).
add_executable(LibraryLegacy library/legacy/library_legacy.cpp)

# Після рефакторингу.
add_library(LibraryCore STATIC
    library/src/Book.cpp
    library/src/Repositories.cpp
    library/src/Notifiers.cpp
    library/src/BookPrinter.cpp
    library/src/Library.cpp
)
target_include_directories(LibraryCore PUBLIC library/include)

add_executable(LibraryDemo library/demo/main.cpp)
target_link_libraries(LibraryDemo PRIVATE LibraryCore)

# ---------------------------------------------------------------------------
# 2. Kata Gilded Rose
# ---------------------------------------------------------------------------
# Початкова реалізація Kata (тіло updateQuality() без змін).
add_library(GildedRoseLegacy STATIC gildedrose/legacy/GildedRoseLegacy.cpp)
target_include_directories(GildedRoseLegacy PUBLIC gildedrose/include gildedrose/legacy)
if(MSVC)
    # C4018: порівняння int < size_t в оригінальному циклі Kata – код
    # збережено дослівно як еталон.
    target_compile_options(GildedRoseLegacy PRIVATE /wd4018)
endif()

# Після рефакторингу + індивідуальне розширення "Fresh Milk".
add_library(GildedRoseCore STATIC
    gildedrose/src/ItemUpdaters.cpp
    gildedrose/src/UpdaterRegistry.cpp
    gildedrose/src/GildedRose.cpp
    gildedrose/extension/FreshMilkUpdater.cpp
)
target_include_directories(GildedRoseCore PUBLIC gildedrose/include gildedrose/extension)

add_executable(GildedRoseTextTest gildedrose/demo/texttest.cpp)
target_link_libraries(GildedRoseTextTest PRIVATE GildedRoseCore GildedRoseLegacy)

# ---------------------------------------------------------------------------
# 3. Модульні тести (GoogleTest через vcpkg, запуск через CTest)
# ---------------------------------------------------------------------------
find_package(GTest CONFIG REQUIRED)
enable_testing()

add_executable(Lab9Tests
    tests/LibraryTests.cpp
    tests/GildedRoseTests.cpp
    tests/FreshMilkTests.cpp
)
target_link_libraries(Lab9Tests PRIVATE LibraryCore GildedRoseCore GildedRoseLegacy GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(Lab9Tests)

# ---------------------------------------------------------------------------
# Початковий код бібліотеки дослівно – не компілюється (для аналізу).
# ---------------------------------------------------------------------------
option(LAB9_BUILD_BROKEN "Build the verbatim (non-compiling) initial library code" OFF)
if(LAB9_BUILD_BROKEN)
    add_executable(LibraryOriginal library/legacy/library_original.cpp)
endif()
