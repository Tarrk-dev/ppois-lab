#pragma once
#include "DomainRules.h"
#include "intake/IntakeRequest.h"
#include "intake/IntakeChecklist.h"

namespace repair {

// Квитанция о приёме устройства.
class IntakeReceipt {
public:
    IntakeReceipt(int number, IntakeRequest request, IntakeChecklist checklist, int day);
    bool canProcess() const; // Проверяет готовность квитанции к работе.
    std::string summary() const; // Формирует квитанцию для клиента.
    int number() const noexcept; // Возвращает номер.
    int day() const noexcept; // Возвращает день приёма.
    const IntakeRequest& request() const noexcept; // Возвращает заявку.

private:
    int number_; // Номер квитанции.
    IntakeRequest request_; // Принятая заявка.
    IntakeChecklist checklist_; // Проверенный акт.
    int day_; // День приёма.
};
}
