#pragma once
#include "DomainRules.h"
#include "quality/QualityChecklist.h"
#include "staff/Employee.h"

namespace repair {

// Заключение контролёра о пригодности техники к выдаче.
class InspectionReport {
public:
    InspectionReport(QualityChecklist checklist, Employee inspector, int day);
    bool permitsRelease(const Device& device) const; // Разрешает выдачу именно проверенного устройства.
    std::string summary() const; // Формирует заключение контролёра.
    int day() const noexcept; // День.
    const QualityChecklist& checklist() const noexcept; // Акт.

private:
    QualityChecklist checklist_; // Закрытый акт испытаний.
    Employee inspector_; // Контролёр качества.
    int day_; // День проверки.
};
}
