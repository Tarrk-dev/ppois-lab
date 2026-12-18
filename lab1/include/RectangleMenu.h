#pragma once

#include "ConsoleIO.h"
#include "Rectangle.h"

/** @brief Интерактивная демонстрация операций над прямоугольником. */
class RectangleMenu {
public:
    explicit RectangleMenu(ConsoleIO& console);
    RectangleMenu(const RectangleMenu&) = delete;
    RectangleMenu& operator=(const RectangleMenu&) = delete;
    void run();

private:
    enum class Command {
        back = 0, input = 1, vertices = 2, move = 3, resize = 4,
        preIncrement = 5, postIncrement = 6, preDecrement = 7, postDecrement = 8,
        bounds = 9, boundsAssign = 10, intersection = 11, intersectionAssign = 12,
        compare = 13, copy = 14
    };

    ConsoleIO& console_;
    Rectangle current_;

    void printMenu();
    bool execute(Command command);
    void executeOther(Command command);
    void printVertices();
    void moveCurrent();
    void resizeCurrent();
    void executeUnary(Command command);
    void executeBinary(Command command);
    void compareWithOther();
    void demonstrateCopy();
    Rectangle readRectangle();
    void showResult(const Rectangle& result);
};
