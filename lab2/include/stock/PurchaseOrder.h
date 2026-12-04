#pragma once
#include "DomainRules.h"
#include "stock/StockBatch.h"

namespace repair {

// Заявка на закупку запасных частей.
class PurchaseOrder {
public:
    PurchaseOrder(Supplier supplier, Part part, int quantity, int day);
    int remaining() const; // Вычисляет недопоставленное количество.
    std::shared_ptr<StockBatch> receive(int quantity, int day); // Принимает часть поставки и создаёт партию.
    void cancel(); // Отменяет неполученный остаток.
    Money remainingCost() const; // Рассчитывает стоимость недопоставленных деталей.
    int expectedDay() const noexcept; // Ожидаемый день.

private:
    Supplier supplier_; // Выбранный поставщик.
    Part part_; // Заказываемая запчасть.
    int quantity_; // Заказанное количество.
    int received_; // Получено деталей.
    int expectedDay_; // Ожидаемая дата.
    bool cancelled_; // Отмена заказа.
};
}
