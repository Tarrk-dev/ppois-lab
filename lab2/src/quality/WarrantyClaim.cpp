#include "quality/WarrantyClaim.h"
#include "exceptions/WarrantyException.h"

namespace repair {
WarrantyClaim::WarrantyClaim(std::shared_ptr<Warranty> warranty, Fault fault, int day)
    : warranty_(std::move(warranty)), fault_(std::move(fault)), day_(day), submitted_(false),
      resolved_(false) {
    if (!warranty_) { throw WarrantyException("Нет гарантийного документа"); }
    requireRange(day_, 1, maxDay, "день обращения");
}

bool WarrantyClaim::eligible() const {
    return warranty_->covers(warranty_->device(), fault_, day_);
}

void WarrantyClaim::submit() {
    if (submitted_ || !eligible()) { throw WarrantyException("Обращение не покрывается гарантией или уже подано"); }
    submitted_ = true;
}

void WarrantyClaim::resolve() {
    if (!isOpen()) { throw WarrantyException("Нет открытого обращения"); }
    resolved_ = true;
}

bool WarrantyClaim::isOpen() const {
    return submitted_ && !resolved_;
}

const Warranty& WarrantyClaim::warranty() const noexcept {
    return *warranty_;
}

}
