#include "orders/ServiceAgreement.h"

namespace repair {
ServiceAgreement::ServiceAgreement(std::shared_ptr<Customer> customer, Estimate estimate, int dueDay)
    : customer_(std::move(customer)), estimate_(std::move(estimate)), dueDay_(dueDay), signedDay_(0),
      withdrawn_(false) {
    if (!customer_ || !estimate_.isApproved()) { throw InvalidStateException("Нет согласованной сметы или клиента"); }
    requireRange(dueDay_, 1, maxDay, "срок");
}

void ServiceAgreement::authorize(int day) {
    if (signedDay_ != 0 || withdrawn_) { throw InvalidStateException("Договор уже обработан"); }
    requireRange(day, 1, dueDay_, "день согласования");
    signedDay_ = day;
}

bool ServiceAgreement::permitsStart(int day) const {
    return signedDay_ != 0 && !withdrawn_ && day >= signedDay_ && day <= dueDay_;
}

void ServiceAgreement::withdraw() {
    if (withdrawn_) { throw InvalidStateException("Договор уже отозван"); }
    withdrawn_ = true;
}

Money ServiceAgreement::agreedPrice() const {
    return estimate_.total();
}

int ServiceAgreement::dueDay() const noexcept {
    return dueDay_;
}

}
