#include "finance/CashRegister.h"
#include "exceptions/PaymentException.h"

namespace repair {
CashRegister::CashRegister()
    : open_(true), nextNumber_(1) {
}

PaymentReceipt CashRegister::takePayment(Invoice& invoice, Money amount, const std::string& method, int day) {
    if (!open_) { throw PaymentException("Касса закрыта"); }
    const int following = addQuantity(nextNumber_, 1);
    Payment payment(nextNumber_, amount, method, day);
    payment.applyTo(invoice);
    payments_.push_back(payment);
    nextNumber_ = following;
    return PaymentReceipt(payment, invoice);
}

void CashRegister::refund(Invoice& invoice, int paymentNumber) {
    if (!open_) { throw PaymentException("Касса закрыта"); }
    const auto found = std::find_if(payments_.begin(), payments_.end(),
        [&](const auto& payment) { return payment.number() == paymentNumber; });
    if (found == payments_.end()) { throw PaymentException("Платёж не найден"); }
    found->refund(invoice);
}

Money CashRegister::revenue(int day) const {
    Money total = 0;
    for (const auto& payment : payments_) {
        if (payment.day() == day && !payment.isRefunded()) { total = addMoney(total, payment.amount()); }
    }
    return total;
}

void CashRegister::close() {
    if (!open_) { throw InvalidStateException("Касса уже закрыта"); }
    open_ = false;
}

void CashRegister::reopen() {
    if (open_) { throw InvalidStateException("Касса уже открыта"); }
    open_ = true;
}

}
