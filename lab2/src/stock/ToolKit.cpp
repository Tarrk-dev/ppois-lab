#include "stock/ToolKit.h"
#include "exceptions/ToolUnavailableException.h"

namespace repair {
ToolKit::ToolKit(std::string name)
    : name_(std::move(name)), applications_(0) {
    requireText(name_, "комплект инструментов");
}

void ToolKit::addTool(const Tool& tool) {
    if (std::any_of(tools_.begin(), tools_.end(), [&](const auto& item) { return item.name() == tool.name(); })) {
        throw InvalidDataException("Инструмент уже добавлен");
    }
    tools_.push_back(tool);
}

bool ToolKit::canUse(const Device& device) const {
    return std::any_of(tools_.begin(), tools_.end(), [&](const auto& tool) { return tool.suitable(device) && tool.ready(); });
}

void ToolKit::useFor(const Device& device) {
    auto found = std::find_if(tools_.begin(), tools_.end(), [&](const auto& tool) { return tool.suitable(device) && tool.ready(); });
    if (found == tools_.end()) { throw ToolUnavailableException("Нет готового инструмента"); }
    const int total = addQuantity(applications_, 1);
    found->use(device);
    applications_ = total;
}

void ToolKit::serviceAll() {
    for (auto& tool : tools_) { tool.service(); }
}

int ToolKit::applications() const noexcept {
    return applications_;
}

}
