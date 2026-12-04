#include "quality/DeliveryReceipt.h"
#include "exceptions/PaymentException.h"
#include "exceptions/QualityCheckException.h"
#include "exceptions/WarrantyException.h"

namespace repair {
DeliveryReceipt::DeliveryReceipt(Device device, std::shared_ptr<Customer> customer, Invoice invoice, InspectionReport inspection,
    std::shared_ptr<Warranty> warranty, int day)
    : device_(std::move(device)), customer_(std::move(customer)), invoice_(std::move(invoice)),
      inspection_(std::move(inspection)), warranty_(std::move(warranty)), day_(day), signed_(false) {
    if (!customer_ || !device_.isWorking() || !inspection_.permitsRelease(device_)) {
        throw QualityCheckException("Техника не готова к выдаче");
    }
    if (!invoice_.isPaid()) { throw PaymentException("Счёт не полностью оплачен"); }
    if (!warranty_ || !warranty_->device().sameDevice(device_) || warranty_->remainingDays(day_) == 0) {
        throw WarrantyException("Нет действующей гарантии");
    }
    requireRange(day_, std::max(invoice_.day(), inspection_.day()), maxDay, "день выдачи");
}

void DeliveryReceipt::sign(const Customer& customer) {
    if (signed_ || &customer != customer_.get()) { throw InvalidStateException("Неверный получатель или акт уже подписан"); }
    customer_->recordCompletedRepair();
    signed_ = true;
}

std::string DeliveryReceipt::summary() const {
    return customer_->name() + ": " + device_.description() + "; день " + std::to_string(day_)
        + "; гарантия " + std::to_string(warranty_->remainingDays(day_));
}

bool DeliveryReceipt::isSigned() const noexcept {
    return signed_;
}

int DeliveryReceipt::day() const noexcept {
    return day_;
}

const std::shared_ptr<Warranty>& DeliveryReceipt::warranty() const noexcept {
    return warranty_;
}

}
