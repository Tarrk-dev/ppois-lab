#include "stock/PurchaseOrder.h"

namespace repair {
PurchaseOrder::PurchaseOrder(Supplier supplier, Part part, int quantity, int day)
    : supplier_(std::move(supplier)), part_(std::move(part)), quantity_(quantity), received_(0),
      expectedDay_(supplier_.expectedDay(day)), cancelled_(false) {
    requireRange(quantity_, 1, maxQuantity, "закупка");
}

int PurchaseOrder::remaining() const {
    return cancelled_ ? 0 : quantity_ - received_;
}

std::shared_ptr<StockBatch> PurchaseOrder::receive(int quantity, int day) {
    requireRange(quantity, 1, maxQuantity, "поставка");
    if (quantity > remaining()) { throw InvalidStateException("Поставка сверх заказа"); }
    auto batch = std::make_shared<StockBatch>(part_, supplier_, quantity, day);
    received_ += quantity;
    return batch;
}

void PurchaseOrder::cancel() {
    if (remaining() == 0) { throw InvalidStateException("Заказ уже закрыт"); }
    cancelled_ = true;
}

Money PurchaseOrder::remainingCost() const {
    return part_.cost(remaining());
}

int PurchaseOrder::expectedDay() const noexcept {
    return expectedDay_;
}

}
