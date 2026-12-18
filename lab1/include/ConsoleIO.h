#pragma once

#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

/** @brief Чтение целых строк и проверка консольного ввода (не предметная логика). */
class ConsoleIO {
public:
    ConsoleIO(std::istream& input, std::ostream& output);
    ConsoleIO(const ConsoleIO&) = delete;
    ConsoleIO& operator=(const ConsoleIO&) = delete;

    /** @brief Читает строку; при завершении потока выбрасывает ios_base::failure. */
    std::string readLine(const std::string& prompt);
    /** @brief Возвращает поток вывода меню. */
    std::ostream& out() noexcept;

    /** @brief Читает ровно одно корректное значение из строки. */
    template<typename T>
    T readValue(const std::string& prompt) {
        std::istringstream line(readLine(prompt));
        T value{};
        if (!(line >> value) || !atEnd(line)) {
            throw std::invalid_argument("Некорректное значение или лишний текст.");
        }
        return value;
    }

    /** @brief Читает пару чисел, отклоняя лишние значения. */
    template<typename T>
    std::pair<T, T> readPair(const std::string& prompt) {
        std::istringstream line(readLine(prompt));
        T first{}, second{};
        if (!(line >> first >> second) || !atEnd(line)) {
            throw std::invalid_argument("Введите ровно два целых числа.");
        }
        return {first, second};
    }

private:
    std::istream& input_;
    std::ostream& output_;
    static bool atEnd(std::istream& input);
};
