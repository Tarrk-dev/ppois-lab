#pragma once
#include "DomainRules.h"

namespace repair {

// Устройство, принимаемое в ремонт.
class Device {
public:
    static constexpr int maxAgeYears = 100;
    static constexpr int extraInspectionAge = 5;
    Device(std::string serial, std::string brand, std::string model, std::string category, int ageYears);
    std::string description() const; // Формирует описание устройства.
    bool matchesCategory(const std::string& category) const; // Определяет совместимость по категории.
    bool sameDevice(const Device& other) const; // Сравнивает идентичность экземпляра устройства.
    bool requiresExtraInspection() const; // Определяет необходимость дополнительной проверки.
    void markRestored(); // Отмечает восстановленное состояние.
    const std::string& serial() const noexcept; // Возвращает серийный номер.
    const std::string& category() const noexcept; // Возвращает категорию.
    bool isWorking() const noexcept; // Возвращает состояние исправности.

private:
    std::string serial_; // Серийный номер.
    std::string brand_; // Производитель.
    std::string model_; // Модель.
    std::string category_; // Категория устройства.
    int ageYears_; // Возраст устройства.
    bool working_; // Признак исправности.
};
}
