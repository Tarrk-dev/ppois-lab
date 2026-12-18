#pragma once
#include "DomainRules.h"
#include "core/ContactInfo.h"

namespace repair {

// Сотрудник ремонтной фирмы.
class Employee {
public:
    Employee(std::string id, std::string name, ContactInfo contact, std::string position, Money hourlyRate);
    Money laborCost(int minutes) const; // Рассчитывает стоимость рабочего времени с округлением вверх.
    void deactivate(); // Прекращает доступность сотрудника.
    bool canContact() const; // Проверяет возможность связаться с действующим сотрудником.
    const std::string& id() const noexcept; // Возвращает табельный номер.
    const std::string& name() const noexcept; // Возвращает имя.
    const std::string& position() const noexcept; // Возвращает должность.
    bool isActive() const noexcept; // Возвращает активность.

private:
    std::string id_; // Табельный номер.
    std::string name_; // Имя.
    ContactInfo contact_; // Контакты.
    std::string position_; // Должность.
    Money hourlyRate_; // Почасовая ставка.
    bool active_; // Активность сотрудника.
};
}
