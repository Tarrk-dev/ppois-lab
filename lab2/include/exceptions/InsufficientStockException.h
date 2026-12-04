#pragma once
#include "exceptions/RepairException.h"

namespace repair {
// Недостаточно свободных запчастей на складе.
class InsufficientStockException : public RepairException {
public:
    explicit InsufficientStockException(const std::string& message) : RepairException(message) {}
};
}
