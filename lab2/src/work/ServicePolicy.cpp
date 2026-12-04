#include "work/ServicePolicy.h"

namespace repair {
ServicePolicy::ServicePolicy(Money diagnosticFee, int urgentPercent, int warrantyDays, int repairDays)
    : diagnosticFee_(diagnosticFee), urgentPercent_(urgentPercent), warrantyDays_(warrantyDays),
      repairDays_(repairDays) {
    requireMoney(diagnosticFee_);
    requireRange(urgentPercent_, 0, percentBase, "срочная надбавка");
    requireRange(warrantyDays_, 1, maxDay, "гарантия");
    requireRange(repairDays_, 1, maxDay, "срок ремонта");
}

int ServicePolicy::dueDay(int day, bool urgent) const {
    const int duration = urgent ? std::max(1, repairDays_ / 2) : repairDays_;
    requireRange(day, 1, maxDay - duration, "дата приёма");
    return day + duration;
}

int ServicePolicy::warrantyDays(const Device& device) const {
    return device.requiresExtraInspection() ? std::max(1, warrantyDays_ / 2) : warrantyDays_;
}

Money ServicePolicy::diagnosticFee() const noexcept {
    return diagnosticFee_;
}

int ServicePolicy::urgentPercent() const noexcept {
    return urgentPercent_;
}

}
