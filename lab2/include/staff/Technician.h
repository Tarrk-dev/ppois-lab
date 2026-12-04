#pragma once
#include "DomainRules.h"
#include "staff/Employee.h"
#include "staff/Skill.h"

namespace repair {

// Мастер с квалификациями и ограничением рабочей нагрузки.
class Technician {
public:
    Technician(Employee employee, int capacityMinutes);
    void addSkill(const Skill& skill); // Регистрирует квалификацию без дубликатов.
    bool qualifies(const Device& device, int requiredLevel) const; // Проверяет готовность и квалификацию мастера.
    int availableMinutes() const; // Вычисляет незанятое рабочее время.
    void reserve(int minutes); // Резервирует рабочее время мастера.
    bool release(int minutes) noexcept; // Освобождает ранее зарезервированное время.
    void changeDuty(bool onDuty); // Изменяет смену при отсутствии активных работ.
    Money laborCost(int minutes) const; // Передаёт расчёт стоимости сотруднику.
    const Employee& employee() const noexcept; // Возвращает данные сотрудника.

private:
    Employee employee_; // Общие данные сотрудника.
    std::vector<Skill> skills_; // Квалификации.
    int capacityMinutes_; // Доступное рабочее время.
    int reservedMinutes_; // Зарезервированное время.
    bool onDuty_; // На смене.
};
}
