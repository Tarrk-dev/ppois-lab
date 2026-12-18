#pragma once
#include "DomainRules.h"
#include "finance/Payment.h"

namespace repair {

// Подтверждение проведённого платежа.
class PaymentReceipt {
public:
    PaymentReceipt(Payment payment, Invoice invoice);
    bool closesInvoice() const; // Подтверждает погашение задолженности.
    std::string summary() const; // Формирует кассовый чек.
    const Payment& payment() const noexcept; // Платёж.

private:
    Payment payment_; // Данные платежа.
    Invoice invoice_; // Снимок счёта после оплаты.
    Money balanceDue_; // Остаток к оплате.
};
}
