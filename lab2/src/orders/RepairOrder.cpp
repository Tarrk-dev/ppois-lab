#include "orders/RepairOrder.h"
#include "exceptions/DiagnosisIncompleteException.h"
#include "exceptions/InsufficientStockException.h"
#include "exceptions/PaymentException.h"
#include "exceptions/QualityCheckException.h"

namespace repair {
RepairOrder::RepairOrder(IntakeReceipt receipt)
    : receipt_(std::move(receipt)), device_(receipt_.request().device()), state_(State::Received),
      lastDay_(receipt_.day()) {
    if (!receipt_.canProcess()) { throw InvalidStateException("Квитанция не готова"); }
}

void RepairOrder::recordDiagnosis(const DiagnosticReport& diagnosis, int day) {
    requirePhase(State::Received);
    requireDay(day);
    if (!diagnosis.isFinalized() || !diagnosis.device().sameDevice(device_)) {
        throw DiagnosisIncompleteException("Диагностика не соответствует заказу");
    }
    diagnosis_ = diagnosis;
    state_ = State::Diagnosed;
    lastDay_ = day;
}

void RepairOrder::prepareQuote(RepairPlan plan, PricingService& pricing, const std::vector<std::shared_ptr<StockReservation>>& parts, int day) {
    requirePhase(State::Diagnosed);
    requireDay(day);
    if (!plan.isApproved() || !plan.report().device().sameDevice(device_)) { throw InvalidStateException("Неверный план"); }
    if (!diagnosis_->repairable() || !sameFaults(plan.report())) {
        throw InvalidStateException("План не соответствует дефектам заказа");
    }
    if (std::any_of(plan.tasks().begin(), plan.tasks().end(),
        [](const auto& task) { return task.remaining() != task.plannedMinutes(); })) {
        throw InvalidStateException("План уже выполнялся");
    }
    if (plan.requiresPart() && parts.empty()) { throw InsufficientStockException("Нужны детали"); }
    if (std::any_of(parts.begin(), parts.end(), [&](const auto& part) {
        return std::count(parts.begin(), parts.end(), part) != 1;
    })) { throw InvalidDataException("Повторный резерв"); }
    auto quote = pricing.quote(*receipt_.request().customer(), plan, parts, receipt_.request().isUrgent());
    plan_ = std::move(plan);
    estimate_ = std::move(quote);
    parts_ = parts;
    state_ = State::Quoted;
    lastDay_ = day;
}

void RepairOrder::approveQuote(const ServicePolicy& policy, int day) {
    requirePhase(State::Quoted);
    requireDay(day);
    Estimate approved = *estimate_;
    approved.approve();
    ServiceAgreement agreement(receipt_.request().customer(), approved, policy.dueDay(receipt_.day(), receipt_.request().isUrgent()));
    agreement.authorize(day);
    estimate_ = std::move(approved);
    agreement_ = std::move(agreement);
    state_ = State::Approved;
    lastDay_ = day;
}

void RepairOrder::startRepair(RepairTeam& team, int day) {
    requirePhase(State::Approved);
    requireDay(day);
    if (!agreement_->permitsStart(day)) { throw InvalidStateException("Срок начала работ истёк"); }
    const int level = diagnosis_->requiresSafetyTest() ? Skill::maxLevel : Skill::minLevel;
    auto assignment = team.createAssignment(device_, plan_->plannedDuration(), level);
    job_ = std::make_shared<RepairJob>(*plan_, assignment, parts_);
    state_ = State::Repairing;
    lastDay_ = day;
}

void RepairOrder::performWork(int minutes, ToolKit& tools, int day) {
    requirePhase(State::Repairing);
    requireDay(day);
    job_->performNext(minutes, tools);
    lastDay_ = day;
}

void RepairOrder::finishRepair(int day) {
    requirePhase(State::Repairing);
    requireDay(day);
    job_->finish();
    device_.markRestored();
    state_ = State::Repaired;
    lastDay_ = day;
}

bool RepairOrder::inspect(QualityInspector& inspector, QualityChecklist checklist, int day) {
    requirePhase(State::Repaired);
    requireDay(day);
    if (!checklist.device().sameDevice(device_)) { throw QualityCheckException("Проверяется другое устройство"); }
    const bool safety = diagnosis_->requiresSafetyTest() || std::any_of(parts_.begin(), parts_.end(),
        [](const auto& part) { return part->part().isSafetyCritical(); });
    if (safety && !checklist.hasRequiredTest("safety")) { throw QualityCheckException("Нужна проверка safety"); }
    inspection_ = inspector.inspect(std::move(checklist), day);
    if (inspection_->permitsRelease(device_)) { state_ = State::Inspected; }
    lastDay_ = day;
    return state_ == State::Inspected;
}

void RepairOrder::issueInvoice(int day) {
    requirePhase(State::Inspected);
    requireDay(day);
    invoice_.emplace(*estimate_, receipt_.number(), day);
    state_ = invoice_->isPaid() ? State::Paid : State::Invoiced;
    lastDay_ = day;
}

PaymentReceipt RepairOrder::pay(CashRegister& cash, Money amount, const std::string& method, int day) {
    requirePhase(State::Invoiced);
    requireDay(day);
    auto payment = cash.takePayment(*invoice_, amount, method, day);
    payments_.push_back(payment);
    if (invoice_->isPaid()) { state_ = State::Paid; }
    lastDay_ = day;
    return payment;
}

DeliveryReceipt RepairOrder::deliver(WarrantyService& service, const ServicePolicy& policy, int day) {
    requirePhase(State::Paid);
    requireDay(day);
    auto warranty = service.issue(*inspection_, *diagnosis_, policy, day);
    DeliveryReceipt document(device_, receipt_.request().customer(), *invoice_, *inspection_, warranty, day);
    document.sign(*receipt_.request().customer());
    delivery_ = document;
    state_ = State::Delivered;
    lastDay_ = day;
    return document;
}

void RepairOrder::cancel(int day) {
    requireDay(day);
    if (state_ >= State::Repaired) { throw InvalidStateException("Заказ уже закрыт или ремонт выполнен"); }
    if (job_) { job_->cancel(); }
    for (const auto& part : parts_) { if (part->isActive()) { part->cancel(); } }
    if (agreement_) { agreement_->withdraw(); }
    state_ = State::Cancelled;
    lastDay_ = day;
}

std::string RepairOrder::stateName() const {
    switch (state_) {
    case State::Received: return "Принят";
    case State::Diagnosed: return "Диагностирован";
    case State::Quoted: return "Смета";
    case State::Approved: return "Согласован";
    case State::Repairing: return "Ремонт";
    case State::Repaired: return "Отремонтирован";
    case State::Inspected: return "Проверен";
    case State::Invoiced: return "Счёт";
    case State::Paid: return "Оплачен";
    case State::Delivered: return "Выдан";
    case State::Cancelled: return "Отменён";
    }
    throw InvalidStateException("Неизвестное состояние");
}

bool RepairOrder::isOpen() const {
    return state_ != State::Delivered && state_ != State::Cancelled;
}

void RepairOrder::requirePhase(State phase) const {
    if (state_ != phase) { throw InvalidStateException("Операция недоступна: " + stateName()); }
}

void RepairOrder::requireDay(int day) const {
    requireRange(day, lastDay_, maxDay, "день операции");
}

bool RepairOrder::sameFaults(const DiagnosticReport& report) const {
    const auto& faults = diagnosis().faults();
    if (faults.size() != report.faults().size()) { return false; }
    return std::all_of(faults.begin(), faults.end(), [&](const auto& fault) {
        return std::any_of(report.faults().begin(), report.faults().end(), [&](const auto& other) {
            return fault.matches(other) && fault.canRepair() == other.canRepair()
                && fault.requiresReplacement() == other.requiresReplacement()
                && fault.isSafetyRisk() == other.isSafetyRisk() && fault.priority() == other.priority();
        });
    });
}

const DiagnosticReport& RepairOrder::diagnosis() const {
    if (!diagnosis_) { throw DiagnosisIncompleteException("Нет диагностики"); }
    return *diagnosis_;
}

const Estimate& RepairOrder::estimate() const {
    if (!estimate_) { throw InvalidStateException("Нет сметы"); }
    return *estimate_;
}

const RepairJob& RepairOrder::job() const {
    if (!job_) { throw InvalidStateException("Нет работы"); }
    return *job_;
}

const Invoice& RepairOrder::invoice() const {
    if (!invoice_) { throw PaymentException("Нет счёта"); }
    return *invoice_;
}

const DeliveryReceipt& RepairOrder::delivery() const {
    if (!delivery_) { throw InvalidStateException("Нет акта выдачи"); }
    return *delivery_;
}

const Device& RepairOrder::device() const noexcept {
    return device_;
}

const IntakeReceipt& RepairOrder::receipt() const noexcept {
    return receipt_;
}

RepairOrder::State RepairOrder::state() const noexcept {
    return state_;
}

int RepairOrder::number() const noexcept {
    return receipt_.number();
}

}
