#include "diagnosis/Symptom.h"

namespace repair {
Symptom::Symptom(std::string description, int severity, bool intermittent, bool safetyRisk)
    : description_(std::move(description)), severity_(severity), intermittent_(intermittent),
      safetyRisk_(safetyRisk) {
    requireText(description_, "симптом");
    requireRange(severity_, minSeverity, maxSeverity, "тяжесть");
}

int Symptom::priority() const {
    return safetyRisk_ ? maxSeverity : severity_;
}

bool Symptom::requiresLongObservation() const {
    return intermittent_ || severity_ == maxSeverity;
}

bool Symptom::requiresIsolation() const noexcept {
    return safetyRisk_;
}

const std::string& Symptom::description() const noexcept {
    return description_;
}

}
