// Модульні тести системи управління бібліотекою після рефакторингу.
// Тестові двійники (fake) підставляються замість сховища та сповіщення –
// це можливо лише завдяки залежності Library від абстракцій (DIP).

#include "library/BookPrinter.h"
#include "library/Library.h"
#include "library/Notifiers.h"
#include "library/Repositories.h"

#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <vector>

using namespace library;

namespace {

class FakeRepository final : public IBookRepository
{
public:
    void save(const Book& book) override
    {
        saved.push_back(book);
        events->push_back("save:" + book.title());
    }
    std::vector<Book> findAll() const override { return saved; }

    std::vector<Book> saved;
    std::vector<std::string>* events = nullptr;
};

class FakeNotifier final : public INotifier
{
public:
    void notifyBookAdded(const Book& book) override
    {
        notified.push_back(book);
        events->push_back("notify:" + book.title());
    }

    std::vector<Book> notified;
    std::vector<std::string>* events = nullptr;
};

} // namespace

TEST(BookTest, EncapsulatesTitleAndAuthor)
{
    const Book book("Dune", "Frank Herbert");
    EXPECT_EQ(book.title(), "Dune");
    EXPECT_EQ(book.author(), "Frank Herbert");
}

TEST(LibraryTest, AddBookSavesThenNotifiesExactlyOnce)
{
    std::vector<std::string> events;
    FakeRepository repository;
    FakeNotifier notifier;
    repository.events = &events;
    notifier.events = &events;
    Library catalog(repository, notifier);

    catalog.addBook(Book("Dune", "Frank Herbert"));

    ASSERT_EQ(repository.saved.size(), 1u);
    ASSERT_EQ(notifier.notified.size(), 1u);
    EXPECT_EQ(notifier.notified[0], Book("Dune", "Frank Herbert"));
    // Порядок дій збережено: спочатку збереження, потім сповіщення.
    EXPECT_EQ(events, (std::vector<std::string>{"save:Dune", "notify:Dune"}));
}

TEST(LibraryTest, BooksAreReadFromRepository)
{
    std::vector<std::string> events;
    FakeRepository repository;
    FakeNotifier notifier;
    repository.events = &events;
    notifier.events = &events;
    Library catalog(repository, notifier);

    catalog.addBook(Book("A", "1"));
    catalog.addBook(Book("B", "2"));

    EXPECT_EQ(catalog.books(), (std::vector<Book>{Book("A", "1"), Book("B", "2")}));
}

TEST(BookPrinterTest, UsesInitialOutputFormat)
{
    std::ostringstream out;
    BookPrinter{}.print(Book("Dune", "Frank Herbert"), out);
    EXPECT_EQ(out.str(), "Title: Dune, Author: Frank Herbert\n");
}

// Збереження функціональності: виведення рефакторингової системи в
// початковій конфігурації збігається з виведенням початкової програми.
TEST(LibraryBehaviourTest, OutputMatchesInitialProgram)
{
    std::ostringstream out;
    DatabaseBookRepository repository(out);
    EmailNotifier notifier(out);
    Library catalog(repository, notifier);

    catalog.addBook(Book("The Catcher in the Rye", "J.D. Salinger"));
    catalog.addBook(Book("To Kill a Mockingbird", "Harper Lee"));
    BookPrinter{}.printAll(catalog.books(), out);

    const std::string expected =
        "Saving book to database...\n"
        "Sending email notification about the new book...\n"
        "Saving book to database...\n"
        "Sending email notification about the new book...\n"
        "Title: The Catcher in the Rye, Author: J.D. Salinger\n"
        "Title: To Kill a Mockingbird, Author: Harper Lee\n";
    EXPECT_EQ(out.str(), expected);
}

// Заміна реалізацій без змін у Library.
TEST(LibraryBehaviourTest, NotifierAndRepositoryAreReplaceable)
{
    std::ostringstream out;
    InMemoryBookRepository repository;
    SmsNotifier notifier(out);
    Library catalog(repository, notifier);

    catalog.addBook(Book("1984", "George Orwell"));

    EXPECT_EQ(out.str(), "Sending SMS notification: new book \"1984\"\n");
    EXPECT_EQ(catalog.books().size(), 1u);
}
