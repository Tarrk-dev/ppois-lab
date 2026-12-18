#pragma once
#include "DomainRules.h"

namespace repair {

// Измерение диагностического параметра.
class DiagnosticCheck {
public:
    DiagnosticCheck(std::string name, int expected, int tolerance);
    void perform(int measurement); // Выполняет измерение с валидацией.
    int deviation() const; // Рассчитывает отклонение от норматива.
    bool passed() const; // Проверяет попадание в допустимый диапазон.
    const std::string& name() const noexcept; // Возвращает название измерения.
    bool isPerformed() const noexcept; // Возвращает признак выполнения.

private:
    std::string name_; // Название измерения.
    int expected_; // Норматив.
    int tolerance_; // Допуск.
    int measured_; // Измеренное значение.
    bool performed_; // Измерение выполнено.
};
}
