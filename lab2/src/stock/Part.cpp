#include "stock/Part.h"

namespace repair {
Part::Part(std::string sku, std::string name, std::string category, Money price, bool safetyCritical)
    : sku_(std::move(sku)), name_(std::move(name)), category_(std::move(category)), price_(price),
      safetyCritical_(safetyCritical) {
    requireText(sku_, "артикул");
    requireText(name_, "запчасть");
    requireText(category_, "категория");
    requireMoney(price_);
}

bool Part::fits(const Device& device) const {
    return device.matchesCategory(category_);
}

Money Part::cost(int quantity) const {
    return multiplyMoney(price_, quantity);
}

const std::string& Part::sku() const noexcept {
    return sku_;
}

const std::string& Part::name() const noexcept {
    return name_;
}

bool Part::isSafetyCritical() const noexcept {
    return safetyCritical_;
}

}
