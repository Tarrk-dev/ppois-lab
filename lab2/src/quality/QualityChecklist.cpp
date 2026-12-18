#include "quality/QualityChecklist.h"
#include "exceptions/QualityCheckException.h"

namespace repair {
QualityChecklist::QualityChecklist(Device device)
    : device_(std::move(device)), finalized_(false) {
}

void QualityChecklist::addTest(const QualityTest& test) {
    if (finalized_ || hasTest(test.name())) { throw QualityCheckException("Нельзя добавить испытание"); }
    tests_.push_back(test);
}

bool QualityChecklist::hasTest(const std::string& name) const {
    return std::any_of(tests_.begin(), tests_.end(), [&](const auto& test) { return test.name() == name; });
}

bool QualityChecklist::hasRequiredTest(const std::string& name) const {
    return std::any_of(tests_.begin(), tests_.end(), [&](const auto& test) { return test.name() == name && test.isRequired(); });
}

void QualityChecklist::finalize() {
    if (finalized_ || !hasRequiredTest("function")) { throw QualityCheckException("Требуется обязательная проверка function"); }
    if (std::any_of(tests_.begin(), tests_.end(),
        [](const auto& test) { return test.isRequired() && !test.isPerformed(); })) {
        throw QualityCheckException("Не все обязательные проверки проведены");
    }
    finalized_ = true;
}

bool QualityChecklist::allRequiredPassed() const {
    return finalized_ && std::none_of(tests_.begin(), tests_.end(), [](const auto& test) { return test.blocksRelease(); });
}

int QualityChecklist::rejectedCount() const {
    return static_cast<int>(std::count_if(tests_.begin(), tests_.end(), [](const auto& test) { return test.isPerformed() && !test.passed(); }));
}

const Device& QualityChecklist::device() const noexcept {
    return device_;
}

bool QualityChecklist::isFinalized() const noexcept {
    return finalized_;
}

}
