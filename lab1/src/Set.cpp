#include "Set.h"

#include "SetParser.h"

#include <algorithm>
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>

Set Set::fromString(const std::string& text) {
    std::istringstream input(text);
    SetParser parser(input);
    const Set result = parser.parseSet();
    parser.requireEnd();
    return result;
}

bool Set::isEmpty() const noexcept {
    return elements_.empty();
}

std::size_t Set::cardinality() const noexcept {
    return elements_.size();
}

bool Set::operator[](const SetElement& element) const {
    return std::find(elements_.begin(), elements_.end(), element) != elements_.end();
}

bool Set::add(const SetElement& element) {
    if ((*this)[element]) {
        return false;
    }
    elements_.push_back(element);
    return true;
}

bool Set::remove(const SetElement& element) {
    const auto position = std::find(elements_.begin(), elements_.end(), element);
    if (position == elements_.end()) {
        return false;
    }
    elements_.erase(position);
    return true;
}

Set Set::operator+(const Set& other) const {
    Set result(*this);
    result += other;
    return result;
}

Set& Set::operator+=(const Set& other) {
    if (this != &other) {
        for (const SetElement& element : other.elements_) {
            add(element);
        }
    }
    return *this;
}

Set Set::operator*(const Set& other) const {
    Set result;
    for (const SetElement& element : elements_) {
        if (other[element]) {
            result.elements_.push_back(element);
        }
    }
    return result;
}

Set& Set::operator*=(const Set& other) {
    *this = *this * other;
    return *this;
}

Set Set::operator-(const Set& other) const {
    Set result;
    for (const SetElement& element : elements_) {
        if (!other[element]) {
            result.elements_.push_back(element);
        }
    }
    return result;
}

Set& Set::operator-=(const Set& other) {
    *this = *this - other;
    return *this;
}

Set Set::powerSet() const {
    Set result;
    result.elements_.emplace_back(Set());
    for (const SetElement& element : elements_) {
        const std::size_t previousCount = result.cardinality();
        for (std::size_t index = 0; index < previousCount; ++index) {
            Set subset(result.elements_[index].asSet());
            // element отсутствует во всех предыдущих подмножествах.
            subset.elements_.push_back(element);
            result.elements_.emplace_back(subset);
        }
    }
    return result;
}

bool Set::operator==(const Set& other) const {
    return cardinality() == other.cardinality()
           && std::all_of(elements_.begin(), elements_.end(), [&](const SetElement& element) {
               return other[element];
           });
}

bool Set::operator!=(const Set& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& output, const Set& set) {
    output << '{';
    bool first = true;
    for (const SetElement& element : set.elements_) {
        if (!first) {
            output << ", ";
        }
        output << element;
        first = false;
    }
    return output << '}';
}

std::istream& operator>>(std::istream& input, Set& set) {
    try {
        SetParser parser(input);
        set = parser.parseSet();
    } catch (const std::invalid_argument&) {
        input.setstate(std::ios::failbit);
    }
    return input;
}
