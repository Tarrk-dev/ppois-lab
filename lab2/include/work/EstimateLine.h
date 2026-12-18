#pragma once
#include "DomainRules.h"

namespace repair {

// Строка коммерческой сметы ремонта.
class EstimateLine {
public:
    EstimateLine(std::string description, int quantity, Money unitAmount, bool discountable);
    Money total() const; // Вычисляет стоимость позиции.
    Money discountAmount(int percent) const; // Рассчитывает разрешённую скидку позиции.
    std::string summary() const; // Форматирует строку с количеством и ценой.

private:
    std::string description_; // Наименование позиции.
    int quantity_; // Количество.
    Money unitAmount_; // Цена единицы.
    bool discountable_; // Разрешена скидка.
};
}
