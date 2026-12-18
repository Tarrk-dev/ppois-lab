#pragma once
#include "DomainRules.h"
#include "core/ContactInfo.h"
#include "core/Address.h"

namespace repair {

// Поставщик запасных частей.
class Supplier {
public:
    Supplier(std::string name, ContactInfo contact, Address address, int leadDays);
    void approve(); // Допускает поставщика с доступным контактом.
    int expectedDay(int day) const; // Рассчитывает день доставки после допуска.
    bool servesArea(const Address& address) const; // Определяет местного поставщика.
    const std::string& name() const noexcept; // Название поставщика.

private:
    std::string name_; // Название организации.
    ContactInfo contact_; // Контакты поставщика.
    Address address_; // Адрес поставщика.
    int leadDays_; // Срок поставки.
    bool approved_; // Допуск к закупкам.
};
}
