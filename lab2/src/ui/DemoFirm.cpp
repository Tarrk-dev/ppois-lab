#include "ui/DemoFirm.h"

namespace repair {
namespace {
const std::vector<std::string> categories{"phone", "laptop", "appliance"};

Employee employee(const std::string& id, const std::string& name, const std::string& position) {
    return Employee(id, name, ContactInfo("+375291234567", "office@example.org", true), position, 30);
}

void prepareResources(RepairFirm& firm, const Address& address) {
    auto master = std::make_shared<Technician>(employee("T1", "Алексей", "Мастер"), 480);
    Supplier supplier("Комплектующие", ContactInfo("+375291111111", "parts@example.org", false), address, 2);
    supplier.approve();
    for (const auto& category : categories) {
        master->addSkill(Skill(category, Skill::maxLevel, true));
        firm.pricing().registerPrice(ServicePrice(category, 60, 20, 30));
        firm.tools().addTool(Tool("Инструмент " + category, category, 30));
        const Part part(category + "-1", "Модуль " + category, category, 50, false);
        PurchaseOrder purchase(supplier, part, 10, firm.day());
        firm.receivePurchase(purchase, 10);
    }
    firm.team().addTechnician(master);
}
}

RepairFirm makeDemoFirm() {
    const Address address("Минск", "Ремонтная", "1", "220000");
    RepairFirm firm("Ремонт-Сервис", ServicePolicy(20, 25, 90, 14), ReceptionDesk(40),
        RepairTeam("Мастера"), Warehouse("Основной склад", address, 2), ToolKit("Оборудование"),
        QualityInspector(employee("Q1", "Ирина", "Контролёр"), categories),
        ExpenseLedger("Расходы", 100000), OrderBook("Заказы", 10000));
    prepareResources(firm, address);
    return firm;
}
}
