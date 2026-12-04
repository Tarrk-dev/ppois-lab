#include "DomainRules.h"
#include <cctype>

namespace repair {
void requireText(const std::string& value, const std::string& field) {
    if (value.empty() || std::all_of(value.begin(), value.end(), [](unsigned char ch) { return std::isspace(ch); })) {
        throw InvalidDataException("Пустое поле: " + field);
    }
}

void requireRange(int value, int minimum, int maximum, const std::string& field) {
    if (value < minimum || value > maximum) {
        throw InvalidDataException("Недопустимое значение: " + field);
    }
}

void requireMoney(Money value) {
    if (value < 0 || value > maxMoney) {
        throw InvalidDataException("Недопустимая денежная сумма");
    }
}

Money addMoney(Money first, Money second) {
    requireMoney(first);
    requireMoney(second);
    if (first > maxMoney - second) {
        throw InvalidDataException("Переполнение денежной суммы");
    }
    return first + second;
}

Money multiplyMoney(Money amount, int quantity) {
    requireMoney(amount);
    requireRange(quantity, 0, maxQuantity, "количество");
    if (quantity != 0 && amount > maxMoney / quantity) {
        throw InvalidDataException("Переполнение стоимости");
    }
    return amount * quantity;
}

Money percentOf(Money amount, int percent) {
    requireMoney(amount);
    requireRange(percent, 0, percentBase, "процент");
    // Разделение до умножения сохраняет целочисленный результат и не переполняет тип.
    return (amount / percentBase) * percent + (amount % percentBase) * percent / percentBase;
}

int addQuantity(int first, int second) {
    requireRange(first, 0, maxQuantity, "количество");
    requireRange(second, 0, maxQuantity, "количество");
    if (first > maxQuantity - second) {
        throw InvalidDataException("Превышен предел количества");
    }
    return first + second;
}

}
