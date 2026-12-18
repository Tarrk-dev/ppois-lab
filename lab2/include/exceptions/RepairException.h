#pragma once
#include <stdexcept>
#include <string>

namespace repair {
// Базовый тип предметных ошибок ремонтной фирмы.
class RepairException : public std::runtime_error {
public:
    explicit RepairException(const std::string& message) : std::runtime_error(message) {}
};
}
