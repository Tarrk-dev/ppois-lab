#pragma once
#include "DomainRules.h"
#include "work/RepairPlan.h"
#include "staff/WorkAssignment.h"
#include "stock/StockReservation.h"
#include "stock/ToolKit.h"

namespace repair {

// Выполнение согласованного плана назначенным мастером.
class RepairJob {
public:
    RepairJob(RepairPlan plan, std::shared_ptr<WorkAssignment> assignment, std::vector<std::shared_ptr<StockReservation>> parts);
    RepairJob(const RepairJob&) = delete;
    RepairJob& operator=(const RepairJob&) = delete;
    void performNext(int minutes, ToolKit& tools); // Выполняет очередной шаг с учётом оборудования и времени.
    void finish(); // Закрывает работу, списывает детали и освобождает мастера.
    void cancel(); // Отменяет незавершённую работу и возвращает ресурсы.
    Money actualCost() const; // Вычисляет затраты на труд и детали.
    const RepairPlan& plan() const noexcept; // Текущий план.
    const WorkAssignment& assignment() const noexcept; // Назначенный мастер.
    bool isFinished() const noexcept; // Завершение.

private:
    RepairPlan plan_; // План операций.
    std::shared_ptr<WorkAssignment> assignment_; // Назначение мастера.
    std::vector<std::shared_ptr<StockReservation>> parts_; // Резервы деталей.
    bool finished_; // Ремонт завершён.
    bool cancelled_; // Ремонт отменён.
};
}
