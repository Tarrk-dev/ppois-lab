#include "quality/QualityTest.h"

namespace repair {
QualityTest::QualityTest(std::string name, bool required)
    : name_(std::move(name)), required_(required), performed_(false), passed_(false) {
    requireText(name_, "испытание");
}

void QualityTest::run(bool result) {
    performed_ = true;
    passed_ = result;
}

bool QualityTest::blocksRelease() const {
    return required_ && (!performed_ || !passed_);
}

void QualityTest::reset() {
    performed_ = false;
    passed_ = false;
}

const std::string& QualityTest::name() const noexcept {
    return name_;
}

bool QualityTest::isRequired() const noexcept {
    return required_;
}

bool QualityTest::isPerformed() const noexcept {
    return performed_;
}

bool QualityTest::passed() const noexcept {
    return performed_ && passed_;
}

}
