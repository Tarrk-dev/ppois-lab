#include "work/RepairPlan.h"
#include "exceptions/DiagnosisIncompleteException.h"
#include "exceptions/UnrepairableDeviceException.h"

namespace repair {
RepairPlan::RepairPlan(DiagnosticReport report)
    : report_(std::move(report)), approved_(false) {
    if (!report_.isFinalized()) { throw DiagnosisIncompleteException("Диагностика не закончена"); }
    if (!report_.repairable()) { throw UnrepairableDeviceException("Устройство не подлежит ремонту"); }
}

void RepairPlan::addTask(const RepairTask& task) {
    if (approved_ || !task.matches(report_.device()) || task.remaining() != task.plannedMinutes()) {
        throw InvalidStateException("Нельзя включить операцию в план");
    }
    tasks_.push_back(task);
}

void RepairPlan::approve() {
    if (tasks_.empty() || (report_.requiresPart() && !requiresPart())) { throw InvalidStateException("Неполный план"); }
    plannedDuration();
    approved_ = true;
}

int RepairPlan::plannedDuration() const {
    return std::accumulate(tasks_.begin(), tasks_.end(), 0,
        [](int total, const auto& task) { return addQuantity(total, task.plannedMinutes()); });
}

bool RepairPlan::requiresPart() const {
    return std::any_of(tasks_.begin(), tasks_.end(), [](const auto& task) { return task.needsPart(); });
}

bool RepairPlan::canPerform(int minutes) const {
    return approved_ && minutes > 0 && minutes <= nextRemaining();
}

int RepairPlan::nextRemaining() const {
    const auto found = std::find_if(tasks_.begin(), tasks_.end(), [](const auto& task) { return !task.isComplete(); });
    return found == tasks_.end() ? 0 : found->remaining();
}

void RepairPlan::performNext(int minutes) {
    if (!canPerform(minutes)) { throw InvalidStateException("Недопустимая работа"); }
    const auto found = std::find_if(tasks_.begin(), tasks_.end(), [](const auto& task) { return !task.isComplete(); });
    found->record(minutes);
}

bool RepairPlan::isComplete() const {
    return approved_ && nextRemaining() == 0;
}

const DiagnosticReport& RepairPlan::report() const noexcept {
    return report_;
}

bool RepairPlan::isApproved() const noexcept {
    return approved_;
}

const std::vector<RepairTask>& RepairPlan::tasks() const noexcept {
    return tasks_;
}

}
