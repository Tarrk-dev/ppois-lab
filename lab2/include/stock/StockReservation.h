#pragma once
#include "DomainRules.h"
#include "stock/StockBatch.h"

namespace repair {

// Временный резерв деталей для ремонта.
class StockReservation {
public:
    StockReservation(std::shared_ptr<StockBatch> batch, int quantity);
    StockReservation(const StockReservation&) = delete;
    StockReservation& operator=(const StockReservation&) = delete;
    void consume(); // Списывает зарезервированные детали.
    void cancel(); // Возвращает резерв в свободный остаток.
    Money value() const; // Рассчитывает закупочную стоимость резерва.
    const Part& part() const noexcept; // Связанная запчасть.
    int quantity() const noexcept; // Количество.
    bool isActive() const noexcept; // Активность.
    ~StockReservation(); // Освобождает незакрытый резерв.

private:
    std::shared_ptr<StockBatch> batch_; // Связанная складская партия.
    int quantity_; // Количество зарезервированных деталей.
    bool active_; // Действующий резерв.
};
}
