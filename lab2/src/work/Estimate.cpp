#include "work/Estimate.h"

namespace repair {
Estimate::Estimate(int discountPercent, int urgentPercent)
    : discountPercent_(discountPercent), urgentPercent_(urgentPercent), approved_(false) {
    requireRange(discountPercent_, 0, percentBase, "скидка");
    requireRange(urgentPercent_, 0, percentBase, "надбавка");
}

void Estimate::addLine(const EstimateLine& line) {
    if (approved_) { throw InvalidStateException("Смета согласована"); }
    addMoney(subtotal(), line.total());
    lines_.push_back(line);
}

Money Estimate::subtotal() const {
    return std::accumulate(lines_.begin(), lines_.end(), Money{0},
        [](Money sum, const auto& line) { return addMoney(sum, line.total()); });
}

Money Estimate::discountAmount() const {
    return std::accumulate(lines_.begin(), lines_.end(), Money{0},
        [&](Money sum, const auto& line) { return addMoney(sum, line.discountAmount(discountPercent_)); });
}

Money Estimate::total() const {
    const Money discounted = subtotal() - discountAmount();
    return addMoney(discounted, percentOf(discounted, urgentPercent_));
}

void Estimate::approve() {
    if (lines_.empty()) { throw InvalidStateException("Пустая смета"); }
    total();
    approved_ = true;
}

bool Estimate::isApproved() const noexcept {
    return approved_;
}

const std::vector<EstimateLine>& Estimate::lines() const noexcept {
    return lines_;
}

}
