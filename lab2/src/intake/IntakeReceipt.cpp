#include "intake/IntakeReceipt.h"

namespace repair {
IntakeReceipt::IntakeReceipt(int number, IntakeRequest request, IntakeChecklist checklist, int day)
    : number_(number), request_(std::move(request)), checklist_(std::move(checklist)), day_(day) {
    requireRange(number_, 1, maxQuantity, "номер квитанции");
    requireRange(day_, 1, maxDay, "день");
    if (!canProcess()) { throw InvalidStateException("Квитанция не подтверждена"); }
}

bool IntakeReceipt::canProcess() const {
    return request_.isAccepted() && checklist_.isVerified();
}

std::string IntakeReceipt::summary() const {
    std::ostringstream output;
    output << "Квитанция " << number_ << ": " << request_.device().description() << "; " << checklist_.summary();
    return output.str();
}

int IntakeReceipt::number() const noexcept {
    return number_;
}

int IntakeReceipt::day() const noexcept {
    return day_;
}

const IntakeRequest& IntakeReceipt::request() const noexcept {
    return request_;
}

}
