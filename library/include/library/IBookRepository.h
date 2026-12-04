#pragma once

#include "library/Book.h"

#include <vector>

namespace library {

// Абстракція сховища книг. Library залежить від цього інтерфейсу, а не від
// конкретного способу збереження (DIP); новий тип сховища додається новим
// класом без зміни Library (OCP).
class IBookRepository
{
public:
    virtual ~IBookRepository() = default;

    virtual void save(const Book& book) = 0;
    virtual std::vector<Book> findAll() const = 0;
};

} // namespace library
