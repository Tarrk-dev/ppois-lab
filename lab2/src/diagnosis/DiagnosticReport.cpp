#include "diagnosis/DiagnosticReport.h"
#include "exceptions/DiagnosisIncompleteException.h"

namespace repair {
DiagnosticReport::DiagnosticReport(Device device)
    : device_(std::move(device)), finalized_(false) {
}

void DiagnosticReport::addSymptom(const Symptom& symptom) {
    requireOpen();
    const auto duplicate = std::find_if(symptoms_.begin(), symptoms_.end(), [&](const Symptom& item) {
        return item.description() == symptom.description();
    });
    if (duplicate != symptoms_.end()) { throw InvalidDataException("Симптом уже записан"); }
    symptoms_.push_back(symptom);
}

void DiagnosticReport::addCheck(const DiagnosticCheck& check) {
    requireOpen();
    if (!check.isPerformed()) { throw DiagnosisIncompleteException("Измерение не выполнено"); }
    const auto duplicate = std::find_if(checks_.begin(), checks_.end(), [&](const DiagnosticCheck& item) {
        return item.name() == check.name();
    });
    if (duplicate != checks_.end()) { throw InvalidDataException("Измерение уже записано"); }
    checks_.push_back(check);
}

void DiagnosticReport::recordFault(const Fault& fault) {
    requireOpen();
    const auto duplicate = std::find_if(faults_.begin(), faults_.end(), [&](const Fault& item) {
        return item.code() == fault.code();
    });
    if (duplicate != faults_.end()) { throw InvalidDataException("Неисправность уже записана"); }
    faults_.push_back(fault);
}

void DiagnosticReport::finalize() {
    requireOpen();
    if (symptoms_.empty() || checks_.empty() || faults_.empty()) {
        throw DiagnosisIncompleteException("Нужны симптом, измерение и неисправность");
    }
    finalized_ = true;
}

bool DiagnosticReport::repairable() const {
    return finalized_ && std::all_of(faults_.begin(), faults_.end(), [](const Fault& fault) { return fault.canRepair(); });
}

bool DiagnosticReport::requiresPart() const {
    return std::any_of(faults_.begin(), faults_.end(), [](const Fault& fault) { return fault.requiresReplacement(); });
}

bool DiagnosticReport::requiresSafetyTest() const {
    if (device_.requiresExtraInspection()) { return true; }
    const bool risk = std::any_of(symptoms_.begin(), symptoms_.end(), [](const Symptom& item) { return item.requiresIsolation(); });
    return risk || std::any_of(faults_.begin(), faults_.end(), [](const Fault& item) { return item.isSafetyRisk(); });
}

int DiagnosticReport::priority() const {
    const auto maximumPriority = [](int current, const auto& item) { return std::max(current, item.priority()); };
    const int symptomPriority = std::accumulate(symptoms_.begin(), symptoms_.end(), 0, maximumPriority);
    return std::accumulate(faults_.begin(), faults_.end(), symptomPriority, maximumPriority);
}

int DiagnosticReport::failedChecks() const {
    return static_cast<int>(std::count_if(checks_.begin(), checks_.end(), [](const DiagnosticCheck& item) { return !item.passed(); }));
}

const Device& DiagnosticReport::device() const noexcept {
    return device_;
}

const std::vector<Fault>& DiagnosticReport::faults() const noexcept {
    return faults_;
}

bool DiagnosticReport::isFinalized() const noexcept {
    return finalized_;
}

void DiagnosticReport::requireOpen() const {
    if (finalized_) { throw InvalidStateException("Диагностика завершена"); }
}

}
