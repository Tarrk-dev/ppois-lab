#include "diagnosis/DiagnosticCheck.h"
#include "exceptions/DiagnosisIncompleteException.h"

namespace repair {
DiagnosticCheck::DiagnosticCheck(std::string name, int expected, int tolerance)
    : name_(std::move(name)), expected_(expected), tolerance_(tolerance), measured_(0),
      performed_(false) {
    requireText(name_, "измерение");
    requireRange(expected_, 0, maxQuantity, "норматив");
    requireRange(tolerance_, 0, maxQuantity, "допуск");
}

void DiagnosticCheck::perform(int measurement) {
    requireRange(measurement, 0, maxQuantity, "измерение");
    measured_ = measurement;
    performed_ = true;
}

int DiagnosticCheck::deviation() const {
    if (!performed_) { throw DiagnosisIncompleteException("Измерение не выполнено"); }
    return measured_ >= expected_ ? measured_ - expected_ : expected_ - measured_;
}

bool DiagnosticCheck::passed() const {
    return deviation() <= tolerance_;
}

const std::string& DiagnosticCheck::name() const noexcept {
    return name_;
}

bool DiagnosticCheck::isPerformed() const noexcept {
    return performed_;
}

}
