#include "stock/StockReservation.h"

namespace repair {
StockReservation::StockReservation(std::shared_ptr<StockBatch> batch, int quantity)
    : batch_(std::move(batch)), quantity_(quantity), active_(false) {
    if (!batch_) { throw InvalidDataException("Нет партии"); }
    batch_->reserve(quantity_);
    active_ = true;
}

void StockReservation::consume() {
    if (!active_) { throw InvalidStateException("Резерв закрыт"); }
    batch_->consumeReserved(quantity_);
    active_ = false;
}

void StockReservation::cancel() {
    if (!active_) { throw InvalidStateException("Резерв закрыт"); }
    batch_->release(quantity_);
    active_ = false;
}

Money StockReservation::value() const {
    return batch_->part().cost(quantity_);
}

const Part& StockReservation::part() const noexcept {
    return batch_->part();
}

int StockReservation::quantity() const noexcept {
    return quantity_;
}

bool StockReservation::isActive() const noexcept {
    return active_;
}

StockReservation::~StockReservation() {
    if (active_) { batch_->release(quantity_); }
}

}
