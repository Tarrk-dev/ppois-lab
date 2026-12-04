#pragma once
#include "DomainRules.h"
#include "core/Device.h"

namespace repair {

// Инструмент с ограниченным ресурсом до обслуживания.
class Tool {
public:
    Tool(std::string name, std::string category, int serviceLimit);
    bool suitable(const Device& device) const; // Проверяет назначение инструмента.
    bool ready() const; // Проверяет оставшийся ресурс.
    void use(const Device& device); // Учитывает применение подходящего инструмента.
    void service(); // Восстанавливает ресурс после обслуживания.
    const std::string& name() const noexcept; // Название.

private:
    std::string name_; // Название инструмента.
    std::string category_; // Категория техники.
    int serviceLimit_; // Максимальное число применений.
    int uses_; // Применений после обслуживания.
};
}
