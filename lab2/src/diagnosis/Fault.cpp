#include "diagnosis/Fault.h"

namespace repair {
Fault::Fault(std::string code, std::string description, int severity, bool repairable, bool replacement, bool safetyRisk)
    : code_(std::move(code)), description_(std::move(description)), severity_(severity),
      repairable_(repairable), replacement_(replacement), safetyRisk_(safetyRisk) {
    requireText(code_, "код неисправности");
    requireText(description_, "описание неисправности");
    requireRange(severity_, Symptom::minSeverity, Symptom::maxSeverity, "тяжесть");
}

int Fault::priority() const {
    return safetyRisk_ ? Symptom::maxSeverity : severity_;
}

bool Fault::requiresReplacement() const {
    return repairable_ && replacement_;
}

bool Fault::matches(const Fault& other) const {
    return code_ == other.code_ && description_ == other.description_;
}

bool Fault::canRepair() const noexcept {
    return repairable_;
}

bool Fault::isSafetyRisk() const noexcept {
    return safetyRisk_;
}

const std::string& Fault::code() const noexcept {
    return code_;
}

const std::string& Fault::description() const noexcept {
    return description_;
}

}
