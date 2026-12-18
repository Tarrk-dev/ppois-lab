#pragma once
#include "DomainRules.h"
#include "orders/OrderBook.h"
#include "intake/ReceptionDesk.h"
#include "stock/Warehouse.h"
#include "stock/PurchaseOrder.h"
#include "finance/ExpenseLedger.h"
#include "orders/NotificationCenter.h"
#include "orders/DailyReport.h"

namespace repair {

// Ремонтная фирма, объединяющая подразделения и журналы.
class RepairFirm {
public:
    RepairFirm(std::string name, ServicePolicy policy, ReceptionDesk reception, RepairTeam team, Warehouse warehouse, ToolKit tools,
        QualityInspector inspector, ExpenseLedger expenses, OrderBook orders);
    // Принимает устройство в реестр и уведомляет клиента.
    std::shared_ptr<RepairOrder> acceptOrder(IntakeRequest request, IntakeChecklist checklist);
    void notify(const RepairOrder& order); // Передаёт клиенту актуальное состояние заказа в журнал.
    void advanceDay(); // Переводит фирму на следующий рабочий день.
    DailyReport report(int day) const; // Собирает дневные данные подразделений.
    void recordExpense(Expense expense); // Согласует и учитывает расход текущего дня.
    void receivePurchase(PurchaseOrder& purchase, int quantity); // Принимает поставку в складской учёт.
    int day() const noexcept; // Текущий день.
    ReceptionDesk& reception() noexcept; // Приёмная.
    RepairTeam& team() noexcept; // Бригада.
    Warehouse& warehouse() noexcept; // Склад.
    PricingService& pricing() noexcept; // Тарифы.
    ToolKit& tools() noexcept; // Инструменты.
    QualityInspector& inspector() noexcept; // Контролёр.
    CashRegister& cash() noexcept; // Касса.
    WarrantyService& warranties() noexcept; // Гарантийный отдел.
    OrderBook& orders() noexcept; // Реестр заказов.
    NotificationCenter& notifications() noexcept; // Уведомления.
    const ServicePolicy& policy() const noexcept; // Политика.
    const std::string& name() const noexcept; // Название фирмы.

private:
    std::string name_; // Название фирмы.
    ServicePolicy policy_; // Политика обслуживания.
    ReceptionDesk reception_; // Приёмная.
    RepairTeam team_; // Бригада.
    Warehouse warehouse_; // Склад.
    PricingService pricing_; // Расчёт цен.
    ToolKit tools_; // Инструменты.
    QualityInspector inspector_; // Контролёр.
    CashRegister cash_; // Касса.
    WarrantyService warranties_; // Гарантийный отдел.
    ExpenseLedger expenses_; // Расходы.
    OrderBook orders_; // Реестр заказов.
    NotificationCenter notifications_; // Журнал уведомлений.
};
}
