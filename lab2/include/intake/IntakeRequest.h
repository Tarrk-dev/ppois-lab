#pragma once
#include "DomainRules.h"
#include "core/Customer.h"
#include "core/Device.h"

namespace repair {

// Заявка на приём техники в ремонт.
class IntakeRequest {
public:
    static constexpr int normalPriority = 1;
    static constexpr int urgentPriority = 2;
    IntakeRequest(std::shared_ptr<Customer> customer, Device device, std::string complaint, bool urgent);
    void accept(); // Принимает заявку после проверки клиента.
    int priority() const; // Определяет приоритет обслуживания.
    const std::shared_ptr<Customer>& customer() const noexcept; // Возвращает объект клиента.
    const Device& device() const noexcept; // Возвращает устройство.
    const std::string& complaint() const noexcept; // Возвращает жалобу клиента.
    bool isUrgent() const noexcept; // Возвращает срочность.
    bool isAccepted() const noexcept; // Возвращает признак приёма.

private:
    std::shared_ptr<Customer> customer_; // Клиент как объект.
    Device device_; // Принимаемое устройство.
    std::string complaint_; // Жалоба клиента.
    bool urgent_; // Срочный заказ.
    bool accepted_; // Заявка принята.
};
}
