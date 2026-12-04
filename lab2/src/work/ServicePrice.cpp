#include "work/ServicePrice.h"

namespace repair {
ServicePrice::ServicePrice(std::string category, Money hourlyRate, int markupPercent, Money minimumCharge)
    : category_(std::move(category)), hourlyRate_(hourlyRate), markupPercent_(markupPercent),
      minimumCharge_(minimumCharge) {
    requireText(category_, "категория");
    requireMoney(hourlyRate_);
    requireMoney(minimumCharge_);
    requireRange(markupPercent_, 0, percentBase, "наценка");
}

bool ServicePrice::supports(const Device& device) const {
    return device.matchesCategory(category_);
}

Money ServicePrice::quoteLabor(int minutes) const {
    requireRange(minutes, 1, maxQuantity, "длительность");
    const Money cost = (multiplyMoney(hourlyRate_, minutes) + minutesPerHour - 1) / minutesPerHour;
    return std::max(cost, minimumCharge_);
}

Money ServicePrice::quoteParts(const StockReservation& reservation) const {
    const Money cost = reservation.value();
    return addMoney(cost, percentOf(cost, markupPercent_));
}

const std::string& ServicePrice::category() const noexcept {
    return category_;
}

}
