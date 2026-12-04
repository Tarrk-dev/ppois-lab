#include "staff/WorkAssignment.h"
#include "exceptions/CapacityExceededException.h"
#include "exceptions/TechnicianUnavailableException.h"

namespace repair {
WorkAssignment::WorkAssignment(std::shared_ptr<Technician> technician, Device device, int plannedMinutes, int requiredLevel)
    : technician_(std::move(technician)), device_(std::move(device)), plannedMinutes_(plannedMinutes),
      spentMinutes_(0), active_(false), finished_(false), requiredLevel_(requiredLevel) {
    if (!technician_) { throw InvalidDataException("Мастер не назначен"); }
    requireRange(plannedMinutes_, 1, maxQuantity, "плановое время");
    requireRange(requiredLevel_, Skill::minLevel, Skill::maxLevel, "уровень");
}

void WorkAssignment::start() {
    if (active_ || finished_) { throw InvalidStateException("Назначение уже начато или завершено"); }
    if (!technician_->qualifies(device_, requiredLevel_)) { throw TechnicianUnavailableException("Мастер не подходит"); }
    technician_->reserve(plannedMinutes_);
    active_ = true;
}

bool WorkAssignment::canRecord(int minutes) const {
    return active_ && minutes > 0 && minutes <= remaining();
}

void WorkAssignment::record(int minutes) {
    if (!canRecord(minutes)) { throw CapacityExceededException("Рабочее время назначения превышено или оно не начато"); }
    spentMinutes_ += minutes;
}

int WorkAssignment::remaining() const {
    return plannedMinutes_ - spentMinutes_;
}

void WorkAssignment::complete() {
    if (!active_ || remaining() != 0) { throw InvalidStateException("Работа не закончена"); }
    technician_->release(plannedMinutes_);
    active_ = false;
    finished_ = true;
}

void WorkAssignment::cancel() {
    if (finished_) { throw InvalidStateException("Назначение уже закрыто"); }
    if (active_) { technician_->release(plannedMinutes_); }
    active_ = false;
    finished_ = true;
}

Money WorkAssignment::actualCost() const {
    return technician_->laborCost(spentMinutes_);
}

const Technician& WorkAssignment::technician() const noexcept {
    return *technician_;
}

const Device& WorkAssignment::device() const noexcept {
    return device_;
}

bool WorkAssignment::isActive() const noexcept {
    return active_;
}

int WorkAssignment::spentMinutes() const noexcept {
    return spentMinutes_;
}

WorkAssignment::~WorkAssignment() {
    if (active_) { technician_->release(plannedMinutes_); }
}

}
