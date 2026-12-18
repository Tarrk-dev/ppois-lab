#include "staff/Skill.h"

namespace repair {
Skill::Skill(std::string category, int level, bool certified)
    : category_(std::move(category)), level_(level), trainingHours_(0), certified_(certified) {
    requireText(category_, "категория");
    requireRange(level_, minLevel, maxLevel, "уровень");
}

bool Skill::qualifies(const Device& device, int requiredLevel) const {
    requireRange(requiredLevel, minLevel, maxLevel, "уровень");
    return certified_ && level_ >= requiredLevel && device.matchesCategory(category_);
}

void Skill::train(int hours) {
    requireRange(hours, 1, maxQuantity, "часы");
    trainingHours_ = addQuantity(trainingHours_, hours);
}

void Skill::promote() {
    if (level_ == maxLevel || trainingHours_ < hoursForPromotion) {
        throw InvalidStateException("Недостаточно обучения для повышения");
    }
    trainingHours_ -= hoursForPromotion;
    ++level_;
}

const std::string& Skill::category() const noexcept {
    return category_;
}

int Skill::level() const noexcept {
    return level_;
}

}
