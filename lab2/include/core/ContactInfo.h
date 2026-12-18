#pragma once
#include "DomainRules.h"

namespace repair {

// Контактные данные с проверкой доступного канала связи.
class ContactInfo {
public:
    ContactInfo(std::string phone, std::string email, bool preferPhone);
    bool canCall() const; // Проверяет наличие номера с цифрами.
    bool canEmail() const; // Проверяет базовый формат адреса.
    std::string destination() const; // Выбирает доступный адрес связи.
    const std::string& phone() const noexcept; // Возвращает номер телефона.
    const std::string& email() const noexcept; // Возвращает электронную почту.

private:
    std::string phone_; // Телефон.
    std::string email_; // Электронная почта.
    bool preferPhone_; // Предпочтение телефонного канала.
};
}
