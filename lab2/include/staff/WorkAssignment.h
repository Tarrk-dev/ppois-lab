#pragma once
#include "DomainRules.h"
#include "staff/Technician.h"

namespace repair {

// Назначение мастера на ремонт устройства.
class WorkAssignment {
public:
    WorkAssignment(std::shared_ptr<Technician> technician, Device device, int plannedMinutes, int requiredLevel);
    WorkAssignment(const WorkAssignment&) = delete;
    WorkAssignment& operator=(const WorkAssignment&) = delete;
    void start(); // Начинает назначение и резервирует время мастера.
    bool canRecord(int minutes) const; // Проверяет возможность записать затраченное время.
    void record(int minutes); // Учитывает выполненную работу в пределах назначения.
    int remaining() const; // Рассчитывает остаток рабочего времени назначения.
    void complete(); // Завершает назначение и освобождает мастера.
    void cancel(); // Отменяет назначение и освобождает время.
    Money actualCost() const; // Рассчитывает фактическую стоимость труда.
    const Technician& technician() const noexcept; // Возвращает связанного мастера.
    const Device& device() const noexcept; // Возвращает устройство.
    bool isActive() const noexcept; // Возвращает признак активного назначения.
    int spentMinutes() const noexcept; // Возвращает потраченное время.
    ~WorkAssignment(); // Освобождает время при уничтожении.

private:
    std::shared_ptr<Technician> technician_; // Связанный мастер.
    Device device_; // Устройство.
    int plannedMinutes_; // Плановые минуты.
    int spentMinutes_; // Фактические минуты.
    bool active_; // Время зарезервировано.
    bool finished_; // Работа завершена или отменена.
    int requiredLevel_; // Необходимая квалификация.
};
}
