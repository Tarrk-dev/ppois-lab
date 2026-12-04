#pragma once
#include "DomainRules.h"

namespace repair {

// Почтовый адрес клиента или мастерской.
class Address {
public:
    Address(std::string city, std::string street, std::string house, std::string postalCode);
    std::string format() const; // Формирует полный адрес для обслуживания.
    bool sameArea(const Address& other) const; // Проверяет нахождение в одной зоне обслуживания.

private:
    std::string city_; // Город.
    std::string street_; // Улица.
    std::string house_; // Дом.
    std::string postalCode_; // Почтовый индекс.
};
}
