#pragma once
#include "exceptions/RepairException.h"

namespace repair {
// Гарантийное требование не соответствует условиям гарантии.
class WarrantyException : public RepairException {
public:
    explicit WarrantyException(const std::string& message) : RepairException(message) {}
};
}
