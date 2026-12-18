#pragma once
#include "DomainRules.h"
#include "core/Customer.h"

namespace repair {

// Предварительная запись клиента на приём.
class Appointment {
public:
    static constexpr int dayMinutes = 24 * minutesPerHour;
    Appointment(std::shared_ptr<Customer> customer, int day, int startMinute, int duration);
    void confirm(); // Подтверждает запись при наличии связи.
    bool overlaps(const Appointment& other) const; // Определяет пересечение временных интервалов.
    void cancel(); // Отменяет подтверждённую запись.
    int day() const noexcept; // Возвращает день записи.
    bool isConfirmed() const noexcept; // Возвращает статус записи.

private:
    std::shared_ptr<Customer> customer_; // Записавшийся клиент.
    int day_; // День записи.
    int startMinute_; // Начало в минутах.
    int duration_; // Длительность записи.
    bool confirmed_; // Подтверждение записи.
};
}
