#pragma once
#include "DomainRules.h"
#include "finance/Expense.h"

namespace repair {

// Реестр расходов фирмы с бюджетным ограничением.
class ExpenseLedger {
public:
    ExpenseLedger(std::string name, Money budget);
    Money spent() const; // Суммирует расходы.
    Money remaining() const; // Рассчитывает свободный бюджет.
    void record(const Expense& expense); // Регистрирует утверждённый расход в пределах бюджета.
    Money spentOn(int day) const; // Считает расходы за выбранный день.
    Money totalByCategory(const std::string& category) const; // Суммирует расходы по назначению.

private:
    std::string name_; // Название реестра.
    Money budget_; // Лимит бюджета.
    std::vector<Expense> expenses_; // Утверждённые расходы.
};
}
