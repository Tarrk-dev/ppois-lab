#include "ui/DemoFirm.h"
#include "ui/RepairMenu.h"
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    auto firm = repair::makeDemoFirm();
    repair::RepairMenu menu(firm, std::cin, std::cout);
    menu.run();
    return 0;
}
