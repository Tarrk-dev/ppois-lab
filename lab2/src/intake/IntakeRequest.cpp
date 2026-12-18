#include "intake/IntakeRequest.h"
#include "exceptions/ContactUnavailableException.h"

namespace repair {
IntakeRequest::IntakeRequest(std::shared_ptr<Customer> customer, Device device, std::string complaint, bool urgent)
    : customer_(std::move(customer)), device_(std::move(device)), complaint_(std::move(complaint)),
      urgent_(urgent), accepted_(false) {
    if (!customer_) { throw InvalidDataException("Клиент не указан"); }
    requireText(complaint_, "жалоба");
}

void IntakeRequest::accept() {
    if (accepted_) { throw InvalidStateException("Заявка уже принята"); }
    if (!customer_->canBeNotified()) { throw ContactUnavailableException("Нет связи с клиентом"); }
    accepted_ = true;
}

int IntakeRequest::priority() const {
    return urgent_ ? urgentPriority : normalPriority;
}

const std::shared_ptr<Customer>& IntakeRequest::customer() const noexcept {
    return customer_;
}

const Device& IntakeRequest::device() const noexcept {
    return device_;
}

const std::string& IntakeRequest::complaint() const noexcept {
    return complaint_;
}

bool IntakeRequest::isUrgent() const noexcept {
    return urgent_;
}

bool IntakeRequest::isAccepted() const noexcept {
    return accepted_;
}

}
