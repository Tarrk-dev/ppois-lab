#pragma once
#include "DomainRules.h"
#include "diagnosis/Symptom.h"

namespace repair {

// Выявленная неисправность устройства.
class Fault {
public:
    Fault(std::string code, std::string description, int severity, bool repairable, bool replacement, bool safetyRisk);
    int priority() const; // Вычисляет приоритет устранения дефекта.
    bool requiresReplacement() const; // Определяет необходимость запасной части.
    bool matches(const Fault& other) const; // Сравнивает тип и описание дефекта.
    bool canRepair() const noexcept; // Возвращает ремонтопригодность.
    bool isSafetyRisk() const noexcept; // Возвращает наличие опасности.
    const std::string& code() const noexcept; // Возвращает код.
    const std::string& description() const noexcept; // Возвращает описание.

private:
    std::string code_; // Код неисправности.
    std::string description_; // Описание дефекта.
    int severity_; // Тяжесть дефекта.
    bool repairable_; // Ремонтопригодность.
    bool replacement_; // Требуется запчасть.
    bool safetyRisk_; // Риск для безопасности.
};
}
