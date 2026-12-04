#include "TestSupport.h"
using namespace repair;
using namespace repair::test;

namespace {
std::string runMenu(RepairFirm& firm, const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    RepairMenu menu(firm, in, out);
    menu.run();
    return out.str();
}
const std::string customerInput = "Иван\n1\n+375291234567\nМинск\nУлица\n1\n220000\n0\n";
const std::string intake = "1\n" + customerInput + "SN100\nBrand\nModel\nphone\n2\nНе включается\n0\nЦелый корпус\n1\n1\nКабель\n";
const std::string diagnose = "2\n1\n2\n0\n0\nНапряжение\n10\n1\n4\nF1\nНе включается\n1\n1\n";
}
TEST(Console, CompleteRepairAndWarranty) {
    auto firm = makeDemoFirm();
    const auto output = runMenu(firm, intake + diagnose +
        "3\n1\nЗамена модуля\n60\nphone-1\n1\n4\n1\n1\n5\n1\n6\n1\n30\n6\n1\n30\n"
        "7\n1\n0\n1\n7\n1\n1\n1\n8\n1\n9\n1\n50\ncash\n9\n1\n90\ncard\n10\n1\n1\n"
        "11\n12\n14\n1\nF1\n22\n1\n17\n1\n0\n");
    EXPECT_EQ(output.find("Ошибка:"), std::string::npos) << output;
    EXPECT_NE(output.find("Устройство выдано"), std::string::npos);
    EXPECT_NE(output.find("Контроль не пройден"), std::string::npos);
    EXPECT_NE(output.find("выручка 140"), std::string::npos);
    EXPECT_EQ(firm.orders().find(1)->state(), RepairOrder::State::Delivered);
    EXPECT_EQ(firm.warranties().openCount(), 0);
}
TEST(Console, AdministrativeCommandsAndErrors) {
    auto firm = makeDemoFirm();
    const auto output = runMenu(firm, "bad\n23\n\n12\n13\nphone-1\n3\n13\nmissing\n"
        "15\n" + customerInput + "1\n60\n30\n16\nrent\n20\nАренда\n17\n1\n18\n0\n20\n21\n"
        + intake + "18\n1\n1\n19\n1\n11\n0\n");
    EXPECT_NE(output.find("Ошибка:"), std::string::npos);
    EXPECT_NE(output.find("Поставка принята"), std::string::npos);
    EXPECT_NE(output.find("Запись подтверждена"), std::string::npos);
    EXPECT_NE(output.find("Расход учтён"), std::string::npos);
    EXPECT_NE(output.find("Инструменты обслужены"), std::string::npos);
    EXPECT_NE(output.find("Заказ отменён"), std::string::npos);
    EXPECT_EQ(firm.warehouse().availableQuantity("phone-1"), 13);
    EXPECT_EQ(firm.day(), 2);
    EXPECT_EQ(firm.report(1).netCashFlow(), -20);
    EXPECT_EQ(firm.orders().openCount(), 0);
}
TEST(Console, InvalidInputAndEof) {
    auto firm = makeDemoFirm();
    EXPECT_NO_THROW(runMenu(firm, ""));
    EXPECT_NO_THROW(runMenu(firm, "1\n"));
    EXPECT_NE(runMenu(firm, "11x\n11\n0\n").find("Ошибка:"), std::string::npos);
    EXPECT_NE(runMenu(firm, "5\n9\n0\n").find("Ошибка:"), std::string::npos);
    std::istringstream in("1\n10\n2\n");
    std::ostringstream out;
    ConsoleIO io(in, out);
    EXPECT_TRUE(io.yes("да"));
    EXPECT_EQ(io.money("сумма"), 10);
    EXPECT_THROW(io.yes("да"), InvalidDataException);
}
