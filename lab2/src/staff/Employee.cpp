#include "staff/Employee.h"

namespace repair {
Employee::Employee(std::string id, std::string name, ContactInfo contact, std::string position, Money hourlyRate)
    : id_(std::move(id)), name_(std::move(name)), contact_(std::move(contact)),
      position_(std::move(position)), hourlyRate_(hourlyRate), active_(true) {
    requireText(id_, "табельный номер");
    requireText(name_, "имя");
    requireText(position_, "должность");
    requireMoney(hourlyRate_);
}

Money Employee::laborCost(int minutes) const {
    requireRange(minutes, 0, maxQuantity, "минуты");
    const Money product = multiplyMoney(hourlyRate_, minutes);
    return product / minutesPerHour + (product % minutesPerHour != 0 ? 1 : 0);
}

void Employee::deactivate() {
    if (!active_) { throw InvalidStateException("Сотрудник уже не работает"); }
    active_ = false;
}

bool Employee::canContact() const {
    return active_ && (contact_.canCall() || contact_.canEmail());
}

const std::string& Employee::id() const noexcept {
    return id_;
}

const std::string& Employee::name() const noexcept {
    return name_;
}

const std::string& Employee::position() const noexcept {
    return position_;
}

bool Employee::isActive() const noexcept {
    return active_;
}

}
