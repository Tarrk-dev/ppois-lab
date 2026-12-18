#include "SetMenu.h"

SetMenu::SetMenu(ConsoleIO& console) : console_(console) {}

void SetMenu::printMenu() {
    console_.out() << "\n=== МНОЖЕСТВО ===\nТекущее: " << current_ << "\n"
                   << "1. Ввести множество\n2. Проверить пустоту\n"
                   << "3. Добавить элемент\n4. Удалить элемент\n"
                   << "5. Мощность\n6. Проверить принадлежность (A[x])\n"
                   << "7. A + B (объединение)\n8. A += B\n"
                   << "9. A * B (пересечение)\n10. A *= B\n"
                   << "11. A - B (разность)\n12. A -= B\n"
                   << "13. Булеан\n14. Сравнить с другим\n15. Проверить копирование\n0. Назад\n";
}

void SetMenu::run() {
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

bool SetMenu::execute(Command command) {
    switch (command) {
        case Command::back: return false;
        case Command::input: current_ = readSet(); break;
        case Command::empty: showEmpty(); break;
        case Command::add: addElement(); break;
        case Command::remove: removeElement(); break;
        case Command::cardinality: console_.out() << "Мощность: " << current_.cardinality() << '\n'; break;
        case Command::contains: showMembership(); break;
        case Command::powerSet: showPowerSet(); break;
        case Command::compare: compareWithOther(); break;
        case Command::copy: demonstrateCopy(); break;
        default: executeOther(command);
    }
    return true;
}

void SetMenu::executeOther(Command command) {
    switch (command) {
        case Command::unite:
        case Command::unionAssign:
        case Command::intersect:
        case Command::intersectionAssign:
        case Command::difference:
        case Command::differenceAssign: executeBinary(command); break;
        default: throw std::invalid_argument("Нет такого пункта меню.");
    }
}

Set SetMenu::readSet() {
    const std::string text = console_.readLine("Введите множество, например {a, b, {a}}: ");
    return Set::fromString(text);
}

SetElement SetMenu::readElement() {
    const std::string text = console_.readLine("Введите элемент (атом или множество): ");
    return SetElement::fromString(text);
}

void SetMenu::showEmpty() {
    console_.out() << (current_.isEmpty() ? "Множество пусто." : "Множество непусто.") << '\n';
}

void SetMenu::addElement() {
    const bool added = current_.add(readElement());
    console_.out() << (added ? "Элемент добавлен." : "Элемент уже существует.") << '\n';
}

void SetMenu::removeElement() {
    const bool removed = current_.remove(readElement());
    console_.out() << (removed ? "Элемент удалён." : "Элемент отсутствует.") << '\n';
}

void SetMenu::showMembership() {
    const bool contains = current_[readElement()];
    console_.out() << (contains ? "Принадлежит." : "Не принадлежит.") << '\n';
}

void SetMenu::showPowerSet() {
    const Set result = current_.powerSet();
    showResult(result);
    console_.out() << "Мощность булеана: " << result.cardinality() << '\n';
}

void SetMenu::showResult(const Set& result) {
    console_.out() << "Результат: " << result << "\nТекущее после операции: " << current_ << '\n';
}

void SetMenu::executeBinary(Command command) {
    const Set other = readSet();
    switch (command) {
        case Command::unite: showResult(current_ + other); break;
        case Command::unionAssign: showResult(current_ += other); break;
        case Command::intersect: showResult(current_ * other); break;
        case Command::intersectionAssign: showResult(current_ *= other); break;
        case Command::difference: showResult(current_ - other); break;
        default: showResult(current_ -= other);
    }
}

void SetMenu::compareWithOther() {
    const Set other = readSet();
    console_.out() << "A == B: " << (current_ == other ? "да" : "нет")
                   << "; A != B: " << (current_ != other ? "да" : "нет") << '\n';
}

void SetMenu::demonstrateCopy() {
    const Set copy(current_);
    Set assigned;
    assigned = current_;
    console_.out() << "Копия: " << copy << "; после присваивания: " << assigned << '\n';
}
