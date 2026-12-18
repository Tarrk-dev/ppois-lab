#pragma once
#include "DomainRules.h"
#include "finance/PaymentReceipt.h"

namespace repair {

// Касса с учётом платежей и смены.
class CashRegister {
public:
    CashRegister();
    // Проводит платёж и выдаёт чек.
    PaymentReceipt takePayment(Invoice& invoice, Money amount, const std::string& method, int day);
    void refund(Invoice& invoice, int paymentNumber); // Возвращает платёж по журналу кассы.
    Money revenue(int day) const; // Считает выручку дня без возвращённых платежей.
    void close(); // Закрывает смену.
    void reopen(); // Открывает новую смену.

private:
    std::vector<Payment> payments_; // Журнал платежей.
    bool open_; // Открытая смена.
    int nextNumber_; // Следующий номер платежа.
};
}
