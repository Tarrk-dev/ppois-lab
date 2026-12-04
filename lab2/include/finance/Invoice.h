#pragma once
#include "DomainRules.h"
#include "work/Estimate.h"

namespace repair {

// Счёт по согласованной смете.
class Invoice {
public:
    Invoice(Estimate estimate, int number, int day);
    Money remaining() const; // Вычисляет задолженность.
    void accept(Money amount); // Принимает полную или частичную оплату.
    void refund(Money amount); // Учитывает возврат оплаты.
    bool isPaid() const; // Проверяет полную оплату.
    void cancel(); // Аннулирует только неоплаченный счёт.
    int number() const noexcept; // Номер.
    int day() const noexcept; // День счёта.
    Money paid() const noexcept; // Оплаченная сумма.
    Money total() const; // Итог согласованной сметы.

private:
    Estimate estimate_; // Согласованная смета.
    int number_; // Номер счёта.
    int day_; // День выставления.
    Money paid_; // Сумма оплаты.
    bool voided_; // Аннулирование.
};
}
