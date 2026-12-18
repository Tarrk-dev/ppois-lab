#pragma once
#include "DomainRules.h"
#include "core/Device.h"

namespace repair {

// Отдельная технологическая операция ремонта.
class RepairTask {
public:
    RepairTask(std::string description, std::string category, int plannedMinutes, bool needsPart);
    bool matches(const Device& device) const; // Проверяет применимость операции.
    int remaining() const; // Вычисляет оставшуюся работу.
    void record(int minutes); // Регистрирует выполненную часть операции.
    bool isComplete() const; // Проверяет завершённость операции.
    int plannedMinutes() const noexcept; // Длительность.
    bool needsPart() const noexcept; // Потребность в деталях.
    const std::string& description() const noexcept; // Название операции.

private:
    std::string description_; // Описание операции.
    std::string category_; // Категория техники.
    int plannedMinutes_; // Плановая длительность.
    int spentMinutes_; // Затраченные минуты.
    bool needsPart_; // Нужна запчасть.
};
}
