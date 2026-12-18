#pragma once

#include "ConsoleIO.h"
#include "Set.h"

/** @brief Консольная демонстрация операций над множеством. */
class SetMenu {
public:
    explicit SetMenu(ConsoleIO& console);
    SetMenu(const SetMenu&) = delete;
    SetMenu& operator=(const SetMenu&) = delete;
    void run();

private:
    enum class Command {
        back = 0, input = 1, empty = 2, add = 3, remove = 4, cardinality = 5,
        contains = 6, unite = 7, unionAssign = 8, intersect = 9, intersectionAssign = 10,
        difference = 11, differenceAssign = 12, powerSet = 13, compare = 14, copy = 15
    };

    ConsoleIO& console_;
    Set current_;

    void printMenu();
    bool execute(Command command);
    void executeOther(Command command);
    void executeBinary(Command command);
    void showEmpty();
    void addElement();
    void removeElement();
    void showMembership();
    void showPowerSet();
    void compareWithOther();
    void demonstrateCopy();
    Set readSet();
    SetElement readElement();
    void showResult(const Set& result);
};
