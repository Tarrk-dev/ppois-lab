#pragma once
#include "DomainRules.h"

namespace repair {

// Дневной отчёт о движении заказов и денежных средств.
class DailyReport {
public:
    DailyReport(int day, int received, int delivered, Money revenue, Money expenses, int notifications);
    Money netCashFlow() const; // Вычисляет разницу поступлений и расходов.
    std::string summary() const; // Формирует управленческий отчёт.

private:
    int day_; // День отчёта.
    int received_; // Число принятых.
    int delivered_; // Число выданных.
    Money revenue_; // Выручка.
    Money expenses_; // Расходы.
    int notifications_; // Уведомления.
};
}
