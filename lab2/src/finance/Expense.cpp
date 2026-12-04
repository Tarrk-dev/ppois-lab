#include "finance/Expense.h"
#include "exceptions/CapacityExceededException.h"

namespace repair {
Expense::Expense(std::string category, Money amount, int day, std::string description)
    : category_(std::move(category)), amount_(amount), day_(day), description_(std::move(description)),
      approved_(false) {
    requireText(category_, "категория расхода");
    requireText(description_, "назначение");
    requireMoney(amount_);
    if (amount_ == 0) { throw InvalidDataException("Нулевой расход"); }
    requireRange(day_, 1, maxDay, "день расхода");
}

void Expense::approve(Money limit) {
    requireMoney(limit);
    if (amount_ > limit) { throw CapacityExceededException("Расход превышает лимит"); }
    approved_ = true;
}

bool Expense::isFor(const std::string& category) const {
    return category_ == category;
}

Money Expense::amount() const noexcept {
    return amount_;
}

int Expense::day() const noexcept {
    return day_;
}

bool Expense::isApproved() const noexcept {
    return approved_;
}

}
