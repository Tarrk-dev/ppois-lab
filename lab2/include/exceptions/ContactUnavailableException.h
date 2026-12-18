#pragma once
#include "exceptions/RepairException.h"

namespace repair {
// Нельзя связаться с клиентом по указанному каналу.
class ContactUnavailableException : public RepairException {
public:
    explicit ContactUnavailableException(const std::string& message) : RepairException(message) {}
};
}
