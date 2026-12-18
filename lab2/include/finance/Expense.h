#pragma once
#include "DomainRules.h"

namespace repair {

// Расход фирмы, подлежащий согласованию.
class Expense {
public:
    Expense(std::string category, Money amount, int day, std::string description);
    void approve(Money limit); // Утверждает расход в пределах лимита.
    bool isFor(const std::string& category) const; // Классифицирует расход.
    Money amount() const noexcept; // Сумма.
    int day() const noexcept; // День.
    bool isApproved() const noexcept; // Согласование.

private:
    std::string category_; // Категория расхода.
    Money amount_; // Сумма.
    int day_; // День расхода.
    std::string description_; // Назначение расхода.
    bool approved_; // Расход утверждён.
};
}
