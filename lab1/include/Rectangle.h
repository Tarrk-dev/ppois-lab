#pragma once

#include <array>
#include <cstdint>
#include <iosfwd>
#include <utility>

/**
 * @brief Прямоугольник с целочисленными вершинами, параллельный осям.
 *
 * Координаты упорядочены: left <= right, bottom <= top.
 * Пустое состояние не имеет вершин и отличается от отрезка или точки.
 * Перемещение и изменение размера сохраняют целочисленность координат.
 */
class Rectangle {
public:
    using Point = std::pair<int, int>;
    using Vertices = std::array<Point, 4>;
    using Size = std::int64_t;

    /** @brief Создаёт пустой прямоугольник. */
    Rectangle() = default;

    /** @brief Создаёт прямоугольник по двум противоположным вершинам. */
    Rectangle(int firstX, int firstY, int secondX, int secondY);

    /** @brief Копирует значение прямоугольника. */
    Rectangle(const Rectangle&) = default;
    /** @brief Присваивает значение другого прямоугольника. */
    Rectangle& operator=(const Rectangle&) = default;
    /** @brief Освобождает объект; динамические ресурсы не используются. */
    ~Rectangle() = default;

    /** @brief Проверяет отсутствие геометрического пересечения (пустое состояние). */
    bool isEmpty() const noexcept;

    /**
     * @brief Возвращает четыре вершины против часовой стрелки от нижней левой.
     * @throws std::logic_error У пустого прямоугольника нет вершин.
     */
    Vertices vertices() const;

    /** @brief Возвращает ширину; у пустого прямоугольника — 0. */
    Size width() const noexcept;
    /** @brief Возвращает высоту; у пустого прямоугольника — 0. */
    Size height() const noexcept;

    /**
     * @brief Сдвигает вершины на deltaX, deltaY.
     * @throws std::logic_error Для пустого объекта.
     * @throws std::overflow_error При выходе координат за диапазон int.
     */
    void move(int deltaX, int deltaY);

    /**
     * @brief Устанавливает новые размеры, сохраняя нижнюю левую вершину.
     * @throws std::invalid_argument При отрицательном размере.
     * @throws std::logic_error Для пустого объекта.
     * @throws std::overflow_error При выходе координат за диапазон int.
     */
    void resize(Size newWidth, Size newHeight);

    /** @brief Увеличивает ширину и высоту на 1, возвращает изменённый объект. */
    Rectangle& operator++();
    /** @brief Увеличивает размеры, возвращает копию прежнего значения. */
    Rectangle operator++(int);
    /** @brief Уменьшает размеры на 1; отрицательный размер запрещён. */
    Rectangle& operator--();
    /** @brief Уменьшает размеры, возвращает копию прежнего значения. */
    Rectangle operator--(int);

    /** @brief Возвращает наименьший прямоугольник, содержащий оба операнда. */
    Rectangle operator+(const Rectangle& other) const;
    /** @brief Заменяет данный прямоугольник охватывающим. */
    Rectangle& operator+=(const Rectangle& other);

    /** @brief Возвращает общую область; непересекающиеся дают пустое значение. */
    Rectangle operator-(const Rectangle& other) const;
    /** @brief Заменяет данный прямоугольник пересечением. */
    Rectangle& operator-=(const Rectangle& other);

    /** @brief Сравнивает нормализованные координаты и пустое состояние. */
    bool operator==(const Rectangle& other) const noexcept;
    /** @brief Проверяет неравенство. */
    bool operator!=(const Rectangle& other) const noexcept;

    /** @brief Записывает left bottom right top либо empty. */
    friend std::ostream& operator<<(std::ostream& output, const Rectangle& rectangle);
    /** @brief Читает четыре координаты или empty; при ошибке не меняет объект. */
    friend std::istream& operator>>(std::istream& input, Rectangle& rectangle);

private:
    int left_ = 0;
    int bottom_ = 0;
    int right_ = 0;
    int top_ = 0;
    bool empty_ = true;

    /** @brief Проверяет, что прямоугольник имеет вершины. */
    void requireNonEmpty() const;
    /** @brief Преобразует координату с проверкой переполнения. */
    static int checkedCoordinate(Size value);
};
