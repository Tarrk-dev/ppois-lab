#include "staff/Technician.h"
#include "exceptions/TechnicianUnavailableException.h"

namespace repair {
Technician::Technician(Employee employee, int capacityMinutes)
    : employee_(std::move(employee)), capacityMinutes_(capacityMinutes), reservedMinutes_(0),
      onDuty_(true) {
    requireRange(capacityMinutes_, 1, maxQuantity, "рабочее время");
}

void Technician::addSkill(const Skill& skill) {
    const auto duplicate = std::find_if(skills_.begin(), skills_.end(), [&](const Skill& item) {
        return item.category() == skill.category();
    });
    if (duplicate != skills_.end()) { throw InvalidDataException("Квалификация уже существует"); }
    skills_.push_back(skill);
}

bool Technician::qualifies(const Device& device, int requiredLevel) const {
    if (!onDuty_ || !employee_.isActive()) { return false; }
    return std::any_of(skills_.begin(), skills_.end(), [&](const Skill& skill) { return skill.qualifies(device, requiredLevel); });
}

int Technician::availableMinutes() const {
    return onDuty_ && employee_.isActive() ? capacityMinutes_ - reservedMinutes_ : 0;
}

void Technician::reserve(int minutes) {
    requireRange(minutes, 1, maxQuantity, "минуты");
    if (minutes > availableMinutes()) { throw TechnicianUnavailableException("Мастер занят"); }
    reservedMinutes_ += minutes;
}

bool Technician::release(int minutes) noexcept {
    if (minutes <= 0 || minutes > reservedMinutes_) { return false; }
    reservedMinutes_ -= minutes;
    return true;
}

void Technician::changeDuty(bool onDuty) {
    if (!onDuty && reservedMinutes_ != 0) { throw InvalidStateException("У мастера есть активные назначения"); }
    onDuty_ = onDuty;
}

Money Technician::laborCost(int minutes) const {
    return employee_.laborCost(minutes);
}

const Employee& Technician::employee() const noexcept {
    return employee_;
}

}
