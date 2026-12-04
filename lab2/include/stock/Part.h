#pragma once
#include "DomainRules.h"
#include "core/Device.h"

namespace repair {

// Каталожная запасная часть.
class Part {
public:
    Part(std::string sku, std::string name, std::string category, Money price, bool safetyCritical);
    bool fits(const Device& device) const; // Проверяет совместимость с техникой.
    Money cost(int quantity) const; // Вычисляет закупочную стоимость партии.
    const std::string& sku() const noexcept; // Артикул.
    const std::string& name() const noexcept; // Наименование.
    bool isSafetyCritical() const noexcept; // Признак критичности.

private:
    std::string sku_; // Артикул.
    std::string name_; // Наименование.
    std::string category_; // Совместимая категория.
    Money price_; // Закупочная цена.
    bool safetyCritical_; // Влияние на безопасность.
};
}
