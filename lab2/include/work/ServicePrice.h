#pragma once
#include "DomainRules.h"
#include "stock/StockReservation.h"

namespace repair {

// Тариф на труд и детали одной категории техники.
class ServicePrice {
public:
    ServicePrice(std::string category, Money hourlyRate, int markupPercent, Money minimumCharge);
    bool supports(const Device& device) const; // Проверяет применимость тарифа.
    Money quoteLabor(int minutes) const; // Рассчитывает цену труда с минимальным тарифом.
    // Рассчитывает цену зарезервированных деталей с наценкой.
    Money quoteParts(const StockReservation& reservation) const;
    const std::string& category() const noexcept; // Категория.

private:
    std::string category_; // Категория техники.
    Money hourlyRate_; // Почасовой тариф.
    int markupPercent_; // Наценка на детали.
    Money minimumCharge_; // Минимальная стоимость труда.
};
}
