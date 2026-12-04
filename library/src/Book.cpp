#include "library/Book.h"

#include <utility>

namespace library {

Book::Book(std::string title, std::string author)
    : title_(std::move(title)), author_(std::move(author))
{
}

const std::string& Book::title() const noexcept
{
    return title_;
}

const std::string& Book::author() const noexcept
{
    return author_;
}

} // namespace library
