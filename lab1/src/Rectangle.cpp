#include "Rectangle.h"

#include <algorithm>
#include <istream>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <string>

namespace {
constexpr Rectangle::Size sizeStep = 1;
}

Rectangle::Rectangle(int firstX, int firstY, int secondX, int secondY)
    : left_(std::min(firstX, secondX)),
      bottom_(std::min(firstY, secondY)),
      right_(std::max(firstX, secondX)),
      top_(std::max(firstY, secondY)),
      empty_(false) {}

bool Rectangle::isEmpty() const noexcept {
    return empty_;
}

void Rectangle::requireNonEmpty() const {
    if (empty_) {
        throw std::logic_error("Пустой прямоугольник не имеет координат.");
    }
}

int Rectangle::checkedCoordinate(Size value) {
    if (value < std::numeric_limits<int>::min() || value > std::numeric_limits<int>::max()) {
        throw std::overflow_error("Координата выходит за диапазон int.");
    }
    return static_cast<int>(value);
}

Rectangle::Vertices Rectangle::vertices() const {
    requireNonEmpty();
    return {{{left_, bottom_}, {right_, bottom_}, {right_, top_}, {left_, top_}}};
}

Rectangle::Size Rectangle::width() const noexcept {
    return static_cast<Size>(right_) - left_;
}

Rectangle::Size Rectangle::height() const noexcept {
    return static_cast<Size>(top_) - bottom_;
}

void Rectangle::move(int deltaX, int deltaY) {
    requireNonEmpty();
    // Сначала вычисляем все координаты, чтобы ошибка не изменила объект частично.
    const int newLeft = checkedCoordinate(static_cast<Size>(left_) + deltaX);
    const int newBottom = checkedCoordinate(static_cast<Size>(bottom_) + deltaY);
    const int newRight = checkedCoordinate(static_cast<Size>(right_) + deltaX);
    const int newTop = checkedCoordinate(static_cast<Size>(top_) + deltaY);
    *this = Rectangle(newLeft, newBottom, newRight, newTop);
}

void Rectangle::resize(Size newWidth, Size newHeight) {
    requireNonEmpty();
    if (newWidth < 0 || newHeight < 0) {
        throw std::invalid_argument("Размер не может быть отрицательным.");
    }
    const Size maxWidth = static_cast<Size>(std::numeric_limits<int>::max()) - left_;
    const Size maxHeight = static_cast<Size>(std::numeric_limits<int>::max()) - bottom_;
    if (newWidth > maxWidth || newHeight > maxHeight) {
        throw std::overflow_error("Новые размеры выходят за диапазон координат.");
    }
    right_ = checkedCoordinate(static_cast<Size>(left_) + newWidth);
    top_ = checkedCoordinate(static_cast<Size>(bottom_) + newHeight);
}

Rectangle& Rectangle::operator++() {
    resize(width() + sizeStep, height() + sizeStep);
    return *this;
}

Rectangle Rectangle::operator++(int) {
    const Rectangle previous(*this);
    ++(*this);
    return previous;
}

Rectangle& Rectangle::operator--() {
    resize(width() - sizeStep, height() - sizeStep);
    return *this;
}

Rectangle Rectangle::operator--(int) {
    const Rectangle previous(*this);
    --(*this);
    return previous;
}

Rectangle Rectangle::operator+(const Rectangle& other) const {
    if (empty_) {
        return other;
    }
    if (other.empty_) {
        return *this;
    }
    return Rectangle(std::min(left_, other.left_), std::min(bottom_, other.bottom_),
                     std::max(right_, other.right_), std::max(top_, other.top_));
}

Rectangle& Rectangle::operator+=(const Rectangle& other) {
    *this = *this + other;
    return *this;
}

Rectangle Rectangle::operator-(const Rectangle& other) const {
    if (empty_ || other.empty_) {
        return Rectangle();
    }
    const int intersectionLeft = std::max(left_, other.left_);
    const int intersectionBottom = std::max(bottom_, other.bottom_);
    const int intersectionRight = std::min(right_, other.right_);
    const int intersectionTop = std::min(top_, other.top_);
    if (intersectionLeft > intersectionRight || intersectionBottom > intersectionTop) {
        return Rectangle();
    }
    return Rectangle(intersectionLeft, intersectionBottom, intersectionRight, intersectionTop);
}

Rectangle& Rectangle::operator-=(const Rectangle& other) {
    *this = *this - other;
    return *this;
}

bool Rectangle::operator==(const Rectangle& other) const noexcept {
    return empty_ == other.empty_ && left_ == other.left_ && bottom_ == other.bottom_
           && right_ == other.right_ && top_ == other.top_;
}

bool Rectangle::operator!=(const Rectangle& other) const noexcept {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& output, const Rectangle& rectangle) {
    if (rectangle.empty_) {
        return output << "empty";
    }
    return output << rectangle.left_ << ' ' << rectangle.bottom_ << ' '
                  << rectangle.right_ << ' ' << rectangle.top_;
}

std::istream& operator>>(std::istream& input, Rectangle& rectangle) {
    input >> std::ws;
    if (input.peek() == 'e') {
        std::string token;
        if (input >> token && token == "empty") {
            rectangle = Rectangle();
        } else {
            input.setstate(std::ios::failbit);
        }
        return input;
    }
    int firstX, firstY, secondX, secondY;
    if (input >> firstX >> firstY >> secondX >> secondY) {
        rectangle = Rectangle(firstX, firstY, secondX, secondY);
    }
    return input;
}
