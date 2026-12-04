#pragma once
#include "DomainRules.h"
#include "work/EstimateLine.h"

namespace repair {

// Смета работ, деталей, скидки и срочности.
class Estimate {
public:
    Estimate(int discountPercent, int urgentPercent);
    void addLine(const EstimateLine& line); // Дополняет несогласованную смету.
    Money subtotal() const; // Суммирует позиции.
    Money discountAmount() const; // Суммирует применимые скидки.
    Money total() const; // Вычисляет итог со скидкой и срочностью.
    void approve(); // Фиксирует согласованную стоимость.
    bool isApproved() const noexcept; // Согласование.
    const std::vector<EstimateLine>& lines() const noexcept; // Строки.

private:
    std::vector<EstimateLine> lines_; // Позиции сметы.
    int discountPercent_; // Скидка клиента.
    int urgentPercent_; // Надбавка срочности.
    bool approved_; // Согласование клиентом.
};
}
