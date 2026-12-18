#include "core/Customer.h"

namespace repair {
Customer::Customer(std::string name, ContactInfo contact, Address address, bool business)
    : name_(std::move(name)), contact_(std::move(contact)), address_(std::move(address)),
      business_(business), completedRepairs_(0) {
    requireText(name_, "имя клиента");
}

int Customer::discountPercent() const {
    if (completedRepairs_ >= loyaltyThreshold) { return loyaltyDiscount; }
    return business_ ? businessDiscount : 0;
}

void Customer::recordCompletedRepair() {
    completedRepairs_ = addQuantity(completedRepairs_, 1);
}

bool Customer::canBeNotified() const {
    return contact_.canCall() || contact_.canEmail();
}

const ContactInfo& Customer::contact() const noexcept {
    return contact_;
}

const Address& Customer::address() const noexcept {
    return address_;
}

const std::string& Customer::name() const noexcept {
    return name_;
}

int Customer::completedRepairs() const noexcept {
    return completedRepairs_;
}

}
