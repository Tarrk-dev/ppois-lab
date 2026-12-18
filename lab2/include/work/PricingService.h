#pragma once
#include "DomainRules.h"
#include "work/ServicePolicy.h"
#include "work/ServicePrice.h"
#include "work/Estimate.h"
#include "work/RepairPlan.h"
#include "core/Customer.h"

namespace repair {

// Формирование сметы по тарифам и политике фирмы.
class PricingService {
public:
    explicit PricingService(ServicePolicy policy);
    void registerPrice(const ServicePrice& price); // Регистрирует уникальный тариф категории.
    const ServicePrice& priceFor(const Device& device) const; // Подбирает тариф для устройства.
    // Создаёт смету из плана, деталей, скидки клиента и срочности.
    Estimate quote(const Customer& customer, const RepairPlan& plan, const std::vector<std::shared_ptr<StockReservation>>& parts, bool urgent);
    int quotesIssued() const noexcept; // Число сформированных смет.

private:
    ServicePolicy policy_; // Правила обслуживания.
    std::vector<ServicePrice> prices_; // Тарифы по категориям.
    int quotesIssued_; // Количество сформированных смет.
};
}
