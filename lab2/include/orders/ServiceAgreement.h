#pragma once
#include "DomainRules.h"
#include "core/Customer.h"
#include "work/Estimate.h"

namespace repair {

// Согласие клиента на смету и срок исполнения.
class ServiceAgreement {
public:
    ServiceAgreement(std::shared_ptr<Customer> customer, Estimate estimate, int dueDay);
    void authorize(int day); // Подписывает договор в допустимый срок.
    bool permitsStart(int day) const; // Проверяет согласие клиента и срок начала ремонта.
    void withdraw(); // Отзывает согласие на работы.
    Money agreedPrice() const; // Определяет согласованную цену.
    int dueDay() const noexcept; // Крайний день.

private:
    std::shared_ptr<Customer> customer_; // Сторона договора.
    Estimate estimate_; // Согласованная стоимость.
    int dueDay_; // Крайний срок начала работ.
    int signedDay_; // День согласования.
    bool withdrawn_; // Договор отозван.
};
}
