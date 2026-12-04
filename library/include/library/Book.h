#pragma once

#include <string>

namespace library {

// Сутність "книга": лише дані предметної області.
// Поля закриті (інкапсуляція), доступ – через константні методи. Виведення,
// збереження та сповіщення винесено в окремі класи (SRP).
class Book
{
public:
    Book(std::string title, std::string author);

    const std::string& title() const noexcept;
    const std::string& author() const noexcept;

    bool operator==(const Book&) const = default;

private:
    std::string title_;
    std::string author_;
};

} // namespace library
