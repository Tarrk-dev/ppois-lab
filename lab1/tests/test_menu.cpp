#include "ConsoleIO.h"
#include "MainMenu.h"

#include <gtest/gtest.h>
#include <sstream>
#include <string>

namespace {
std::string runMenu(const std::string& script) {
    std::istringstream input(script);
    std::ostringstream output;
    MainMenu menu(input, output);
    menu.run();
    return output.str();
}

void expectText(const std::string& output, const std::string& expected) {
    EXPECT_NE(output.find(expected), std::string::npos) << expected;
}
}

TEST(ConsoleIOTest, ReadsCompleteValuesAndPairs) {
    std::istringstream input("42  \n -2  7 \n");
    std::ostringstream output;
    ConsoleIO console(input, output);
    EXPECT_EQ(console.readValue<int>("number"), 42);
    EXPECT_EQ(console.readPair<int>("pair"), std::make_pair(-2, 7));
    EXPECT_EQ(output.str(), "numberpair");
    EXPECT_THROW(console.readLine("next"), std::ios_base::failure);
}

TEST(ConsoleIOTest, RejectsMalformedAndExtraValues) {
    std::istringstream input("x\n5 extra\n1\n1 2 3\n");
    std::ostringstream output;
    ConsoleIO console(input, output);
    EXPECT_THROW(console.readValue<int>(""), std::invalid_argument);
    EXPECT_THROW(console.readValue<int>(""), std::invalid_argument);
    EXPECT_THROW(console.readPair<int>(""), std::invalid_argument);
    EXPECT_THROW(console.readPair<int>(""), std::invalid_argument);
}

TEST(MenuTest, MainMenuHandlesUnknownCommandAndExit) {
    const auto output = runMenu("unexpected\n99\n0\n");
    expectText(output, "Лабораторная работа №1");
    expectText(output, "Ошибка:");
    expectText(output, "Нет такого пункта меню.");
}

TEST(MenuTest, RectangleAllCommands) {
    const auto output = runMenu(
        "1\n1\n0 0 3 4\n2\n3\n1 -1\n4\n5 6\n"
        "5\n6\n7\n8\n9\n-2 -2 2 3\n10\n-2 -2 2 3\n"
        "11\n0 0 4 4\n12\n0 0 4 4\n13\n4 4 0 0\n14\n0\n0\n");
    expectText(output, "Вершины:");
    expectText(output, "Ширина: 3, высота: 4");
    expectText(output, "Результат: -2 -2 6 5");
    expectText(output, "Текущий после операции: 0 0 4 4");
    expectText(output, "A == B: да; A != B: нет");
    expectText(output, "Копия: 0 0 4 4");
    EXPECT_EQ(output.find("Ошибка:"), std::string::npos);
}

TEST(MenuTest, RectangleErrorsDoNotTerminateProgram) {
    const auto output = runMenu("1\n2\n99\n1\nwrong\n1\n0 0 3 4\n3\n5\n4\n-1 3\n0\n0\n");
    expectText(output, "Пустой прямоугольник");
    expectText(output, "Нет такого пункта меню.");
    expectText(output, "Некорректное значение");
    expectText(output, "Введите ровно два целых числа.");
    expectText(output, "Размер не может быть отрицательным.");
}

TEST(MenuTest, SetAllCommands) {
    const auto output = runMenu(
        "2\n2\n1\n{a,b,{c}}\n2\n3\nd\n3\na\n4\nd\n4\nz\n5\n6\n{c}\n6\nz\n"
        "7\n{e}\n8\n{e}\n9\n{b,e}\n10\n{b,e}\n11\n{b}\n12\n{b}\n"
        "13\n14\n{e}\n15\n0\n0\n");
    expectText(output, "Множество пусто.");
    expectText(output, "Множество непусто.");
    expectText(output, "Элемент добавлен.");
    expectText(output, "Элемент уже существует.");
    expectText(output, "Элемент удалён.");
    expectText(output, "Элемент отсутствует.");
    expectText(output, "Мощность: 3");
    expectText(output, "Принадлежит.");
    expectText(output, "Не принадлежит.");
    expectText(output, "Результат: {a, b, {c}, e}");
    expectText(output, "Мощность булеана: 2");
    expectText(output, "A == B: да; A != B: нет");
    expectText(output, "Копия: {e}");
    EXPECT_EQ(output.find("Ошибка:"), std::string::npos);
}

TEST(MenuTest, SetInvalidInputsAndCommands) {
    const auto output = runMenu("2\n99\n1\n{a,}\n3\n}\n1\n{a}\n14\n{b}\n0\n0\n");
    expectText(output, "Нет такого пункта меню.");
    expectText(output, "Ошибка:");
    expectText(output, "A == B: нет; A != B: да");
}

TEST(MenuTest, RectangleMenuStatePersistsWhenReturningToMain) {
    const auto output = runMenu("1\n1\n0 0 2 3\n0\n1\n2\n13\n0 0 3 4\n0\n0\n");
    expectText(output, "Ширина: 2, высота: 3");
    expectText(output, "A == B: нет; A != B: да");
}

TEST(MenuTest, EofAtAnyMenuLevel) {
    expectText(runMenu(""), "Лабораторная работа №1");
    expectText(runMenu("1\n"), "ПРЯМОУГОЛЬНИК");
    expectText(runMenu("2\n"), "МНОЖЕСТВО");
    expectText(runMenu("1\n1\n"), "Введите x1 y1 x2 y2");
    expectText(runMenu("2\n3\n"), "Введите элемент");
}
