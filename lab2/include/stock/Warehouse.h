#pragma once
#include "DomainRules.h"
#include "stock/StockReservation.h"

namespace repair {

// Склад запчастей ремонтной фирмы.
class Warehouse {
public:
    Warehouse(std::string name, Address address, int lowStockLimit);
    void addBatch(const std::shared_ptr<StockBatch>& batch); // Принимает уникальную складскую партию.
    int availableQuantity(const std::string& sku) const; // Суммирует свободный остаток артикула.
    // Резервирует совместимые детали из одной партии.
    std::shared_ptr<StockReservation> reserve(const std::string& sku, int quantity, const Device& device);
    bool needsReorder(const std::string& sku) const; // Определяет необходимость пополнения.
    Money stockValue() const; // Суммирует стоимость склада.
    const std::vector<std::shared_ptr<StockBatch>>& batches() const noexcept; // Партии склада.
    const Address& address() const noexcept; // Адрес.

private:
    std::string name_; // Название склада.
    Address address_; // Адрес склада.
    int lowStockLimit_; // Порог пополнения.
    std::vector<std::shared_ptr<StockBatch>> batches_; // Партии на складе.
};
}
