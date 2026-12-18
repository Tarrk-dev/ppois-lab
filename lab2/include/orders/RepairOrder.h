#pragma once
#include "DomainRules.h"
#include "intake/IntakeReceipt.h"
#include "work/RepairJob.h"
#include "work/PricingService.h"
#include "staff/RepairTeam.h"
#include "orders/ServiceAgreement.h"
#include "quality/QualityInspector.h"
#include "quality/WarrantyService.h"
#include "quality/DeliveryReceipt.h"
#include "finance/CashRegister.h"

namespace repair {

// Заказ ремонта с последовательными разрешёнными переходами состояния.
class RepairOrder {
public:
    enum class State { Received, Diagnosed, Quoted, Approved, Repairing, Repaired, Inspected, Invoiced, Paid, Delivered, Cancelled };
    explicit RepairOrder(IntakeReceipt receipt);
    RepairOrder(const RepairOrder&) = delete;
    RepairOrder& operator=(const RepairOrder&) = delete;
    // Принимает завершённую диагностику своего устройства.
    void recordDiagnosis(const DiagnosticReport& diagnosis, int day);
    // Формирует смету согласованного плана и резервирует связь с деталями.
    void prepareQuote(RepairPlan plan, PricingService& pricing, const std::vector<std::shared_ptr<StockReservation>>& parts, int day);
    void approveQuote(const ServicePolicy& policy, int day); // Фиксирует договор и согласованную цену.
    void startRepair(RepairTeam& team, int day); // Назначает квалифицированного мастера и начинает ремонт.
    void performWork(int minutes, ToolKit& tools, int day); // Регистрирует технологическую операцию ремонта.
    void finishRepair(int day); // Заканчивает операции и отмечает исправность.
    // Контролирует качество и оставляет возможность повторного теста при отказе.
    bool inspect(QualityInspector& inspector, QualityChecklist checklist, int day);
    void issueInvoice(int day); // Выставляет согласованный счёт после контроля.
    // Принимает полную или частичную оплату заказа.
    PaymentReceipt pay(CashRegister& cash, Money amount, const std::string& method, int day);
    // Выдаёт исправную оплаченную технику с гарантией.
    DeliveryReceipt deliver(WarrantyService& service, const ServicePolicy& policy, int day);
    void cancel(int day); // Отменяет заказ до выполнения ремонта и освобождает ресурсы.
    std::string stateName() const; // Обозначает текущую стадию для оператора.
    bool isOpen() const; // Проверяет открытость заказа.
    const DiagnosticReport& diagnosis() const; // Возвращает диагностику.
    const Estimate& estimate() const; // Возвращает смету.
    const RepairJob& job() const; // Возвращает работу.
    const Invoice& invoice() const; // Возвращает счёт.
    const DeliveryReceipt& delivery() const; // Возвращает акт выдачи.
    const Device& device() const noexcept; // Устройство.
    const IntakeReceipt& receipt() const noexcept; // Квитанция.
    State state() const noexcept; // Состояние.
    int number() const noexcept; // Номер заказа.

private:
    void requirePhase(State phase) const; // Проверяет необходимый этап.
    void requireDay(int day) const; // Запрещает обратный ход времени.
    bool sameFaults(const DiagnosticReport& report) const; // Сверяет набор дефектов.

    IntakeReceipt receipt_; // Квитанция приёма.
    Device device_; // Текущее состояние устройства.
    std::optional<DiagnosticReport> diagnosis_; // Диагностика.
    std::optional<RepairPlan> plan_; // План ремонта.
    std::optional<Estimate> estimate_; // Смета.
    std::optional<ServiceAgreement> agreement_; // Договор.
    std::vector<std::shared_ptr<StockReservation>> parts_; // Резервы деталей.
    std::shared_ptr<RepairJob> job_; // Исполняемая работа.
    std::optional<InspectionReport> inspection_; // Контроль качества.
    std::optional<Invoice> invoice_; // Счёт.
    std::vector<PaymentReceipt> payments_; // Чеки оплаты.
    std::optional<DeliveryReceipt> delivery_; // Акт выдачи.
    State state_; // Стадия заказа.
    int lastDay_; // День последнего изменения.
};
}
