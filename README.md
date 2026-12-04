# Лабораторные работы по дисциплине ППОИС

Репозиторий лабораторных работ по курсу «Проектирование программного обеспечения интеллектуальных систем».

## Организация разработки

Для каждой лабораторной работы используется отдельная feature-ветка. Изменения вносятся в ветку `main` через Pull Request после одобрения преподавателем.

## Лабораторные работы

### Лабораторная работа №1. Основы ООП: разработка класса

- Варианты: **1.3 — Прямоугольник**, **1.4.1 — Множество**.
- Рабочая ветка: `feature/lab1-rectangle-set`.
- Язык: C++17.
- Сборка: CMake, MSVC (Windows x64).
- Модульное тестирование: GoogleTest.
- Покрытие кода: OpenCppCoverage — 99,47% (558 из 561 строки).
- Статический анализ: Cppcheck.
- Документация: Doxygen.

[Описание лабораторной работы №1](https://github.com/Tarrk-dev/ppois-lab/blob/feature/lab1-rectangle-set/lab1/README.md) · [Releases](https://github.com/Tarrk-dev/ppois-lab/releases/tag/lab1-9) · [GitHub Actions](https://github.com/Tarrk-dev/ppois-lab/actions)

### Лабораторная работа №2. Крупный ООП-проект

- Вариант: **Фирма по ремонту**.
- Рабочая ветка: `feature/lab2-repair-firm`.
- Язык: C++17.
- Сборка: CMake, MSVC (Windows x64).
- Модульное тестирование: GoogleTest (32 теста и 1 отдельный CLI-тест).
- Покрытие кода: OpenCppCoverage — 99,42% (2044 из 2056 строк).
- Статический анализ: Cppcheck.
- Предметная модель: 55 классов, 260 полей, 213 содержательных методов, 130 ассоциаций, 14 специализированных исключений.
- Документация: README с описанием классов, их полей, методов и связей.

[Описание лабораторной работы №2](https://github.com/Tarrk-dev/ppois-lab/blob/feature/lab2-repair-firm/lab2/README.md) · [Releases](https://github.com/Tarrk-dev/ppois-lab/releases/tag/lab2-1) · [GitHub Actions](https://github.com/Tarrk-dev/ppois-lab/actions)

## Структура репозитория

Целевая структура после объединения одобренных Pull Request:

```text
ppois-lab/
├── .github/workflows/   # Конфигурация CI/CD
├── lab1/               # Первая лабораторная работа
├── lab2/               # Вторая лабораторная работа
├── .gitignore
└── README.md
```

Следующие лабораторные работы будут добавлены в отдельные каталоги `lab3`, `lab4`.
