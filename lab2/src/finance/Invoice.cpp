#include "finance/Invoice.h"
#include "exceptions/PaymentException.h"

namespace repair {
Invoice::Invoice(Estimate estimate, int number, int day)
    : estimate_(std::move(estimate)), number_(number), day_(day), paid_(0), voided_(false) {
    if (!estimate_.isApproved()) { throw PaymentException("Смета не согласована"); }
    requireRange(number_, 1, maxQuantity, "номер счёта");
    requireRange(day_, 1, maxDay, "день счёта");
}

Money Invoice::remaining() const {
    return voided_ ? 0 : estimate_.total() - paid_;
}

void Invoice::accept(Money amount) {
    requireMoney(amount);
    if (voided_ || amount == 0 || amount > remaining()) { throw PaymentException("Недопустимая оплата"); }
    paid_ = addMoney(paid_, amount);
}

void Invoice::refund(Money amount) {
    requireMoney(amount);
    if (voided_ || amount == 0 || amount > paid_) { throw PaymentException("Недопустимый возврат"); }
    paid_ -= amount;
}

bool Invoice::isPaid() const {
    return !voided_ && remaining() == 0;
}

void Invoice::cancel() {
    if (paid_ != 0 || voided_) { throw PaymentException("Счёт нельзя аннулировать"); }
    voided_ = true;
}

int Invoice::number() const noexcept {
    return number_;
}

int Invoice::day() const noexcept {
    return day_;
}

Money Invoice::paid() const noexcept {
    return paid_;
}

Money Invoice::total() const {
    return estimate_.total();
}

}
