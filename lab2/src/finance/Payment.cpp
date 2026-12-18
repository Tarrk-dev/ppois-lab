#include "finance/Payment.h"
#include "exceptions/PaymentException.h"

namespace repair {
Payment::Payment(int number, Money amount, std::string method, int day)
    : number_(number), amount_(amount), method_(std::move(method)), day_(day), invoiceNumber_(0),
      refunded_(false) {
    requireRange(number_, 1, maxQuantity, "номер платежа");
    requireMoney(amount_);
    if (amount_ == 0 || (method_ != "cash" && method_ != "card")) { throw PaymentException("Неверная сумма или способ оплаты"); }
    requireRange(day_, 1, maxDay, "день оплаты");
}

void Payment::applyTo(Invoice& invoice) {
    if (invoiceNumber_ != 0 || day_ < invoice.day()) { throw PaymentException("Платёж уже проведён или дата неверна"); }
    invoice.accept(amount_);
    invoiceNumber_ = invoice.number();
}

void Payment::refund(Invoice& invoice) {
    if (!belongsTo(invoice) || refunded_) { throw PaymentException("Нельзя вернуть платёж"); }
    invoice.refund(amount_);
    refunded_ = true;
}

bool Payment::belongsTo(const Invoice& invoice) const {
    return invoiceNumber_ != 0 && invoice.number() == invoiceNumber_;
}

std::string Payment::summary() const {
    return "Платёж " + std::to_string(number_) + ": " + std::to_string(amount_) + " (" + method_ + ")";
}

Money Payment::amount() const noexcept {
    return amount_;
}

int Payment::number() const noexcept {
    return number_;
}

int Payment::day() const noexcept {
    return day_;
}

bool Payment::isRefunded() const noexcept {
    return refunded_;
}

}
