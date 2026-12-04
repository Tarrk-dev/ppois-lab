#pragma once
#include "exceptions/RepairException.h"

namespace repair {
// Некорректные данные или значение вне допустимого диапазона.
class InvalidDataException : public RepairException {
public:
    explicit InvalidDataException(const std::string& message) : RepairException(message) {}
};
}
