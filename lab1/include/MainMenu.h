#pragma once

#include "ConsoleIO.h"
#include "RectangleMenu.h"
#include "SetMenu.h"

/** @brief Единственная точка переключения между заданиями. */
class MainMenu {
public:
    MainMenu(std::istream& input, std::ostream& output);
    MainMenu(const MainMenu&) = delete;
    MainMenu& operator=(const MainMenu&) = delete;
    void run();

private:
    enum class Command { exit = 0, rectangle = 1, set = 2 };

    ConsoleIO console_;
    RectangleMenu rectangleMenu_;
    SetMenu setMenu_;

    bool execute(Command command);
    void printMenu();
};
