#include "quality/Warranty.h"
#include "exceptions/WarrantyException.h"

namespace repair {
Warranty::Warranty(Device device, std::vector<Fault> faults, int startDay, int duration)
    : device_(std::move(device)), faults_(std::move(faults)), startDay_(startDay), duration_(duration),
      active_(true) {
    requireRange(duration_, 1, maxDay, "срок гарантии");
    requireRange(startDay_, 1, maxDay - duration_, "начало гарантии");
    if (faults_.empty()) { throw WarrantyException("Нет гарантийных дефектов"); }
}

int Warranty::remainingDays(int day) const {
    if (!active_ || day < startDay_ || day >= startDay_ + duration_) { return 0; }
    return startDay_ + duration_ - day;
}

bool Warranty::covers(const Device& device, const Fault& fault, int day) const {
    return remainingDays(day) > 0 && device_.sameDevice(device) &&
           std::any_of(faults_.begin(), faults_.end(), [&](const auto& item) { return item.matches(fault); });
}

void Warranty::revoke() {
    if (!active_) { throw WarrantyException("Гарантия уже прекращена"); }
    active_ = false;
}

const Device& Warranty::device() const noexcept {
    return device_;
}

int Warranty::startDay() const noexcept {
    return startDay_;
}

}
