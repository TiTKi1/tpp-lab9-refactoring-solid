#include "library/Notifiers.h"

namespace library {

EmailNotifier::EmailNotifier(std::ostream& out)
    : out_(out)
{
}

void EmailNotifier::notifyBookAdded(const Book& /*book*/)
{
    out_ << "Sending email notification about the new book..." << '\n';
}

SmsNotifier::SmsNotifier(std::ostream& out)
    : out_(out)
{
}

void SmsNotifier::notifyBookAdded(const Book& book)
{
    out_ << "Sending SMS notification: new book \"" << book.title() << "\"" << '\n';
}

} // namespace library
