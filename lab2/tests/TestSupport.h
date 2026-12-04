#pragma once
#include <gtest/gtest.h>
#include "ui/DemoFirm.h"
#include "ui/RepairMenu.h"
#include "exceptions/CapacityExceededException.h"
#include "exceptions/ContactUnavailableException.h"
#include "exceptions/DiagnosisIncompleteException.h"
#include "exceptions/IncompatiblePartException.h"
#include "exceptions/InsufficientStockException.h"
#include "exceptions/PaymentException.h"
#include "exceptions/QualityCheckException.h"
#include "exceptions/ScheduleConflictException.h"
#include "exceptions/TechnicianUnavailableException.h"
#include "exceptions/ToolUnavailableException.h"
#include "exceptions/UnrepairableDeviceException.h"
#include "exceptions/WarrantyException.h"

namespace repair::test {
inline Address address() { return Address("Минск", "Улица", "1", "220000"); }
inline ContactInfo contact() { return ContactInfo("+37529123", "a@example.org", true); }
inline std::shared_ptr<Customer> customer(bool business = false) {
    return std::make_shared<Customer>("Иван", contact(), address(), business);
}
inline Device device(std::string category = "phone", int age = 2) {
    return Device("SN1", "Brand", "Model", std::move(category), age);
}
inline Fault fault(bool part = true, bool repairable = true, bool risk = false) {
    return Fault("F1", "Не включается", 2, repairable, part, risk);
}
inline DiagnosticReport diagnosis(const Device& target, bool part = true, bool repairable = true, bool risk = false) {
    DiagnosticReport report(target);
    report.addSymptom(Symptom("Не работает", 2, true, risk));
    DiagnosticCheck check("Напряжение", 10, 1);
    check.perform(4);
    report.addCheck(check);
    report.recordFault(fault(part, repairable, risk));
    report.finalize();
    return report;
}
inline RepairPlan plan(const DiagnosticReport& report, int minutes = 60) {
    RepairPlan result(report);
    result.addTask(RepairTask("Ремонт", report.device().category(), minutes, report.requiresPart()));
    result.approve();
    return result;
}
inline Employee employee(std::string id = "E1") {
    return Employee(std::move(id), "Сотрудник", contact(), "Мастер", 30);
}
inline std::shared_ptr<Technician> master(int capacity = 120, std::string id = "E1") {
    auto result = std::make_shared<Technician>(employee(std::move(id)), capacity);
    result->addSkill(Skill("phone", 3, true));
    return result;
}
inline Supplier supplier() {
    Supplier result("Поставщик", contact(), address(), 2);
    result.approve();
    return result;
}
inline std::shared_ptr<StockBatch> batch(int quantity = 10) {
    return std::make_shared<StockBatch>(Part("P1", "Деталь", "phone", 50, true), supplier(), quantity, 1);
}
inline Estimate estimate(Money total = 100) {
    Estimate result(0, 0);
    result.addLine(EstimateLine("Работа", 1, total, true));
    result.approve();
    return result;
}
inline QualityChecklist checklist(const Device& target, bool pass = true, bool safety = true) {
    QualityChecklist result(target);
    QualityTest function("function", true);
    function.run(pass);
    result.addTest(function);
    if (safety) {
        QualityTest security("safety", true);
        security.run(true);
        result.addTest(security);
    }
    return result;
}
inline std::shared_ptr<RepairOrder> order(RepairFirm& firm, const Device& target = device(), bool urgent = false) {
    return firm.acceptOrder(IntakeRequest(customer(), target, "Не работает", urgent), IntakeChecklist("Целый корпус", true));
}
}
