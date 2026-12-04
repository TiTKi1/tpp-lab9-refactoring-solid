#pragma once

#include "library/Book.h"

#include <ostream>
#include <vector>

namespace library {

// Відображення книг (раніше – Book::display() та Library::displayBooks()).
// Формат виведення змінюється в одному місці, не зачіпаючи ні сутність Book,
// ні логіку каталогу (SRP).
class BookPrinter
{
public:
    void print(const Book& book, std::ostream& out) const;
    void printAll(const std::vector<Book>& books, std::ostream& out) const;
};

} // namespace library
