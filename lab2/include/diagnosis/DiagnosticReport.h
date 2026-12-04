#pragma once
#include "DomainRules.h"
#include "core/Device.h"
#include "diagnosis/Symptom.h"
#include "diagnosis/DiagnosticCheck.h"
#include "diagnosis/Fault.h"

namespace repair {

// Отчёт диагностики с результатами измерений и дефектами.
class DiagnosticReport {
public:
    explicit DiagnosticReport(Device device);
    void addSymptom(const Symptom& symptom); // Добавляет уникальный симптом.
    void addCheck(const DiagnosticCheck& check); // Добавляет завершённое уникальное измерение.
    void recordFault(const Fault& fault); // Фиксирует неисправность без повторного кода.
    void finalize(); // Завершает диагностику после проверки полноты.
    bool repairable() const; // Проверяет ремонтопригодность всех дефектов.
    bool requiresPart() const; // Определяет потребность в запчастях.
    bool requiresSafetyTest() const; // Определяет обязательность дополнительного контроля безопасности.
    int priority() const; // Находит максимальный приоритет диагностики.
    int failedChecks() const; // Подсчитывает отклонённые измерения.
    const Device& device() const noexcept; // Возвращает устройство.
    const std::vector<Fault>& faults() const noexcept; // Возвращает записанные неисправности.
    bool isFinalized() const noexcept; // Возвращает статус.

private:
    void requireOpen() const; // Запрещает изменение закрытого отчёта.

    Device device_; // Диагностируемое устройство.
    std::vector<Symptom> symptoms_; // Наблюдаемые симптомы.
    std::vector<DiagnosticCheck> checks_; // Измерения.
    std::vector<Fault> faults_; // Выявленные дефекты.
    bool finalized_; // Признак завершённости.
};
}
