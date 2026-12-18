#pragma once
#include "DomainRules.h"
#include "core/Device.h"

namespace repair {

// Акт внешнего осмотра и комплектации при приёме.
class IntakeChecklist {
public:
    IntakeChecklist(std::string damageNote, bool consent);
    bool addAccessory(const std::string& accessory); // Добавляет неповторяющуюся принадлежность.
    void verify(const Device& device); // Проверяет возможность приёма устройства.
    std::string summary() const; // Формирует запись о состоянии и комплектации.
    bool isVerified() const noexcept; // Возвращает признак проверки.

private:
    std::vector<std::string> accessories_; // Перечень принадлежностей.
    std::string damageNote_; // Описание внешнего состояния.
    bool consent_; // Согласие на диагностику.
    bool verified_; // Акт проверен.
};
}
