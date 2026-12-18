#include "quality/QualityInspector.h"
#include "exceptions/QualityCheckException.h"

namespace repair {
QualityInspector::QualityInspector(Employee employee, std::vector<std::string> categories)
    : employee_(std::move(employee)), categories_(std::move(categories)), inspected_(0), rejected_(0) {
    if (categories_.empty()) { throw InvalidDataException("Нет категорий контроля"); }
    for (const auto& category : categories_) { requireText(category, "категория"); }
}

bool QualityInspector::canInspect(const Device& device) const {
    return employee_.isActive() && std::find(categories_.begin(), categories_.end(), device.category()) != categories_.end();
}

InspectionReport QualityInspector::inspect(QualityChecklist checklist, int day) {
    if (!canInspect(checklist.device())) { throw QualityCheckException("Контролёр не допущен"); }
    if (!checklist.isFinalized()) { checklist.finalize(); }
    InspectionReport result(checklist, employee_, day);
    inspected_ = addQuantity(inspected_, 1);
    if (!checklist.allRequiredPassed()) { ++rejected_; }
    return result;
}

int QualityInspector::failurePercent() const {
    return inspected_ == 0 ? 0 : static_cast<int>(static_cast<Money>(rejected_) * percentBase / inspected_);
}

}
