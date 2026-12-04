#pragma once
#include "DomainRules.h"
#include "diagnosis/DiagnosticReport.h"
#include "work/RepairTask.h"

namespace repair {

// Последовательность операций по результатам диагностики.
class RepairPlan {
public:
    explicit RepairPlan(DiagnosticReport report);
    void addTask(const RepairTask& task); // Дополняет открытый план новыми подходящими операциями.
    void approve(); // Согласует полный план ремонта.
    int plannedDuration() const; // Суммирует длительности операций.
    bool requiresPart() const; // Проверяет потребность в деталях.
    bool canPerform(int minutes) const; // Проверяет допустимость очередного шага.
    int nextRemaining() const; // Находит остаток ближайшей незавершённой операции.
    void performNext(int minutes); // Регистрирует прогресс первой незавершённой операции.
    bool isComplete() const; // Проверяет завершение всего плана.
    const DiagnosticReport& report() const noexcept; // Исходная диагностика.
    bool isApproved() const noexcept; // Согласование.
    const std::vector<RepairTask>& tasks() const noexcept; // Операции.

private:
    DiagnosticReport report_; // Отчёт диагностики.
    std::vector<RepairTask> tasks_; // Операции ремонта.
    bool approved_; // План согласован технически.
};
}
