#include "staff/RepairTeam.h"
#include "exceptions/TechnicianUnavailableException.h"

namespace repair {
RepairTeam::RepairTeam(std::string name)
    : name_(std::move(name)), issuedAssignments_(0) {
    requireText(name_, "название бригады");
}

void RepairTeam::addTechnician(const std::shared_ptr<Technician>& technician) {
    if (!technician) { throw InvalidDataException("Мастер не указан"); }
    if (std::any_of(technicians_.begin(), technicians_.end(),
        [&](const auto& item) { return item->employee().id() == technician->employee().id(); })) {
        throw InvalidDataException("Мастер уже зарегистрирован");
    }
    technicians_.push_back(technician);
}

std::shared_ptr<Technician> RepairTeam::select(const Device& device, int minutes, int requiredLevel) const {
    requireRange(minutes, 1, maxQuantity, "минуты");
    std::shared_ptr<Technician> best;
    for (const auto& technician : technicians_) {
        if (technician->qualifies(device, requiredLevel) && technician->availableMinutes() >= minutes) {
            if (!best || technician->availableMinutes() > best->availableMinutes()) { best = technician; }
        }
    }
    if (!best) { throw TechnicianUnavailableException("Нет подходящего свободного мастера"); }
    return best;
}

std::shared_ptr<WorkAssignment> RepairTeam::createAssignment(const Device& device, int minutes, int requiredLevel) {
    auto technician = select(device, minutes, requiredLevel);
    auto assignment = std::make_shared<WorkAssignment>(technician, device, minutes, requiredLevel);
    issuedAssignments_ = addQuantity(issuedAssignments_, 1);
    return assignment;
}

int RepairTeam::availableCount(const Device& device, int requiredLevel) const {
    return static_cast<int>(std::count_if(technicians_.begin(), technicians_.end(), [&](const auto& item) {
        return item->qualifies(device, requiredLevel) && item->availableMinutes() > 0;
    }));
}

const std::vector<std::shared_ptr<Technician>>& RepairTeam::technicians() const noexcept {
    return technicians_;
}

}
