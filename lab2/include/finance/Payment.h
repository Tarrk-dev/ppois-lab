#pragma once
#include "DomainRules.h"
#include "finance/Invoice.h"

namespace repair {

// Платёж, применяемый к конкретному счёту.
class Payment {
public:
    Payment(int number, Money amount, std::string method, int day);
    void applyTo(Invoice& invoice); // Проводит платёж по переданному объекту счёта.
    void refund(Invoice& invoice); // Возвращает проведённый платёж.
    bool belongsTo(const Invoice& invoice) const; // Сверяет документ счёта с проведённым платежом.
    std::string summary() const; // Формирует сведения о платеже.
    Money amount() const noexcept; // Сумма.
    int number() const noexcept; // Номер.
    int day() const noexcept; // День.
    bool isRefunded() const noexcept; // Возврат.

private:
    int number_; // Номер платежа.
    Money amount_; // Сумма.
    std::string method_; // Способ оплаты.
    int day_; // День оплаты.
    int invoiceNumber_; // Номер связанного счёта для учёта.
    bool refunded_; // Возвращён.
};
}
