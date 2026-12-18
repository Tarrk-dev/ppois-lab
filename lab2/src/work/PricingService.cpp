#include "work/PricingService.h"
#include "exceptions/IncompatiblePartException.h"

namespace repair {
PricingService::PricingService(ServicePolicy policy)
    : policy_(std::move(policy)), quotesIssued_(0) {
}

void PricingService::registerPrice(const ServicePrice& price) {
    if (std::any_of(prices_.begin(), prices_.end(), [&](const auto& item) { return item.category() == price.category(); })) {
        throw InvalidDataException("Тариф уже существует");
    }
    prices_.push_back(price);
}

const ServicePrice& PricingService::priceFor(const Device& device) const {
    const auto found = std::find_if(prices_.begin(), prices_.end(),
        [&](const auto& price) { return price.supports(device); });
    if (found == prices_.end()) { throw InvalidDataException("Нет тарифа категории"); }
    return *found;
}

Estimate PricingService::quote(const Customer& customer, const RepairPlan& plan,
    const std::vector<std::shared_ptr<StockReservation>>& parts, bool urgent) {
    if (!plan.isApproved()) { throw InvalidStateException("План не утверждён"); }
    const auto& tariff = priceFor(plan.report().device());
    Estimate result(customer.discountPercent(), urgent ? policy_.urgentPercent() : 0);
    result.addLine(EstimateLine("Диагностика", 1, policy_.diagnosticFee(), false));
    result.addLine(EstimateLine("Работа", 1, tariff.quoteLabor(plan.plannedDuration()), true));
    for (const auto& part : parts) {
        if (!part || !part->isActive() || !part->part().fits(plan.report().device())) {
            throw IncompatiblePartException("Неверная деталь в смете");
        }
        result.addLine(EstimateLine(part->part().name(), 1, tariff.quoteParts(*part), true));
    }
    result.total();
    quotesIssued_ = addQuantity(quotesIssued_, 1);
    return result;
}

int PricingService::quotesIssued() const noexcept {
    return quotesIssued_;
}

}
