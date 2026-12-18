#include "orders/RepairFirm.h"

namespace repair {
RepairFirm::RepairFirm(std::string name, ServicePolicy policy, ReceptionDesk reception, RepairTeam team, Warehouse warehouse,
    ToolKit tools, QualityInspector inspector, ExpenseLedger expenses, OrderBook orders)
    : name_(std::move(name)), policy_(std::move(policy)), reception_(std::move(reception)),
      team_(std::move(team)), warehouse_(std::move(warehouse)), pricing_(policy_),
      tools_(std::move(tools)), inspector_(std::move(inspector)), expenses_(std::move(expenses)),
      orders_(std::move(orders)) {
    requireText(name_, "название фирмы");
}

std::shared_ptr<RepairOrder> RepairFirm::acceptOrder(IntakeRequest request, IntakeChecklist checklist) {
    if (orders_.containsOpenDevice(request.device())) { throw InvalidDataException("Устройство уже принято"); }
    auto receipt = reception_.accept(std::move(request), std::move(checklist));
    auto order = orders_.registerOrder(receipt);
    notify(*order);
    return order;
}

void RepairFirm::notify(const RepairOrder& order) {
    notifications_.notify(*order.receipt().request().customer(), "Заказ " + std::to_string(order.number()) + ": " + order.stateName(), day());
}

void RepairFirm::advanceDay() {
    reception_.advanceDay();
}

DailyReport RepairFirm::report(int day) const {
    requireRange(day, 1, reception_.day(), "день отчёта");
    return DailyReport(day, orders_.receivedOn(day), orders_.deliveredOn(day), cash_.revenue(day), expenses_.spentOn(day),
        notifications_.countOn(day));
}

void RepairFirm::recordExpense(Expense expense) {
    if (expense.day() != day()) { throw InvalidDataException("Расход не за текущий день"); }
    expense.approve(expenses_.remaining());
    expenses_.record(expense);
}

void RepairFirm::receivePurchase(PurchaseOrder& purchase, int quantity) {
    warehouse_.addBatch(purchase.receive(quantity, day()));
}

int RepairFirm::day() const noexcept {
    return reception_.day();
}

ReceptionDesk& RepairFirm::reception() noexcept {
    return reception_;
}

RepairTeam& RepairFirm::team() noexcept {
    return team_;
}

Warehouse& RepairFirm::warehouse() noexcept {
    return warehouse_;
}

PricingService& RepairFirm::pricing() noexcept {
    return pricing_;
}

ToolKit& RepairFirm::tools() noexcept {
    return tools_;
}

QualityInspector& RepairFirm::inspector() noexcept {
    return inspector_;
}

CashRegister& RepairFirm::cash() noexcept {
    return cash_;
}

WarrantyService& RepairFirm::warranties() noexcept {
    return warranties_;
}

OrderBook& RepairFirm::orders() noexcept {
    return orders_;
}

NotificationCenter& RepairFirm::notifications() noexcept {
    return notifications_;
}

const ServicePolicy& RepairFirm::policy() const noexcept {
    return policy_;
}

const std::string& RepairFirm::name() const noexcept {
    return name_;
}

}
