#pragma once
#include "exceptions/RepairException.h"

namespace repair {
// Диагностика не завершена или не содержит необходимых данных.
class DiagnosisIncompleteException : public RepairException {
public:
    explicit DiagnosisIncompleteException(const std::string& message) : RepairException(message) {}
};
}
