#include "MainMenu.h"

MainMenu::MainMenu(std::istream& input, std::ostream& output)
    : console_(input, output), rectangleMenu_(console_), setMenu_(console_) {}

void MainMenu::printMenu() {
    console_.out() << "\n=== ППОИС. Лабораторная работа №1 ===\n"
                   << "1. Прямоугольник (1.3)\n2. Множество (1.4.1)\n0. Выход\n";
}

bool MainMenu::execute(Command command) {
    switch (command) {
        case Command::exit: return false;
        case Command::rectangle: rectangleMenu_.run(); break;
        case Command::set: setMenu_.run(); break;
        default: throw std::invalid_argument("Нет такого пункта меню.");
    }
    return true;
}

void MainMenu::run() {
    while (true) {
        printMenu();
        try {
            const auto command = static_cast<Command>(console_.readValue<int>("Выбор: "));
            if (!execute(command)) {
                return;
            }
        } catch (const std::ios_base::failure&) {
            return;
        } catch (const std::exception& error) {
            console_.out() << "Ошибка: " << error.what() << '\n';
        }
    }
}
