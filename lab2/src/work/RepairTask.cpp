#include "work/RepairTask.h"

namespace repair {
RepairTask::RepairTask(std::string description, std::string category, int plannedMinutes, bool needsPart)
    : description_(std::move(description)), category_(std::move(category)),
      plannedMinutes_(plannedMinutes), spentMinutes_(0), needsPart_(needsPart) {
    requireText(description_, "операция");
    requireText(category_, "категория");
    requireRange(plannedMinutes_, 1, maxQuantity, "длительность");
}

bool RepairTask::matches(const Device& device) const {
    return device.matchesCategory(category_);
}

int RepairTask::remaining() const {
    return plannedMinutes_ - spentMinutes_;
}

void RepairTask::record(int minutes) {
    requireRange(minutes, 1, remaining(), "время операции");
    spentMinutes_ += minutes;
}

bool RepairTask::isComplete() const {
    return remaining() == 0;
}

int RepairTask::plannedMinutes() const noexcept {
    return plannedMinutes_;
}

bool RepairTask::needsPart() const noexcept {
    return needsPart_;
}

const std::string& RepairTask::description() const noexcept {
    return description_;
}

}
