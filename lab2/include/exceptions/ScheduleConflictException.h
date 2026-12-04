#pragma once
#include "exceptions/RepairException.h"

namespace repair {
// Выбранное время пересекается с другой записью.
class ScheduleConflictException : public RepairException {
public:
    explicit ScheduleConflictException(const std::string& message) : RepairException(message) {}
};
}
