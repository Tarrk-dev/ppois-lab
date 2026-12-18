#pragma once
#include "DomainRules.h"
#include "core/Device.h"

namespace repair {

// Правила сроков, диагностики, срочности и гарантии.
class ServicePolicy {
public:
    ServicePolicy(Money diagnosticFee, int urgentPercent, int warrantyDays, int repairDays);
    int dueDay(int day, bool urgent) const; // Определяет обещанный срок по срочности.
    int warrantyDays(const Device& device) const; // Определяет договорный срок гарантии с учётом возраста.
    Money diagnosticFee() const noexcept; // Тариф диагностики.
    int urgentPercent() const noexcept; // Процент срочности.

private:
    Money diagnosticFee_; // Плата за диагностику.
    int urgentPercent_; // Надбавка срочности.
    int warrantyDays_; // Стандартная гарантия.
    int repairDays_; // Стандартный срок ремонта.
};
}
