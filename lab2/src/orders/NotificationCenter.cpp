#include "orders/NotificationCenter.h"

namespace repair {
NotificationCenter::NotificationCenter()
    : sentCount_(0) {
}

void NotificationCenter::notify(const Customer& customer, const std::string& message, int day) {
    Notification item(customer.contact(), message, day);
    item.send();
    const int next = addQuantity(sentCount_, 1);
    notifications_.push_back(item);
    sentCount_ = next;
}

int NotificationCenter::countOn(int day) const {
    return static_cast<int>(std::count_if(notifications_.begin(), notifications_.end(),
        [&](const auto& item) { return item.day() == day && item.isSent(); }));
}

const std::vector<Notification>& NotificationCenter::history() const noexcept {
    return notifications_;
}

int NotificationCenter::sentCount() const noexcept {
    return sentCount_;
}

}
