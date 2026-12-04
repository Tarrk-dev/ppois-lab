#pragma once
#include "DomainRules.h"
#include "core/Customer.h"
#include "finance/Invoice.h"
#include "quality/InspectionReport.h"
#include "quality/Warranty.h"

namespace repair {

// Акт выдачи исправной и оплаченной техники клиенту.
class DeliveryReceipt {
public:
    DeliveryReceipt(Device device, std::shared_ptr<Customer> customer, Invoice invoice, InspectionReport inspection,
        std::shared_ptr<Warranty> warranty, int day);
    void sign(const Customer& customer); // Подтверждает выдачу владельцу и обновляет историю.
    std::string summary() const; // Формирует акт выдачи с гарантией.
    bool isSigned() const noexcept; // Подпись.
    int day() const noexcept; // День.
    const std::shared_ptr<Warranty>& warranty() const noexcept; // Гарантия.

private:
    Device device_; // Выдаваемое устройство.
    std::shared_ptr<Customer> customer_; // Получатель.
    Invoice invoice_; // Оплаченный счёт.
    InspectionReport inspection_; // Заключение контролёра.
    std::shared_ptr<Warranty> warranty_; // Гарантийный документ.
    int day_; // Дата выдачи.
    bool signed_; // Подпись клиента.
};
}
