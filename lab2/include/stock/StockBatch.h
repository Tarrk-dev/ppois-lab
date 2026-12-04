#pragma once
#include "DomainRules.h"
#include "stock/Part.h"
#include "stock/Supplier.h"

namespace repair {

// Складская партия деталей от поставщика.
class StockBatch {
public:
    StockBatch(Part part, Supplier supplier, int quantity, int receivedDay);
    int available() const; // Вычисляет свободный остаток.
    void reserve(int quantity); // Резервирует свободные детали.
    bool release(int quantity) noexcept; // Снимает резерв.
    void consumeReserved(int quantity); // Списывает детали из партии.
    Money stockValue() const; // Вычисляет стоимость остатка.
    const Part& part() const noexcept; // Связанная деталь.
    const Supplier& supplier() const noexcept; // Связанный поставщик.
    int receivedDay() const noexcept; // День поступления.

private:
    Part part_; // Характеристики детали.
    Supplier supplier_; // Поставщик партии.
    int quantity_; // Фактический остаток.
    int reserved_; // Зарезервированное количество.
    int receivedDay_; // День поступления.
};
}
