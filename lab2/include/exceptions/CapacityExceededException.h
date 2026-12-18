#pragma once
#include "exceptions/RepairException.h"

namespace repair {
// Превышена вместимость или доступная нагрузка.
class CapacityExceededException : public RepairException {
public:
    explicit CapacityExceededException(const std::string& message) : RepairException(message) {}
};
}
