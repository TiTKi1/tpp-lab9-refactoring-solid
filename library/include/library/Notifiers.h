#pragma once

#include "library/INotifier.h"

#include <ostream>

namespace library {

// Відтворює поведінку початкового Book::sendEmailNotification().
class EmailNotifier final : public INotifier
{
public:
    explicit EmailNotifier(std::ostream& out);
    void notifyBookAdded(const Book& book) override;

private:
    std::ostream& out_;
};

// Альтернативний канал сповіщення – демонструє заміну реалізації без зміни
// класу Library.
class SmsNotifier final : public INotifier
{
public:
    explicit SmsNotifier(std::ostream& out);
    void notifyBookAdded(const Book& book) override;

private:
    std::ostream& out_;
};

} // namespace library
