#include "intake/Appointment.h"
#include "exceptions/ContactUnavailableException.h"

namespace repair {
Appointment::Appointment(std::shared_ptr<Customer> customer, int day, int startMinute, int duration)
    : customer_(std::move(customer)), day_(day), startMinute_(startMinute), duration_(duration),
      confirmed_(false) {
    if (!customer_) { throw InvalidDataException("Клиент не указан"); }
    requireRange(day_, 1, maxDay, "день");
    requireRange(startMinute_, 0, dayMinutes - 1, "начало");
    requireRange(duration_, 1, dayMinutes - startMinute_, "длительность");
}

void Appointment::confirm() {
    if (!customer_->canBeNotified()) { throw ContactUnavailableException("Нельзя подтвердить запись"); }
    confirmed_ = true;
}

bool Appointment::overlaps(const Appointment& other) const {
    return confirmed_ && other.confirmed_ && day_ == other.day_
           && startMinute_ < other.startMinute_ + other.duration_
           && other.startMinute_ < startMinute_ + duration_;
}

void Appointment::cancel() {
    if (!confirmed_) { throw InvalidStateException("Запись не подтверждена"); }
    confirmed_ = false;
}

int Appointment::day() const noexcept {
    return day_;
}

bool Appointment::isConfirmed() const noexcept {
    return confirmed_;
}

}
