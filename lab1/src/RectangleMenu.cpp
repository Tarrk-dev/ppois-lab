#include "RectangleMenu.h"

RectangleMenu::RectangleMenu(ConsoleIO& console) : console_(console) {}

void RectangleMenu::printMenu() {
    console_.out() << "\n=== ПРЯМОУГОЛЬНИК ===\nТекущий: " << current_ << "\n"
                   << "1. Ввести прямоугольник\n2. Показать вершины и размеры\n"
                   << "3. Переместить\n4. Изменить размеры\n"
                   << "5. ++A\n6. A++\n7. --A\n8. A--\n"
                   << "9. A + B (охват)\n10. A += B\n"
                   << "11. A - B (пересечение)\n12. A -= B\n"
                   << "13. Сравнить с другим\n14. Проверить копирование\n0. Назад\n";
}

void RectangleMenu::run() {
    while (true) {
        printMenu();
        try {
            const auto command = static_cast<Command>(console_.readValue<int>("Выбор: "));
            if (!execute(command)) {
                return;
            }
        } catch (const std::ios_base::failure&) {
            throw;
        } catch (const std::exception& error) {
            console_.out() << "Ошибка: " << error.what() << '\n';
        }
    }
}

bool RectangleMenu::execute(Command command) {
    switch (command) {
        case Command::back: return false;
        case Command::input: current_ = readRectangle(); break;
        case Command::vertices: printVertices(); break;
        case Command::move: moveCurrent(); break;
        case Command::resize: resizeCurrent(); break;
        case Command::compare: compareWithOther(); break;
        case Command::copy: demonstrateCopy(); break;
        default: executeOther(command);
    }
    return true;
}

void RectangleMenu::executeOther(Command command) {
    switch (command) {
        case Command::preIncrement:
        case Command::postIncrement:
        case Command::preDecrement:
        case Command::postDecrement: executeUnary(command); break;
        case Command::bounds:
        case Command::boundsAssign:
        case Command::intersection:
        case Command::intersectionAssign: executeBinary(command); break;
        default: throw std::invalid_argument("Нет такого пункта меню.");
    }
}

Rectangle RectangleMenu::readRectangle() {
    return console_.readValue<Rectangle>("Введите x1 y1 x2 y2 или empty: ");
}

void RectangleMenu::printVertices() {
    const auto vertices = current_.vertices();
    console_.out() << "Вершины: ";
    for (const auto& vertex : vertices) {
        console_.out() << '(' << vertex.first << ", " << vertex.second << ") ";
    }
    console_.out() << "\nШирина: " << current_.width() << ", высота: " << current_.height() << '\n';
}

void RectangleMenu::moveCurrent() {
    const auto delta = console_.readPair<int>("Введите dx dy: ");
    current_.move(delta.first, delta.second);
}

void RectangleMenu::resizeCurrent() {
    const auto size = console_.readPair<Rectangle::Size>("Введите ширину и высоту: ");
    current_.resize(size.first, size.second);
}

void RectangleMenu::showResult(const Rectangle& result) {
    console_.out() << "Результат: " << result << "\nТекущий после операции: " << current_ << '\n';
}

void RectangleMenu::executeUnary(Command command) {
    if (command == Command::preIncrement) {
        showResult(++current_);
    } else if (command == Command::postIncrement) {
        showResult(current_++);
    } else if (command == Command::preDecrement) {
        showResult(--current_);
    } else {
        showResult(current_--);
    }
}

void RectangleMenu::executeBinary(Command command) {
    const Rectangle other = readRectangle();
    if (command == Command::bounds) {
        showResult(current_ + other);
    } else if (command == Command::boundsAssign) {
        showResult(current_ += other);
    } else if (command == Command::intersection) {
        showResult(current_ - other);
    } else {
        showResult(current_ -= other);
    }
}

void RectangleMenu::compareWithOther() {
    const Rectangle other = readRectangle();
    console_.out() << "A == B: " << (current_ == other ? "да" : "нет")
                   << "; A != B: " << (current_ != other ? "да" : "нет") << '\n';
}

void RectangleMenu::demonstrateCopy() {
    const Rectangle copy(current_);
    Rectangle assigned;
    assigned = current_;
    console_.out() << "Копия: " << copy << "; после присваивания: " << assigned << '\n';
}
