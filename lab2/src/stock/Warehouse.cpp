#include "stock/Warehouse.h"
#include "exceptions/InsufficientStockException.h"
#include "exceptions/IncompatiblePartException.h"

namespace repair {
Warehouse::Warehouse(std::string name, Address address, int lowStockLimit)
    : name_(std::move(name)), address_(std::move(address)), lowStockLimit_(lowStockLimit) {
    requireText(name_, "склад");
    requireRange(lowStockLimit_, 0, maxQuantity, "порог запаса");
}

void Warehouse::addBatch(const std::shared_ptr<StockBatch>& batch) {
    if (!batch || std::find(batches_.begin(), batches_.end(), batch) != batches_.end()) {
        throw InvalidDataException("Неверная или повторная партия");
    }
    batches_.push_back(batch);
}

int Warehouse::availableQuantity(const std::string& sku) const {
    int total = 0;
    for (const auto& batch : batches_) {
        if (batch->part().sku() == sku) { total = addQuantity(total, batch->available()); }
    }
    return total;
}

std::shared_ptr<StockReservation> Warehouse::reserve(const std::string& sku, int quantity, const Device& device) {
    requireRange(quantity, 1, maxQuantity, "резерв");
    for (const auto& batch : batches_) {
        if (batch->part().sku() != sku) { continue; }
        if (!batch->part().fits(device)) { throw IncompatiblePartException("Несовместимая деталь"); }
        if (batch->available() >= quantity) { return std::make_shared<StockReservation>(batch, quantity); }
    }
    throw InsufficientStockException("Нет достаточного остатка в одной партии");
}

bool Warehouse::needsReorder(const std::string& sku) const {
    return availableQuantity(sku) <= lowStockLimit_;
}

Money Warehouse::stockValue() const {
    return std::accumulate(batches_.begin(), batches_.end(), Money{0},
        [](Money total, const auto& batch) { return addMoney(total, batch->stockValue()); });
}

const std::vector<std::shared_ptr<StockBatch>>& Warehouse::batches() const noexcept {
    return batches_;
}

const Address& Warehouse::address() const noexcept {
    return address_;
}

}
