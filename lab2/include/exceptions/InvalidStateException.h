#pragma once
#include "exceptions/RepairException.h"

namespace repair {
// Операция не разрешена в текущем состоянии объекта.
class InvalidStateException : public RepairException {
public:
    explicit InvalidStateException(const std::string& message) : RepairException(message) {}
};
}
