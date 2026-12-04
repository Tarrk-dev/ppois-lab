#include "finance/ExpenseLedger.h"
#include "exceptions/CapacityExceededException.h"

namespace repair {
ExpenseLedger::ExpenseLedger(std::string name, Money budget)
    : name_(std::move(name)), budget_(budget) {
    requireText(name_, "реестр");
    requireMoney(budget_);
}

Money ExpenseLedger::spent() const {
    return std::accumulate(expenses_.begin(), expenses_.end(), Money{0},
        [](Money total, const auto& expense) { return addMoney(total, expense.amount()); });
}

Money ExpenseLedger::remaining() const {
    return budget_ - spent();
}

void ExpenseLedger::record(const Expense& expense) {
    if (!expense.isApproved()) { throw InvalidStateException("Расход не утверждён"); }
    if (expense.amount() > remaining()) { throw CapacityExceededException("Исчерпан бюджет"); }
    expenses_.push_back(expense);
}

Money ExpenseLedger::spentOn(int day) const {
    Money total = 0;
    for (const auto& expense : expenses_) { if (expense.day() == day) { total = addMoney(total, expense.amount()); } }
    return total;
}

Money ExpenseLedger::totalByCategory(const std::string& category) const {
    Money total = 0;
    for (const auto& expense : expenses_) { if (expense.isFor(category)) { total = addMoney(total, expense.amount()); } }
    return total;
}

}
