#pragma once

#include "SetElement.h"

#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

/**
 * @brief Конечное неупорядоченное канторовское множество.
 *
 * Элементом может быть атом или другое множество. Дубликаты не добавляются.
 * Равенство не зависит от порядка хранения; вложенные значения сравниваются
 * рекурсивно. Ввод и вывод используют фигурные скобки и запятые.
 */
class Set {
public:
    /** @brief Создаёт пустое множество. */
    Set() = default;
    /** @brief Копирует множество (вложенные снимки неизменяемы). */
    Set(const Set&) = default;
    /** @brief Присваивает значение другого множества. */
    Set& operator=(const Set&) = default;
    /** @brief Автоматически освобождает принадлежащие множеству ресурсы. */
    ~Set() = default;

    /** @brief Строит множество из строки; лишний текст или ошибка синтаксиса запрещены. */
    static Set fromString(const std::string& text);

    /** @brief Проверяет отсутствие элементов. */
    bool isEmpty() const noexcept;
    /** @brief Возвращает число элементов верхнего уровня. */
    std::size_t cardinality() const noexcept;
    /** @brief Добавляет элемент, возвращает true только при изменении множества. */
    bool add(const SetElement& element);
    /** @brief Удаляет элемент, возвращает true только при изменении множества. */
    bool remove(const SetElement& element);
    /** @brief Проверяет принадлежность элемента данному множеству. */
    bool operator[](const SetElement& element) const;

    /** @brief Объединяет два множества, не меняя операнды. */
    Set operator+(const Set& other) const;
    /** @brief Добавляет в текущее множество элементы другого. */
    Set& operator+=(const Set& other);
    /** @brief Возвращает элементы, присутствующие в обоих множествах. */
    Set operator*(const Set& other) const;
    /** @brief Заменяет текущее множество пересечением. */
    Set& operator*=(const Set& other);
    /** @brief Возвращает элементы текущего множества, отсутствующие в другом. */
    Set operator-(const Set& other) const;
    /** @brief Заменяет текущее множество разностью. */
    Set& operator-=(const Set& other);

    /** @brief Возвращает множество всех подмножеств, включая пустое и исходное. */
    Set powerSet() const;

    /** @brief Сравнивает состав множеств независимо от порядка элементов. */
    bool operator==(const Set& other) const;
    /** @brief Проверяет неравенство. */
    bool operator!=(const Set& other) const;

    /** @brief Записывает множество в формате {a, {b}, {}}. */
    friend std::ostream& operator<<(std::ostream& output, const Set& set);
    /** @brief Читает одно множество; при ошибке оставляет объект неизменным. */
    friend std::istream& operator>>(std::istream& input, Set& set);

private:
    std::vector<SetElement> elements_;
};
