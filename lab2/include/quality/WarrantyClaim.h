#pragma once
#include "DomainRules.h"
#include "quality/Warranty.h"

namespace repair {

// Обращение по повторной гарантийной неисправности.
class WarrantyClaim {
public:
    WarrantyClaim(std::shared_ptr<Warranty> warranty, Fault fault, int day);
    bool eligible() const; // Проверяет гарантийность повторного дефекта.
    void submit(); // Регистрирует допустимое обращение.
    void resolve(); // Закрывает обработанное обращение.
    bool isOpen() const; // Определяет незакрытое обращение.
    const Warranty& warranty() const noexcept; // Гарантия.

private:
    std::shared_ptr<Warranty> warranty_; // Связанная гарантия.
    Fault fault_; // Заявленный дефект.
    int day_; // День обращения.
    bool submitted_; // Зарегистрировано.
    bool resolved_; // Рассмотрено.
};
}
