#include "ui/RepairMenu.h"
#include "exceptions/RepairException.h"
#include "exceptions/WarrantyException.h"

namespace repair {
RepairMenu::RepairMenu(RepairFirm& firm, std::istream& input, std::ostream& output)
    : firm_(firm), io_(input, output) {}

void RepairMenu::showMenu() {
    io_.out() << "\n" << firm_.name() << " | День " << firm_.day() << "\n"
        << "1. Приём устройства       2. Диагностика\n"
        << "3. План и смета           4. Согласование\n"
        << "5. Начать ремонт          6. Выполнить работу\n"
        << "7. Контроль качества      8. Выставить счёт\n"
        << "9. Оплата                10. Выдача\n"
        << "11. Список заказов       12. Склад\n"
        << "13. Поставка запчастей   14. Гарантийное обращение\n"
        << "15. Запись на приём      16. Расход\n"
        << "17. Отчёт дня            18. Уведомление / журнал\n"
        << "19. Отмена заказа        20. Следующий день\n"
        << "21. Обслужить инструмент 22. Завершить гарантийное обращение\n"
        << "0. Выход\n";
}

void RepairMenu::run() {
    for (;;) {
        try {
            showMenu();
            const int choice = io_.integer("Команда", 0, 22);
            if (choice == 0) { return; }
            execute(choice);
        } catch (const std::ios_base::failure&) {
            return;
        } catch (const RepairException& error) {
            io_.out() << "Ошибка: " << error.what() << '\n';
        }
    }
}

void RepairMenu::execute(int choice) {
    if (choice <= 10) { executeRepair(choice); }
    else { executeManagement(choice); }
}

void RepairMenu::executeRepair(int choice) {
    switch (choice) {
    case 1: accept(); break;
    case 2: diagnose(); break;
    case 3: quote(); break;
    case 4: approve(); break;
    case 5: start(); break;
    case 6: work(); break;
    case 7: inspect(); break;
    case 8: invoice(); break;
    case 9: pay(); break;
    case 10: deliver(); break;
    default: throw InvalidDataException("Неизвестная команда ремонта");
    }
}

void RepairMenu::executeManagement(int choice) {
    switch (choice) {
    case 11: listOrders(); break;
    case 12: stock(); break;
    case 13: purchase(); break;
    case 14: warranty(); break;
    case 15: appointment(); break;
    case 16: expense(); break;
    case 17: report(); break;
    case 18: notify(); break;
    case 19: cancel(); break;
    case 20: firm_.advanceDay(); break;
    case 21: firm_.tools().serviceAll(); io_.out() << "Инструменты обслужены\n"; break;
    case 22: firm_.warranties().resolve(io_.integer("Номер обращения", 1, maxQuantity)); break;
    default: throw InvalidDataException("Неизвестная команда");
    }
}

std::shared_ptr<Customer> RepairMenu::readCustomer() {
    const auto name = io_.text("Имя клиента");
    const bool phone = io_.yes("Связь по телефону");
    const auto contact = io_.text(phone ? "Телефон" : "Электронная почта");
    const auto city = io_.text("Город");
    const auto street = io_.text("Улица");
    const auto house = io_.text("Дом");
    const auto index = io_.text("Индекс");
    const bool business = io_.yes("Организация");
    return std::make_shared<Customer>(name, ContactInfo(phone ? contact : "", phone ? "" : contact, phone),
        Address(city, street, house, index), business);
}

Device RepairMenu::readDevice() {
    const auto serial = io_.text("Серийный номер");
    const auto brand = io_.text("Производитель");
    const auto model = io_.text("Модель");
    const auto category = io_.text("Категория (phone / laptop / appliance)");
    const int age = io_.integer("Возраст, лет", 0, Device::maxAgeYears);
    return Device(serial, brand, model, category, age);
}

RepairOrder& RepairMenu::selectOrder() {
    return *firm_.orders().find(io_.integer("Номер заказа", 1, maxQuantity));
}

void RepairMenu::accept() {
    const auto customer = readCustomer();
    const auto device = readDevice();
    const auto complaint = io_.text("Жалоба");
    const bool urgent = io_.yes("Срочный ремонт");
    const auto damage = io_.text("Внешнее состояние");
    IntakeChecklist checklist(damage, io_.yes("Согласие на диагностику"));
    if (io_.yes("Есть принадлежность")) { checklist.addAccessory(io_.text("Принадлежность")); }
    auto order = firm_.acceptOrder(IntakeRequest(customer, device, complaint, urgent), checklist);
    io_.out() << order->receipt().summary() << "\nНомер заказа: " << order->number() << '\n';
}

void RepairMenu::diagnose() {
    auto& order = selectOrder();
    DiagnosticReport diagnostic(order.device());
    const int severity = io_.integer("Тяжесть (1-3)", 1, 3);
    const bool risk = io_.yes("Риск безопасности");
    diagnostic.addSymptom(Symptom(order.receipt().request().complaint(), severity, io_.yes("Периодический симптом"), risk));
    const auto measure = io_.text("Измеряемый параметр");
    const int expected = io_.integer("Норма", 0, maxQuantity);
    DiagnosticCheck check(measure, expected, io_.integer("Допуск", 0, maxQuantity));
    check.perform(io_.integer("Фактическое значение", 0, maxQuantity));
    diagnostic.addCheck(check);
    const auto code = io_.text("Код дефекта");
    const auto description = io_.text("Описание дефекта");
    const bool repairable = io_.yes("Ремонтопригодно");
    const bool part = io_.yes("Нужна деталь");
    diagnostic.recordFault(Fault(code, description, severity, repairable, part, risk));
    diagnostic.finalize();
    order.recordDiagnosis(diagnostic, firm_.day());
    io_.out() << "Диагностика завершена. Приоритет: " << diagnostic.priority() << "; отклонений: " << diagnostic.failedChecks() << '\n';
}

void RepairMenu::quote() {
    auto& order = selectOrder();
    RepairPlan plan(order.diagnosis());
    const auto description = io_.text("Операция ремонта");
    const int minutes = io_.integer("План, минут", 1, maxQuantity);
    const bool needsPart = plan.report().requiresPart();
    plan.addTask(RepairTask(description, order.device().category(), minutes, needsPart));
    plan.approve();
    std::vector<std::shared_ptr<StockReservation>> parts;
    if (needsPart) {
        const auto sku = io_.text("Артикул детали (смотрите склад, команда 12)");
        const int quantity = io_.integer("Количество", 1, maxQuantity);
        parts.push_back(firm_.warehouse().reserve(sku, quantity, order.device()));
    }
    order.prepareQuote(plan, firm_.pricing(), parts, firm_.day());
    for (const auto& line : order.estimate().lines()) { io_.out() << line.summary() << '\n'; }
    io_.out() << "Смета: " << order.estimate().total() << " ден. ед.\n";
}

void RepairMenu::approve() {
    auto& order = selectOrder();
    if (io_.yes("Клиент согласен со сметой")) {
        order.approveQuote(firm_.policy(), firm_.day());
        firm_.notify(order);
        io_.out() << "Смета согласована\n";
    }
}

void RepairMenu::start() {
    auto& order = selectOrder();
    order.startRepair(firm_.team(), firm_.day());
    io_.out() << "Назначен мастер: " << order.job().assignment().technician().employee().name() << '\n';
}

void RepairMenu::work() {
    auto& order = selectOrder();
    const int remaining = order.job().plan().nextRemaining();
    if (remaining > 0) {
        io_.out() << "Осталось в операции: " << remaining << " мин.\n";
        order.performWork(io_.integer("Выполнено минут", 1, remaining), firm_.tools(), firm_.day());
    }
    if (order.job().plan().isComplete()) {
        order.finishRepair(firm_.day());
        io_.out() << "Ремонт завершён. Затраты: " << order.job().actualCost() << '\n';
    }
}

QualityTest RepairMenu::readTest(const std::string& name) {
    QualityTest test(name, true);
    test.run(io_.yes("Пройден тест " + name));
    return test;
}

void RepairMenu::inspect() {
    auto& order = selectOrder();
    QualityChecklist checklist(order.device());
    checklist.addTest(readTest("function"));
    checklist.addTest(readTest("safety"));
    io_.out() << (order.inspect(firm_.inspector(), checklist, firm_.day()) ? "Контроль пройден\n" : "Контроль не пройден\n");
}

void RepairMenu::invoice() {
    auto& order = selectOrder();
    order.issueInvoice(firm_.day());
    io_.out() << "К оплате: " << order.invoice().remaining() << '\n';
}

void RepairMenu::pay() {
    auto& order = selectOrder();
    io_.out() << "Остаток: " << order.invoice().remaining() << '\n';
    const Money amount = io_.money("Сумма");
    const auto method = io_.text("Способ (cash / card)");
    io_.out() << order.pay(firm_.cash(), amount, method, firm_.day()).summary() << '\n';
}

void RepairMenu::deliver() {
    auto& order = selectOrder();
    if (!io_.yes("Клиент подтверждает получение")) { return; }
    io_.out() << order.deliver(firm_.warranties(), firm_.policy(), firm_.day()).summary() << "\nУстройство выдано\n";
    firm_.notify(order);
}

void RepairMenu::listOrders() {
    for (const auto& order : firm_.orders().orders()) {
        io_.out() << order->number() << " | " << order->device().description() << " | " << order->stateName() << '\n';
    }
    io_.out() << "Открытых заказов: " << firm_.orders().openCount() << '\n';
}

void RepairMenu::stock() {
    std::vector<std::string> shown;
    for (const auto& batch : firm_.warehouse().batches()) {
        const auto& sku = batch->part().sku();
        if (std::find(shown.begin(), shown.end(), sku) != shown.end()) { continue; }
        shown.push_back(sku);
        io_.out() << sku << " | свободно " << firm_.warehouse().availableQuantity(sku)
            << (firm_.warehouse().needsReorder(sku) ? " | пополнить\n" : "\n");
    }
    io_.out() << "Стоимость склада: " << firm_.warehouse().stockValue() << '\n';
}

void RepairMenu::purchase() {
    const auto sku = io_.text("Артикул имеющейся детали");
    for (const auto& batch : firm_.warehouse().batches()) {
        if (batch->part().sku() != sku) { continue; }
        const int quantity = io_.integer("Количество поступивших деталей", 1, maxQuantity);
        PurchaseOrder purchaseOrder(batch->supplier(), batch->part(), quantity, firm_.day());
        firm_.receivePurchase(purchaseOrder, quantity);
        io_.out() << "Поставка принята\n";
        return;
    }
    throw InvalidDataException("Неизвестный артикул");
}

void RepairMenu::warranty() {
    const auto& order = selectOrder();
    const auto code = io_.text("Код повторного дефекта");
    for (const auto& fault : order.diagnosis().faults()) {
        if (fault.code() != code) { continue; }
        const int number = firm_.warranties().submit(order.delivery().warranty(), fault, firm_.day());
        io_.out() << "Гарантийное обращение: " << number << '\n';
        return;
    }
    throw WarrantyException("Дефект не покрывается гарантией");
}

void RepairMenu::appointment() {
    auto customer = readCustomer();
    const int day = io_.integer("День записи", firm_.day(), maxDay);
    const int startMinute = io_.integer("Начало, минут от полуночи", 0, Appointment::dayMinutes - 1);
    const int duration = io_.integer("Длительность, минут", 1, Appointment::dayMinutes - startMinute);
    firm_.reception().schedule(Appointment(customer, day, startMinute, duration));
    io_.out() << "Запись подтверждена\n";
}

void RepairMenu::expense() {
    const auto category = io_.text("Категория расхода");
    const Money amount = io_.money("Сумма");
    firm_.recordExpense(Expense(category, amount, firm_.day(), io_.text("Назначение")));
    io_.out() << "Расход учтён\n";
}

void RepairMenu::report() {
    io_.out() << firm_.report(io_.integer("День отчёта", 1, firm_.day())).summary() << '\n';
}

void RepairMenu::notify() {
    if (io_.yes("Отправить новое уведомление")) { firm_.notify(selectOrder()); }
    for (const auto& item : firm_.notifications().history()) { io_.out() << item.summary() << '\n'; }
}

void RepairMenu::cancel() {
    selectOrder().cancel(firm_.day());
    io_.out() << "Заказ отменён\n";
}
}
