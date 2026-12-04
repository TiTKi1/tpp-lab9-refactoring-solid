#include "library/Repositories.h"

namespace library {

void InMemoryBookRepository::save(const Book& book)
{
    books_.push_back(book);
}

std::vector<Book> InMemoryBookRepository::findAll() const
{
    return books_;
}

DatabaseBookRepository::DatabaseBookRepository(std::ostream& log)
    : log_(log)
{
}

void DatabaseBookRepository::save(const Book& book)
{
    log_ << "Saving book to database..." << '\n';
    rows_.push_back(book);
}

std::vector<Book> DatabaseBookRepository::findAll() const
{
    return rows_;
}

} // namespace library
