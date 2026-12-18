#include "core/Device.h"

namespace repair {
Device::Device(std::string serial, std::string brand, std::string model, std::string category, int ageYears)
    : serial_(std::move(serial)), brand_(std::move(brand)), model_(std::move(model)),
      category_(std::move(category)), ageYears_(ageYears), working_(false) {
    requireText(serial_, "серийный номер");
    requireText(brand_, "производитель");
    requireText(model_, "модель");
    requireText(category_, "категория");
    requireRange(ageYears_, 0, maxAgeYears, "возраст");
}

std::string Device::description() const {
    return brand_ + " " + model_ + " (" + category_ + ", " + serial_ + ")";
}

bool Device::matchesCategory(const std::string& category) const {
    return category_ == category;
}

bool Device::sameDevice(const Device& other) const {
    return serial_ == other.serial_ && brand_ == other.brand_ && model_ == other.model_ && category_ == other.category_;
}

bool Device::requiresExtraInspection() const {
    return ageYears_ >= extraInspectionAge;
}

void Device::markRestored() {
    working_ = true;
}

const std::string& Device::serial() const noexcept {
    return serial_;
}

const std::string& Device::category() const noexcept {
    return category_;
}

bool Device::isWorking() const noexcept {
    return working_;
}

}
