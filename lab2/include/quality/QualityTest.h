#pragma once
#include "DomainRules.h"

namespace repair {

// Испытание отремонтированной техники.
class QualityTest {
public:
    QualityTest(std::string name, bool required);
    void run(bool result); // Регистрирует результат испытания.
    bool blocksRelease() const; // Определяет, препятствует ли испытание выдаче.
    void reset(); // Сбрасывает результат для повторной проверки.
    const std::string& name() const noexcept; // Название.
    bool isRequired() const noexcept; // Обязательность.
    bool isPerformed() const noexcept; // Выполнение.
    bool passed() const noexcept; // Результат.

private:
    std::string name_; // Название испытания.
    bool required_; // Обязательность.
    bool performed_; // Испытание проведено.
    bool passed_; // Успешность.
};
}
