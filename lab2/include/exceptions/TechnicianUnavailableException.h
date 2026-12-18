#pragma once
#include "exceptions/RepairException.h"

namespace repair {
// Нет подходящего свободного мастера.
class TechnicianUnavailableException : public RepairException {
public:
    explicit TechnicianUnavailableException(const std::string& message) : RepairException(message) {}
};
}
