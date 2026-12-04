#pragma once
#include "DomainRules.h"
#include "quality/WarrantyClaim.h"
#include "quality/InspectionReport.h"
#include "diagnosis/DiagnosticReport.h"
#include "work/ServicePolicy.h"

namespace repair {

// Учёт выданных гарантий и повторных обращений.
class WarrantyService {
public:
    WarrantyService();
    // Выдаёт гарантию после успешного контроля.
    std::shared_ptr<Warranty> issue(const InspectionReport& report, const DiagnosticReport& diagnosis, const ServicePolicy& policy, int day);
    // Регистрирует обращение по выданной гарантии.
    int submit(const std::shared_ptr<Warranty>& warranty, const Fault& fault, int day);
    void resolve(int number); // Закрывает указанное обращение.
    int openCount() const; // Подсчитывает открытые обращения.

private:
    std::vector<std::shared_ptr<Warranty>> warranties_; // Выданные гарантии.
    std::vector<WarrantyClaim> claims_; // Гарантийные обращения.
    int resolvedCount_; // Рассмотрено обращений.
};
}
