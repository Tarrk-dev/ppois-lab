#pragma once

#include "Set.h"

#include <istream>

/** @brief Внутренний рекурсивный синтаксический анализатор текстового множества. */
class SetParser {
public:
    explicit SetParser(std::istream& input);
    Set parseSet();
    SetElement parseElement();
    void requireEnd();

private:
    std::istream& input_;
    int next();
    bool consume(char expected);
    void expect(char expected);
    std::string parseAtom();
    static bool isDelimiter(int character);
};
