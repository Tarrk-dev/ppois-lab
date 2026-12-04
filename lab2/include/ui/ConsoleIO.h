#pragma once
#include <iostream>
#include "DomainRules.h"

namespace repair {
class ConsoleIO {
public:
    ConsoleIO(std::istream& input, std::ostream& output);
    std::string text(const std::string& prompt);
    int integer(const std::string& prompt, int minimum, int maximum);
    Money money(const std::string& prompt);
    bool yes(const std::string& prompt);
    std::ostream& out() noexcept;
private:
    std::istream& input_;
    std::ostream& output_;
    Money number(const std::string& prompt, Money minimum, Money maximum);
};
}
