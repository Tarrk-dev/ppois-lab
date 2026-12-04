#pragma once
#include "DomainRules.h"
#include "stock/Tool.h"

namespace repair {

// Комплект оборудования мастерской.
class ToolKit {
public:
    explicit ToolKit(std::string name);
    void addTool(const Tool& tool); // Добавляет инструмент без дубликатов.
    bool canUse(const Device& device) const; // Проверяет доступность инструмента.
    void useFor(const Device& device); // Использует первый готовый инструмент.
    void serviceAll(); // Обслуживает весь комплект.
    int applications() const noexcept; // Число применений.

private:
    std::string name_; // Название комплекта.
    std::vector<Tool> tools_; // Инструменты.
    int applications_; // Общее число применений.
};
}
