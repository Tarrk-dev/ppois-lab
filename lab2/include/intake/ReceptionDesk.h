#pragma once
#include "DomainRules.h"
#include "intake/Appointment.h"
#include "intake/IntakeReceipt.h"

namespace repair {

// Управление записью клиентов и дневной пропускной способностью.
class ReceptionDesk {
public:
    explicit ReceptionDesk(int dailyCapacity);
    void schedule(Appointment appointment); // Подтверждает запись без пересечений.
    // Принимает устройство с учётом дневного лимита.
    IntakeReceipt accept(IntakeRequest request, IntakeChecklist checklist);
    void advanceDay(); // Переходит к следующему дню и обновляет лимит.
    int scheduledToday() const; // Подсчитывает актуальные записи на сегодня.
    int day() const noexcept; // Возвращает текущий день.

private:
    std::vector<Appointment> appointments_; // Записи клиентов.
    int nextReceipt_; // Следующий номер квитанции.
    int dailyCapacity_; // Максимум приёмов за день.
    int acceptedToday_; // Принято за день.
    int day_; // Текущий день.
};
}
