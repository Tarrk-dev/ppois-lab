#pragma once
#include "DomainRules.h"

namespace repair {

// Наблюдаемый признак неисправности.
class Symptom {
public:
    static constexpr int minSeverity = 1;
    static constexpr int maxSeverity = 3;
    Symptom(std::string description, int severity, bool intermittent, bool safetyRisk);
    int priority() const; // Определяет приоритет с учётом безопасности.
    bool requiresLongObservation() const; // Определяет необходимость повторного наблюдения.
    bool requiresIsolation() const noexcept; // Возвращает наличие риска.
    const std::string& description() const noexcept; // Возвращает описание.

private:
    std::string description_; // Описание симптома.
    int severity_; // Тяжесть от 1 до 3.
    bool intermittent_; // Периодический характер.
    bool safetyRisk_; // Риск для безопасности.
};
}
