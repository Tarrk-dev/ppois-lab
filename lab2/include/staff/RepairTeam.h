#pragma once
#include "DomainRules.h"
#include "staff/WorkAssignment.h"

namespace repair {

// Бригада мастеров и подбор исполнителя.
class RepairTeam {
public:
    explicit RepairTeam(std::string name);
    void addTechnician(const std::shared_ptr<Technician>& technician); // Регистрирует уникального мастера.
    // Подбирает подходящего мастера с наибольшим свободным временем.
    std::shared_ptr<Technician> select(const Device& device, int minutes, int requiredLevel) const;
    // Формирует назначение на основе квалификации.
    std::shared_ptr<WorkAssignment> createAssignment(const Device& device, int minutes, int requiredLevel);
    // Подсчитывает доступных квалифицированных мастеров.
    int availableCount(const Device& device, int requiredLevel) const;
    const std::vector<std::shared_ptr<Technician>>& technicians() const noexcept; // Возвращает состав бригады.

private:
    std::string name_; // Название бригады.
    std::vector<std::shared_ptr<Technician>> technicians_; // Список мастеров.
    int issuedAssignments_; // Количество созданных назначений.
};
}
