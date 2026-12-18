#include "stock/StockBatch.h"
#include "exceptions/InsufficientStockException.h"

namespace repair {
StockBatch::StockBatch(Part part, Supplier supplier, int quantity, int receivedDay)
    : part_(std::move(part)), supplier_(std::move(supplier)), quantity_(quantity), reserved_(0),
      receivedDay_(receivedDay) {
    requireRange(quantity_, 1, maxQuantity, "партия");
    requireRange(receivedDay_, 1, maxDay, "поступление");
}

int StockBatch::available() const {
    return quantity_ - reserved_;
}

void StockBatch::reserve(int quantity) {
    requireRange(quantity, 1, maxQuantity, "резерв");
    if (quantity > available()) { throw InsufficientStockException("Недостаточно деталей"); }
    reserved_ += quantity;
}

bool StockBatch::release(int quantity) noexcept {
    if (quantity <= 0 || quantity > reserved_) { return false; }
    reserved_ -= quantity;
    return true;
}

void StockBatch::consumeReserved(int quantity) {
    if (!release(quantity)) { throw InvalidStateException("Нет такого резерва"); }
    quantity_ -= quantity;
}

Money StockBatch::stockValue() const {
    return part_.cost(quantity_);
}

const Part& StockBatch::part() const noexcept {
    return part_;
}

const Supplier& StockBatch::supplier() const noexcept {
    return supplier_;
}

int StockBatch::receivedDay() const noexcept {
    return receivedDay_;
}

}
