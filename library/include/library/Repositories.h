#pragma once

#include "library/IBookRepository.h"

#include <ostream>
#include <vector>

namespace library {

// Сховище в оперативній пам'яті (без побічних ефектів виведення).
class InMemoryBookRepository final : public IBookRepository
{
public:
    void save(const Book& book) override;
    std::vector<Book> findAll() const override;

private:
    std::vector<Book> books_;
};

// Імітація збереження в базу даних: відтворює поведінку початкового
// Book::saveToDatabase() ("Saving book to database..."). Потік виведення
// передається через конструктор, що дозволяє перевіряти поведінку в тестах.
class DatabaseBookRepository final : public IBookRepository
{
public:
    explicit DatabaseBookRepository(std::ostream& log);

    void save(const Book& book) override;
    std::vector<Book> findAll() const override;

private:
    std::ostream& log_;
    std::vector<Book> rows_;
};

} // namespace library
