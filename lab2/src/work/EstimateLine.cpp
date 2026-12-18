#include "work/EstimateLine.h"

namespace repair {
EstimateLine::EstimateLine(std::string description, int quantity, Money unitAmount, bool discountable)
    : description_(std::move(description)), quantity_(quantity), unitAmount_(unitAmount),
      discountable_(discountable) {
    requireText(description_, "позиция сметы");
    requireRange(quantity_, 1, maxQuantity, "количество");
    requireMoney(unitAmount_);
}

Money EstimateLine::total() const {
    return multiplyMoney(unitAmount_, quantity_);
}

Money EstimateLine::discountAmount(int percent) const {
    requireRange(percent, 0, percentBase, "скидка");
    return discountable_ ? percentOf(total(), percent) : 0;
}

std::string EstimateLine::summary() const {
    return description_ + ": " + std::to_string(quantity_) + " x " + std::to_string(unitAmount_);
}

}
