#pragma once
#include "exceptions/RepairException.h"

namespace repair {
// Запчасть несовместима с устройством.
class IncompatiblePartException : public RepairException {
public:
    explicit IncompatiblePartException(const std::string& message) : RepairException(message) {}
};
}
