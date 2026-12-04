#pragma once

#include "library/Book.h"

namespace library {

// Вузька абстракція сповіщення про нову книгу (ISP): містить лише одну
// операцію, потрібну Library. Канал сповіщення (email, SMS, ...) визначає
// конкретна реалізація (DIP, OCP).
class INotifier
{
public:
    virtual ~INotifier() = default;

    virtual void notifyBookAdded(const Book& book) = 0;
};

} // namespace library
