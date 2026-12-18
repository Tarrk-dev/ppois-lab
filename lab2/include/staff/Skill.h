#pragma once
#include "DomainRules.h"
#include "core/Device.h"

namespace repair {

// Квалификация мастера по категории техники.
class Skill {
public:
    static constexpr int minLevel = 1;
    static constexpr int maxLevel = 3;
    static constexpr int hoursForPromotion = 20;
    Skill(std::string category, int level, bool certified);
    // Проверяет подтверждённую квалификацию для устройства.
    bool qualifies(const Device& device, int requiredLevel) const;
    void train(int hours); // Учитывает пройденное обучение.
    void promote(); // Повышает уровень после обучения.
    const std::string& category() const noexcept; // Возвращает категорию.
    int level() const noexcept; // Возвращает квалификационный уровень.

private:
    std::string category_; // Категория техники.
    int level_; // Уровень квалификации.
    int trainingHours_; // Часы обучения.
    bool certified_; // Наличие допуска.
};
}
