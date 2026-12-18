#include "intake/IntakeChecklist.h"

namespace repair {
IntakeChecklist::IntakeChecklist(std::string damageNote, bool consent)
    : damageNote_(std::move(damageNote)), consent_(consent), verified_(false) {
    requireText(damageNote_, "внешнее состояние");
}

bool IntakeChecklist::addAccessory(const std::string& accessory) {
    if (verified_) { throw InvalidStateException("Акт уже проверен"); }
    requireText(accessory, "принадлежность");
    if (std::find(accessories_.begin(), accessories_.end(), accessory) != accessories_.end()) { return false; }
    accessories_.push_back(accessory);
    return true;
}

void IntakeChecklist::verify(const Device& device) {
    if (!consent_) { throw InvalidStateException("Нет согласия на диагностику"); }
    requireText(device.serial(), "серийный номер");
    verified_ = true;
}

std::string IntakeChecklist::summary() const {
    std::ostringstream output;
    output << damageNote_ << "; принадлежностей: " << accessories_.size();
    return output.str();
}

bool IntakeChecklist::isVerified() const noexcept {
    return verified_;
}

}
