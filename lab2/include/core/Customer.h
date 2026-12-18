#pragma once
#include "DomainRules.h"
#include "core/ContactInfo.h"
#include "core/Address.h"

namespace repair {

// Клиент ремонтной фирмы и его история обслуживания.
class Customer {
public:
    static constexpr int businessDiscount = 5;
    static constexpr int loyaltyDiscount = 10;
    static constexpr int loyaltyThreshold = 3;
    Customer(std::string name, ContactInfo contact, Address address, bool business);
    int discountPercent() const; // Рассчитывает скидку по истории и типу клиента.
    void recordCompletedRepair(); // Учитывает выданный клиенту ремонт.
    bool canBeNotified() const; // Проверяет возможность уведомить клиента.
    const ContactInfo& contact() const noexcept; // Возвращает контактные данные.
    const Address& address() const noexcept; // Возвращает адрес.
    const std::string& name() const noexcept; // Возвращает имя клиента.
    int completedRepairs() const noexcept; // Возвращает число завершённых ремонтов.

private:
    std::string name_; // Имя клиента.
    ContactInfo contact_; // Контактные данные.
    Address address_; // Адрес.
    bool business_; // Корпоративный клиент.
    int completedRepairs_; // Число завершённых ремонтов.
};
}
