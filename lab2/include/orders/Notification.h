#pragma once
#include "DomainRules.h"
#include "core/ContactInfo.h"

namespace repair {

// Уведомление клиента о состоянии ремонта.
class Notification {
public:
    Notification(ContactInfo contact, std::string message, int day);
    void send(); // Выбирает канал и имитирует отправку в локальный журнал.
    std::string summary() const; // Формирует запись уведомления.
    int day() const noexcept; // День.
    bool isSent() const noexcept; // Статус.

private:
    ContactInfo contact_; // Контакт получателя.
    std::string message_; // Текст сообщения.
    int day_; // День уведомления.
    std::string destination_; // Выбранный канал.
    bool sent_; // Передано в журнал.
};
}
