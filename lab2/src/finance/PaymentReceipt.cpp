#include "finance/PaymentReceipt.h"
#include "exceptions/PaymentException.h"

namespace repair {
PaymentReceipt::PaymentReceipt(Payment payment, Invoice invoice)
    : payment_(std::move(payment)), invoice_(std::move(invoice)), balanceDue_(invoice_.remaining()) {
    if (!payment_.belongsTo(invoice_) || payment_.isRefunded()) { throw PaymentException("Платёж не соответствует счёту"); }
}

bool PaymentReceipt::closesInvoice() const {
    return invoice_.isPaid() && balanceDue_ == 0;
}

std::string PaymentReceipt::summary() const {
    return payment_.summary() + "; счет " + std::to_string(invoice_.number()) + "; остаток " + std::to_string(balanceDue_);
}

const Payment& PaymentReceipt::payment() const noexcept {
    return payment_;
}

}
