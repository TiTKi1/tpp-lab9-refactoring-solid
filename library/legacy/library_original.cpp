// ПОЧАТКОВИЙ КОД системи управління бібліотекою з умови лабораторної роботи
// (без змін). Навмисно не компілюється: Library::addBook() отримує
// const Book& і викликає неконстантні методи saveToDatabase() та
// sendEmailNotification(), а displayBooks() викликає неконстантний display()
// для const auto& book (MSVC: error C2662). Збирається лише з опцією
// CMake -DLAB9_BUILD_BROKEN=ON. Мінімально виправлена версія для
// порівняння поведінки – library_legacy.cpp.

#include <iostream>
#include <string>
#include <vector>

class Book {
public:
    std::string title;
    std::string author;

    void display() {
        std::cout << "Title: " << title
                  << ", Author: " << author << std::endl;
    }

    void saveToDatabase() {
        std::cout << "Saving book to database..." << std::endl;
    }

    void sendEmailNotification() {
        std::cout << "Sending email notification about the new book..."
                  << std::endl;
    }
};

class Library {
public:
    void addBook(const Book& book) {
        books.push_back(book);
        book.saveToDatabase();
        book.sendEmailNotification();
    }

    void displayBooks() {
        for (const auto& book : books) {
            book.display();
        }
    }

private:
    std::vector<Book> books;
};

int main() {
    Library library;

    Book book1 = {"The Catcher in the Rye", "J.D. Salinger"};
    Book book2 = {"To Kill a Mockingbird", "Harper Lee"};

    library.addBook(book1);
    library.addBook(book2);

    library.displayBooks();

    return 0;
}
