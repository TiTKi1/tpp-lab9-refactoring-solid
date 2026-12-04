#pragma once

#include "library/Book.h"
#include "library/IBookRepository.h"
#include "library/INotifier.h"

#include <vector>

namespace library {

// Логіка каталогу бібліотеки. Залежності (сховище та сповіщення) передаються
// через конструктор як абстракції (Dependency Injection, DIP): заміна способу
// збереження або каналу сповіщення не потребує змін у цьому класі (OCP).
class Library
{
public:
    Library(IBookRepository& repository, INotifier& notifier);

    // Додає книгу до каталогу: зберігає її та повідомляє про надходження
    // (той самий порядок дій, що й у початковій реалізації).
    void addBook(const Book& book);

    std::vector<Book> books() const;

private:
    IBookRepository& repository_;
    INotifier& notifier_;
};

} // namespace library
