#pragma once
#include "exceptions/RepairException.h"

namespace repair {
// Контроль качества не пройден или не завершён.
class QualityCheckException : public RepairException {
public:
    explicit QualityCheckException(const std::string& message) : RepairException(message) {}
};
}
