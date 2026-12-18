#pragma once
#include "DomainRules.h"
#include "orders/Notification.h"
#include "core/Customer.h"

namespace repair {

// Локальный журнал уведомлений ремонтной фирмы.
class NotificationCenter {
public:
    NotificationCenter();
    // Создаёт уведомление по контактам реального клиента.
    void notify(const Customer& customer, const std::string& message, int day);
    int countOn(int day) const; // Подсчитывает сообщения за день.
    const std::vector<Notification>& history() const noexcept; // История уведомлений.
    int sentCount() const noexcept; // Число сообщений.

private:
    std::vector<Notification> notifications_; // Зарегистрированные уведомления.
    int sentCount_; // Количество переданных уведомлений.
};
}
