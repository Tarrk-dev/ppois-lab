#pragma once
#include "DomainRules.h"
#include "quality/InspectionReport.h"

namespace repair {

// Сотрудник, допущенный к контролю качества определённой техники.
class QualityInspector {
public:
    QualityInspector(Employee employee, std::vector<std::string> categories);
    bool canInspect(const Device& device) const; // Проверяет полномочия контролёра.
    InspectionReport inspect(QualityChecklist checklist, int day); // Проводит контроль и учитывает результаты.
    int failurePercent() const; // Вычисляет процент отклонённых устройств.

private:
    Employee employee_; // Данные контролёра.
    std::vector<std::string> categories_; // Допущенные категории.
    int inspected_; // Всего проверено.
    int rejected_; // Отклонено.
};
}
