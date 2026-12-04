#include "stock/Supplier.h"

namespace repair {
Supplier::Supplier(std::string name, ContactInfo contact, Address address, int leadDays)
    : name_(std::move(name)), contact_(std::move(contact)), address_(std::move(address)),
      leadDays_(leadDays), approved_(false) {
    requireText(name_, "поставщик");
    requireRange(leadDays_, 1, maxDay, "срок поставки");
}

void Supplier::approve() {
    contact_.destination();
    approved_ = true;
}

int Supplier::expectedDay(int day) const {
    if (!approved_) { throw InvalidStateException("Поставщик не допущен"); }
    requireRange(day, 1, maxDay - leadDays_, "день заказа");
    return day + leadDays_;
}

bool Supplier::servesArea(const Address& address) const {
    return address_.sameArea(address);
}

const std::string& Supplier::name() const noexcept {
    return name_;
}

}
