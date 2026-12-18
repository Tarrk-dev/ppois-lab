#include "ConsoleIO.h"

ConsoleIO::ConsoleIO(std::istream& input, std::ostream& output)
    : input_(input), output_(output) {}

std::string ConsoleIO::readLine(const std::string& prompt) {
    output_ << prompt << std::flush;
    std::string line;
    if (!std::getline(input_, line)) {
        throw std::ios_base::failure("Ввод завершён.");
    }
    return line;
}

std::ostream& ConsoleIO::out() noexcept {
    return output_;
}

bool ConsoleIO::atEnd(std::istream& input) {
    if (!input.eof()) {
        input >> std::ws;
    }
    return input.eof();
}
