#include "orders/Notification.h"

namespace repair {
Notification::Notification(ContactInfo contact, std::string message, int day)
    : contact_(std::move(contact)), message_(std::move(message)), day_(day), sent_(false) {
    requireText(message_, "уведомление");
    requireRange(day_, 1, maxDay, "день уведомления");
}

void Notification::send() {
    if (sent_) { throw InvalidStateException("Уведомление уже отправлено"); }
    destination_ = contact_.destination();
    sent_ = true;
}

std::string Notification::summary() const {
    return (sent_ ? destination_ : "не отправлено") + ": " + message_;
}

int Notification::day() const noexcept {
    return day_;
}

bool Notification::isSent() const noexcept {
    return sent_;
}

}
