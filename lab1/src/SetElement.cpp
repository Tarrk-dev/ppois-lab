#include "SetElement.h"

#include "Set.h"
#include "SetParser.h"

#include <algorithm>
#include <cctype>
#include <ostream>
#include <sstream>
#include <stdexcept>

SetElement::SetElement(const std::string& atom) : value_(atom) {
    if (!isValidAtom(atom)) {
        throw std::invalid_argument("Атом не может быть пустым или содержать пробелы, скобки и запятые.");
    }
}

SetElement::SetElement(const Set& subset) : value_(std::make_shared<const Set>(subset)) {}

bool SetElement::isValidAtom(const std::string& atom) {
    return !atom.empty() && std::none_of(atom.begin(), atom.end(), [](unsigned char character) {
        return std::isspace(character) != 0 || character == '{' || character == '}' || character == ',';
    });
}

SetElement SetElement::fromString(const std::string& text) {
    std::istringstream input(text);
    SetParser parser(input);
    const SetElement result = parser.parseElement();
    parser.requireEnd();
    return result;
}

bool SetElement::isSet() const noexcept {
    return std::holds_alternative<std::shared_ptr<const Set>>(value_);
}

const Set& SetElement::asSet() const {
    return *std::get<std::shared_ptr<const Set>>(value_);
}

bool SetElement::operator==(const SetElement& other) const {
    if (isSet() != other.isSet()) {
        return false;
    }
    if (isSet()) {
        return asSet() == other.asSet();
    }
    return std::get<std::string>(value_) == std::get<std::string>(other.value_);
}

bool SetElement::operator!=(const SetElement& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& output, const SetElement& element) {
    if (element.isSet()) {
        return output << element.asSet();
    }
    return output << std::get<std::string>(element.value_);
}

std::istream& operator>>(std::istream& input, SetElement& element) {
    try {
        SetParser parser(input);
        element = parser.parseElement();
    } catch (const std::invalid_argument&) {
        input.setstate(std::ios::failbit);
    }
    return input;
}
