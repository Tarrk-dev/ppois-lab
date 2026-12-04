#pragma once
#include "DomainRules.h"
#include "core/Device.h"
#include "diagnosis/Fault.h"

namespace repair {

// Гарантия на устранённые неисправности конкретного устройства.
class Warranty {
public:
    Warranty(Device device, std::vector<Fault> faults, int startDay, int duration);
    int remainingDays(int day) const; // Рассчитывает оставшийся срок с исключённой конечной датой.
    bool covers(const Device& device, const Fault& fault, int day) const; // Проверяет устройство, дефект и срок.
    void revoke(); // Прекращает действие гарантии.
    const Device& device() const noexcept; // Устройство.
    int startDay() const noexcept; // День начала.

private:
    Device device_; // Устройство.
    std::vector<Fault> faults_; // Покрываемые дефекты.
    int startDay_; // Начало гарантии.
    int duration_; // Длительность.
    bool active_; // Действительность.
};
}
