#pragma once

#include <iosfwd>
#include <memory>
#include <string>
#include <variant>

class Set;

/**
 * @brief Значение элемента множества: атом или вложенное множество.
 *
 * Атом — непустая строка без пробельных символов, фигурных скобок и запятых.
 * Вложенное множество хранится как неизменяемый снимок, поэтому копии
 * элементов не влияют друг на друга и не образуют циклические ссылки.
 */
class SetElement {
public:
    /** @brief Создаёт атом; недопустимый текст приводит к invalid_argument. */
    explicit SetElement(const std::string& atom);
    /** @brief Сохраняет значение вложенного множества на момент добавления. */
    explicit SetElement(const Set& subset);

    /** @brief Копирует значение элемента (вложенный снимок неизменяем). */
    SetElement(const SetElement&) = default;
    /** @brief Присваивает элемент. */
    SetElement& operator=(const SetElement&) = default;
    /** @brief Освобождает ресурсы стандартных контейнеров. */
    ~SetElement() = default;

    /** @brief Разбирает ровно один атом или вложенное множество. */
    static SetElement fromString(const std::string& text);

    /** @brief Определяет, является ли элемент множеством. */
    bool isSet() const noexcept;
    /** @brief Возвращает вложенное множество; для атома выбрасывает bad_variant_access. */
    const Set& asSet() const;

    /** @brief Сравнивает значения элементов, а не адреса вложенных множеств. */
    bool operator==(const SetElement& other) const;
    /** @brief Проверяет неравенство элементов. */
    bool operator!=(const SetElement& other) const;

    /** @brief Выводит атом либо вложенное множество в текстовом формате. */
    friend std::ostream& operator<<(std::ostream& output, const SetElement& element);
    /** @brief Читает один элемент; при ошибке сохраняет прежнее значение. */
    friend std::istream& operator>>(std::istream& input, SetElement& element);

private:
    std::variant<std::string, std::shared_ptr<const Set>> value_;

    /** @brief Проверяет синтаксис атома. */
    static bool isValidAtom(const std::string& atom);
};
