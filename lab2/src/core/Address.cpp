#include "core/Address.h"

namespace repair {
Address::Address(std::string city, std::string street, std::string house, std::string postalCode)
    : city_(std::move(city)), street_(std::move(street)), house_(std::move(house)),
      postalCode_(std::move(postalCode)) {
    requireText(city_, "город");
    requireText(street_, "улица");
    requireText(house_, "дом");
    requireText(postalCode_, "индекс");
}

std::string Address::format() const {
    return postalCode_ + ", " + city_ + ", " + street_ + ", " + house_;
}

bool Address::sameArea(const Address& other) const {
    return city_ == other.city_ && postalCode_ == other.postalCode_;
}

}
