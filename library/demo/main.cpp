// Демонстрація системи управління бібліотекою після рефакторингу.
//
// Частина 1 відтворює початковий сценарій (збереження в "БД" та email) – її
// виведення збігається з виведенням LibraryLegacy.exe.
// Частина 2 показує заміну сховища та каналу сповіщення БЕЗ змін у Library.

#include "library/BookPrinter.h"
#include "library/Library.h"
#include "library/Notifiers.h"
#include "library/Repositories.h"

#include <cstring>
#include <iostream>

using namespace library;

void runOriginalScenario()
{
    DatabaseBookRepository repository(std::cout);
    EmailNotifier notifier(std::cout);
    Library libraryCatalog(repository, notifier);

    libraryCatalog.addBook(Book("The Catcher in the Rye", "J.D. Salinger"));
    libraryCatalog.addBook(Book("To Kill a Mockingbird", "Harper Lee"));

    BookPrinter{}.printAll(libraryCatalog.books(), std::cout);
}

void runAlternativeComposition()
{
    InMemoryBookRepository repository;   // інше сховище
    SmsNotifier notifier(std::cout);      // інший канал сповіщення
    Library libraryCatalog(repository, notifier);

    libraryCatalog.addBook(Book("1984", "George Orwell"));
    libraryCatalog.addBook(Book("Kobzar", "Taras Shevchenko"));

    BookPrinter{}.printAll(libraryCatalog.books(), std::cout);
}

int main(int argc, char** argv)
{
    // З ключем --original виводиться лише початковий сценарій (для
    // порівняння з LibraryLegacy.exe командою fc).
    const bool originalOnly = argc > 1 && std::strcmp(argv[1], "--original") == 0;

    if (!originalOnly)
    {
        std::cout << "=== 1. Initial scenario: DatabaseBookRepository + EmailNotifier ===\n";
    }
    runOriginalScenario();

    if (!originalOnly)
    {
        std::cout << "\n=== 2. Same Library with InMemoryBookRepository + SmsNotifier ===\n";
        runAlternativeComposition();
    }
    return 0;
}
