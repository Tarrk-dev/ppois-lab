#include "SetParser.h"

#include <cctype>
#include <stdexcept>

SetParser::SetParser(std::istream& input) : input_(input) {}

int SetParser::next() {
    input_ >> std::ws;
    return input_.peek();
}

bool SetParser::consume(char expected) {
    if (next() != expected) {
        return false;
    }
    input_.get();
    return true;
}

void SetParser::expect(char expected) {
    if (!consume(expected)) {
        throw std::invalid_argument(std::string("Ожидался символ: ") + expected);
    }
}

bool SetParser::isDelimiter(int character) {
    return character == std::char_traits<char>::eof()
           || character == '{' || character == '}' || character == ','
           || std::isspace(static_cast<unsigned char>(character)) != 0;
}

std::string SetParser::parseAtom() {
    std::string atom;
    int character = next();
    while (!isDelimiter(character)) {
        atom += static_cast<char>(input_.get());
        character = input_.peek();
    }
    if (atom.empty()) {
        throw std::invalid_argument("Ожидался элемент множества.");
    }
    return atom;
}

SetElement SetParser::parseElement() {
    if (next() == '{') {
        return SetElement(parseSet());
    }
    return SetElement(parseAtom());
}

Set SetParser::parseSet() {
    expect('{');
    Set result;
    if (consume('}')) {
        return result;
    }
    do {
        result.add(parseElement());
    } while (consume(','));
    expect('}');
    return result;
}

void SetParser::requireEnd() {
    // После атома на конце строки eofbit уже может быть установлен методом peek().
    if (!input_.eof() && next() != std::char_traits<char>::eof()) {
        throw std::invalid_argument("После значения обнаружен лишний текст.");
    }
}
