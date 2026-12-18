#pragma once
#include "exceptions/RepairException.h"

namespace repair {
// Выявлена неисправность, не подлежащая ремонту.
class UnrepairableDeviceException : public RepairException {
public:
    explicit UnrepairableDeviceException(const std::string& message) : RepairException(message) {}
};
}
