#include "work/RepairJob.h"
#include "exceptions/InsufficientStockException.h"
#include "exceptions/IncompatiblePartException.h"

namespace repair {
RepairJob::RepairJob(RepairPlan plan, std::shared_ptr<WorkAssignment> assignment, std::vector<std::shared_ptr<StockReservation>> parts)
    : plan_(std::move(plan)), assignment_(std::move(assignment)), parts_(std::move(parts)),
      finished_(false), cancelled_(false) {
    if (!plan_.isApproved() || !assignment_ || !assignment_->device().sameDevice(plan_.report().device())
        || assignment_->remaining() != plan_.plannedDuration()) { throw InvalidStateException("Назначение не соответствует плану"); }
    if (plan_.requiresPart() && parts_.empty()) { throw InsufficientStockException("Нет резерва деталей"); }
    if (std::any_of(parts_.begin(), parts_.end(), [&](const auto& part) {
        return !part || !part->isActive() || !part->part().fits(assignment_->device());
    })) { throw IncompatiblePartException("Неверный резерв"); }
    if (std::any_of(plan_.tasks().begin(), plan_.tasks().end(),
        [](const auto& task) { return task.remaining() != task.plannedMinutes(); })) {
        throw InvalidStateException("План уже выполнялся");
    }
    if (std::any_of(parts_.begin(), parts_.end(), [&](const auto& part) {
        return std::count(parts_.begin(), parts_.end(), part) != 1;
    })) { throw InvalidDataException("Повторный резерв"); }
    assignment_->start();
}

void RepairJob::performNext(int minutes, ToolKit& tools) {
    if (finished_ || cancelled_ || !plan_.canPerform(minutes) || !assignment_->canRecord(minutes)) {
        throw InvalidStateException("Нельзя выполнить операцию");
    }
    tools.useFor(assignment_->device());
    assignment_->record(minutes);
    plan_.performNext(minutes);
}

void RepairJob::finish() {
    if (finished_ || cancelled_ || !plan_.isComplete() || !assignment_->isActive()) {
        throw InvalidStateException("Ремонт не готов");
    }
    if (std::any_of(parts_.begin(), parts_.end(), [](const auto& part) { return !part->isActive(); })) {
        throw InvalidStateException("Резерв детали потерян");
    }
    for (const auto& part : parts_) { part->consume(); }
    assignment_->complete();
    finished_ = true;
}

void RepairJob::cancel() {
    if (finished_ || cancelled_) { throw InvalidStateException("Работа закрыта"); }
    for (const auto& part : parts_) { if (part->isActive()) { part->cancel(); } }
    assignment_->cancel();
    cancelled_ = true;
}

Money RepairJob::actualCost() const {
    return std::accumulate(parts_.begin(), parts_.end(), assignment_->actualCost(),
        [](Money total, const auto& part) { return addMoney(total, part->value()); });
}

const RepairPlan& RepairJob::plan() const noexcept {
    return plan_;
}

const WorkAssignment& RepairJob::assignment() const noexcept {
    return *assignment_;
}

bool RepairJob::isFinished() const noexcept {
    return finished_;
}

}
