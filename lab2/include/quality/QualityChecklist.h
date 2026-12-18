#pragma once
#include "DomainRules.h"
#include "core/Device.h"
#include "quality/QualityTest.h"

namespace repair {

// Акт обязательных и дополнительных проверок устройства.
class QualityChecklist {
public:
    explicit QualityChecklist(Device device);
    void addTest(const QualityTest& test); // Добавляет испытание без дубликата.
    bool hasTest(const std::string& name) const; // Проверяет наличие испытания.
    bool hasRequiredTest(const std::string& name) const; // Проверяет обязательность заданного испытания.
    void finalize(); // Закрывает акт после выполнения обязательных испытаний.
    bool allRequiredPassed() const; // Проверяет разрешение на выдачу.
    int rejectedCount() const; // Подсчитывает проваленные испытания.
    const Device& device() const noexcept; // Устройство.
    bool isFinalized() const noexcept; // Статус акта.

private:
    Device device_; // Проверяемая техника.
    std::vector<QualityTest> tests_; // Испытания.
    bool finalized_; // Акт закрыт.
};
}
