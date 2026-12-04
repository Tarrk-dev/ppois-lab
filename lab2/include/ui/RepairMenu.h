#pragma once
#include "ui/ConsoleIO.h"
#include "orders/RepairFirm.h"

namespace repair {
class RepairMenu {
public:
    RepairMenu(RepairFirm& firm, std::istream& input, std::ostream& output);
    void run();
private:
    RepairFirm& firm_;
    ConsoleIO io_;
    void showMenu();
    void execute(int choice);
    void executeRepair(int choice);
    void executeManagement(int choice);
    std::shared_ptr<Customer> readCustomer();
    Device readDevice();
    RepairOrder& selectOrder();
    void accept();
    void diagnose();
    void quote();
    void approve();
    void start();
    void work();
    void inspect();
    void invoice();
    void pay();
    void deliver();
    void listOrders();
    void stock();
    void purchase();
    void warranty();
    void appointment();
    void expense();
    void report();
    void notify();
    void cancel();
    QualityTest readTest(const std::string& name);
};
}
