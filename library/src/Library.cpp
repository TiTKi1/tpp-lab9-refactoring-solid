#include "library/Library.h"

namespace library {

Library::Library(IBookRepository& repository, INotifier& notifier)
    : repository_(repository), notifier_(notifier)
{
}

void Library::addBook(const Book& book)
{
    repository_.save(book);
    notifier_.notifyBookAdded(book);
}

std::vector<Book> Library::books() const
{
    return repository_.findAll();
}

} // namespace library
