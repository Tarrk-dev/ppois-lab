#include "ui/ConsoleIO.h"

namespace repair {
ConsoleIO::ConsoleIO(std::istream& input, std::ostream& output)
    : input_(input), output_(output) {}

std::string ConsoleIO::text(const std::string& prompt) {
    output_ << prompt << ": ";
    std::string value;
    if (!std::getline(input_, value)) { throw std::ios_base::failure("Конец ввода"); }
    requireText(value, prompt);
    return value;
}

Money ConsoleIO::number(const std::string& prompt, Money minimum, Money maximum) {
    std::istringstream in(text(prompt));
    Money result = 0;
    char extra = '\0';
    if (!(in >> result) || (in >> extra) || result < minimum || result > maximum) {
        throw InvalidDataException("Некорректное число: " + prompt);
    }
    return result;
}

int ConsoleIO::integer(const std::string& prompt, int minimum, int maximum) {
    return static_cast<int>(number(prompt, minimum, maximum));
}

Money ConsoleIO::money(const std::string& prompt) {
    return number(prompt, 0, maxMoney);
}

bool ConsoleIO::yes(const std::string& prompt) {
    return integer(prompt + " (1 - да, 0 - нет)", 0, 1) == 1;
}

std::ostream& ConsoleIO::out() noexcept { return output_; }
}
