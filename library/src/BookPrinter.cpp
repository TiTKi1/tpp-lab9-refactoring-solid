#include "library/BookPrinter.h"

namespace library {

void BookPrinter::print(const Book& book, std::ostream& out) const
{
    out << "Title: " << book.title() << ", Author: " << book.author() << '\n';
}

void BookPrinter::printAll(const std::vector<Book>& books, std::ostream& out) const
{
    for (const Book& book : books)
    {
        print(book, out);
    }
}

} // namespace library
