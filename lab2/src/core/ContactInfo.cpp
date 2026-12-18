#include "core/ContactInfo.h"
#include "exceptions/ContactUnavailableException.h"

namespace repair {
ContactInfo::ContactInfo(std::string phone, std::string email, bool preferPhone)
    : phone_(std::move(phone)), email_(std::move(email)), preferPhone_(preferPhone) {
}

bool ContactInfo::canCall() const {
    return !phone_.empty() && std::any_of(phone_.begin(), phone_.end(), [](char ch) { return ch >= '0' && ch <= '9'; });
}

bool ContactInfo::canEmail() const {
    const auto at = email_.find('@');
    return at != std::string::npos && at > 0 && at + 1 < email_.size()
           && email_.find('@', at + 1) == std::string::npos && email_.find(' ') == std::string::npos;
}

std::string ContactInfo::destination() const {
    if (preferPhone_ && canCall()) { return phone_; }
    if (canEmail()) { return email_; }
    if (canCall()) { return phone_; }
    throw ContactUnavailableException("Нет доступного канала связи");
}

const std::string& ContactInfo::phone() const noexcept {
    return phone_;
}

const std::string& ContactInfo::email() const noexcept {
    return email_;
}

}
