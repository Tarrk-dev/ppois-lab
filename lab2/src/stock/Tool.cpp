#include "stock/Tool.h"
#include "exceptions/ToolUnavailableException.h"

namespace repair {
Tool::Tool(std::string name, std::string category, int serviceLimit)
    : name_(std::move(name)), category_(std::move(category)), serviceLimit_(serviceLimit), uses_(0) {
    requireText(name_, "инструмент");
    requireText(category_, "категория");
    requireRange(serviceLimit_, 1, maxQuantity, "ресурс");
}

bool Tool::suitable(const Device& device) const {
    return device.matchesCategory(category_);
}

bool Tool::ready() const {
    return uses_ < serviceLimit_;
}

void Tool::use(const Device& device) {
    if (!suitable(device) || !ready()) { throw ToolUnavailableException("Инструмент недоступен"); }
    ++uses_;
}

void Tool::service() {
    uses_ = 0;
}

const std::string& Tool::name() const noexcept {
    return name_;
}

}
