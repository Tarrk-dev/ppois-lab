#include "quality/InspectionReport.h"
#include "exceptions/QualityCheckException.h"

namespace repair {
InspectionReport::InspectionReport(QualityChecklist checklist, Employee inspector, int day)
    : checklist_(std::move(checklist)), inspector_(std::move(inspector)), day_(day) {
    if (!checklist_.isFinalized() || !inspector_.isActive()) { throw QualityCheckException("Акт или контролёр недоступен"); }
    requireRange(day_, 1, maxDay, "день проверки");
}

bool InspectionReport::permitsRelease(const Device& device) const {
    return device.sameDevice(checklist_.device()) && checklist_.allRequiredPassed();
}

std::string InspectionReport::summary() const {
    return inspector_.name() + ": " + (checklist_.allRequiredPassed() ? "допущено" : "не допущено")
        + "; отказов " + std::to_string(checklist_.rejectedCount());
}

int InspectionReport::day() const noexcept {
    return day_;
}

const QualityChecklist& InspectionReport::checklist() const noexcept {
    return checklist_;
}

}
