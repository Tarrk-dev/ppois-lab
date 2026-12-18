#pragma once
#include "exceptions/RepairException.h"

namespace repair {
// Подходящий инструмент недоступен или требует обслуживания.
class ToolUnavailableException : public RepairException {
public:
    explicit ToolUnavailableException(const std::string& message) : RepairException(message) {}
};
}
