#pragma once
#include "exceptions/RepairException.h"

namespace repair {
// Некорректная оплата, возврат или состояние счёта.
class PaymentException : public RepairException {
public:
    explicit PaymentException(const std::string& message) : RepairException(message) {}
};
}
