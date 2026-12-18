# Лабораторная работа №2. Крупный ООП-проект

**Вариант: фирма по ремонту. Язык: C++17.**

Область моделирования — сервисный центр, который ремонтирует телефоны (`phone`), ноутбуки (`laptop`) и бытовую технику (`appliance`). Программа работает в консоли Windows. В одной сессии оператор принимает заказы, диагностирует неисправности, составляет план и смету, согласует заказ, назначает мастера, выполняет ремонт, проводит контроль качества, оформляет счёт, принимает оплату и выдаёт устройство с гарантией. Склад, закупка, запись на приём, расходы, отчёт и гарантийные обращения связаны с тем же процессом.

Данные хранятся в памяти до завершения программы; БД и настоящие платежи, SMS или электронные письма не используются. Номера дней условные: первый день — 1, команда «Следующий день» увеличивает номер. Стоимость выражается в целых денежных единицах. Тарифы, лимиты и начальные запасы учебной фирмы задаются при создании в [DemoFirm.cpp](src/ui/DemoFirm.cpp); это параметры демонстрационного сценария.

## Содержание

- [Количественные требования](#количественные-требования)
- [Структура и архитектура](#структура-и-архитектура)
- [Сборка и запуск в Windows](#сборка-и-запуск-в-windows)
- [Тестирование и CI/CD](#тестирование-и-cicd)
- [Демонстрация](#демонстрация)
- [Сводная таблица классов](#сводная-таблица-классов)
- [Подробное описание классов](#подробное-описание-классов)
- [Исключения](#исключения)

## Количественные требования

| Критерий | Требуется | Реализовано |
|---|---:|---:|
| Предметные классы | ≥ 50 | 55 |
| Поля предметных классов | ≥ 150 | 260 |
| Содержательные поведения | ≥ 100 | 213 |
| Ассоциации (только прямые поля) | ≥ 30 | 86 |
| Ассоциации (поля и параметры вместе) | ≥ 30 | 130 |
| Собственные специализированные исключения | ≥ 12 | 14 (+ базовое исключение) |

**Как считалось:** в таблице только 55 предметных классов, не учитываются UI, тесты, классы исключений, перечисление состояний, статические константы и служебные функции. Поля — нестатические члены объекта. Методы в колонке «Поведения» — действия, вычисления и проверки предметной области, без конструкторов, деструкторов, простых геттеров/сеттеров и внутренних вспомогательных проверок. Ассоциацию считаем один раз для каждой направленной пары классов; даже при подсчёте только полей получаем 86 связей. Типы стандартной библиотеки не считаются предметными классами, самоссылки не учитываются. Для каждой связи в подробном описании указан её носитель.

## Структура и архитектура

```text
lab2/
├── include/
│   ├── core/       — клиент, контакт, адрес, устройство
│   ├── intake/     — заявки, приёмка, записи
│   ├── diagnosis/  — измерения, симптомы, дефекты
│   ├── staff/      — сотрудники и назначения
│   ├── stock/      — поставки, склад, инструменты
│   ├── work/       — план, ремонт, расчёт стоимости
│   ├── finance/    — счета, платежи, расходы
│   ├── quality/    — контроль, гарантия, выдача
│   ├── orders/     — заказы, договоры, фирма и отчёты
│   ├── exceptions/ — собственные исключения
│   ├── ui/         — ввод и консольное меню
│   └── DomainRules.h
├── src/            — реализации в соответствующих каталогах
├── tests/          — GoogleTest и отдельный сценарий CLI
├── CMakeLists.txt
└── README.md
.github/workflows/lab2.yml — сборка, тесты и публикация Windows-релиза
```

Один класс предметной области — отдельное объявление в `.h` и реализация в одноимённом `.cpp`. Небольшие классы исключений полностью определены в отдельных заголовках. Поля скрыты в `private`, состояние меняют методы с проверками.

- **RepairFirm** владеет объектами подразделений (приёмная, склад, бригада, касса, гарантийный отдел, реестр и др.). **RepairOrder** объединяет документы и процессы одного ремонта.
- Документы (например, согласованная смета и заключение) хранятся значениями, что сохраняет их снимки на нужном этапе. `std::optional<T>` хранит документ, который появляется только на соответствующей стадии.
- `std::shared_ptr<T>` связывает объекты с общей идентичностью: клиент, мастер, заказ, партия, резерв и гарантия. Например, `WorkAssignment` хранит объект мастера, а `StockReservation` — объект партии. При закрытии или уничтожении незавершённого резерва освобождаются ресурсы. Копирование объектов, владеющих резервом или активным заказом, запрещено.
- Номер заказа служит оператору для поиска объекта в `OrderBook`; после поиска операции работают с самим `RepairOrder`. Номера счёта/платежа используются для учёта, а оплата и возврат работают с объектом `Invoice&`.
- Консольный интерфейс находится в [RepairMenu.h](include/ui/RepairMenu.h), [RepairMenu.cpp](src/ui/RepairMenu.cpp), ввод — в [ConsoleIO.h](include/ui/ConsoleIO.h), [ConsoleIO.cpp](src/ui/ConsoleIO.cpp), [main.cpp](src/main.cpp) запускает приложение. Предметные классы не зависят от меню, консоли и ОС.
- [DomainRules.h](include/DomainRules.h) и [DomainRules.cpp](src/DomainRules.cpp) содержат общие проверки диапазонов, текстовых значений и безопасные вычисления сумм. Это не предметный класс.

### Жизненный цикл заказа

`Received → Diagnosed → Quoted → Approved → Repairing → Repaired → Inspected → Invoiced → Paid → Delivered`.

Когда заказ не дошёл до `Repaired`, его можно отменить (`Cancelled)); детали и мастер освобождаются. При отрицательном контроле заказ остаётся в `Repaired`, контроль можно повторить. После частичной оплаты заказ остаётся в `Invoiced`. Выдача разрешена только после успешной проверки и полной оплаты. При нулевой сумме согласованного счёта сразу устанавливается `Paid`.

## Сборка и запуск в Windows

Необходимы CMake 3.24+, Git (для работы с репозиторием) и Visual Studio 2022 / Build Tools с компонентом «Разработка классических приложений на C++». IDE запускать не требуется. Команды ниже выполняются из корня репозитория в PowerShell. Для тестов GoogleTest 1.15.2 загружается CMake автоматически, если подходящая установленная версия не найдена; при первой конфигурации нужен интернет.

```powershell
cmake -S lab2 -B lab2/build -A x64
cmake --build lab2/build --config Release
.\lab2\build\Release\ppois-lab2.exe
```

Если требуется скачать готовый файл: на GitHub открыть Releases, выбрать выпуск Lab 2 и скачать именно `ppois-lab2.exe` из Assets (не архив *Source code*). Запуск из папки с файлом:

```powershell
.\ppois-lab2.exe
```

Windows-сборка в Actions использует статическую библиотеку времени выполнения MSVC, поэтому для запуска на Windows x64 не нужна среда разработки.

## Тестирование и CI/CD

### Тесты

```powershell
cmake -S lab2 -B lab2/build -A x64
cmake --build lab2/build --config Debug
ctest --test-dir lab2/build -C Debug --output-on-failure
.\lab2\build\Debug\AllTests.exe
```

Тесты: [приём и сотрудники](tests/test_intake_staff.cpp), [склад и ремонт](tests/test_stock_work.cpp), [финансы и качество](tests/test_finance_quality.cpp), [заказы](tests/test_orders.cpp), [меню](tests/test_menu.cpp). Отдельный тест [CLI.Smoke](tests/cli_smoke.cmake) запускает готовый исполняемый файл с [входными данными](tests/smoke_input.txt). Проверяются успешный полный цикл заказа, неверные переходы состояния, частичная оплата, ошибки данных, отсутствие ресурсов, гарантия и обработка ошибок консольного ввода. Все 14 специализированных исключений используются в предметной логике и проверяются тестами.

При локальной проверке: **32 теста GoogleTest + 1 отдельный CLI-тест (33 из 33)**; измерение gcov для исполняемых строк исходников `src` и `include` при запуске полного набора — **1852/1862 99.46%**. Это результат локального тестирования GCC, а не заявка о результате Windows CI. Фактический показатель Windows после загрузки проекта находится в шаге OpenCppCoverage и артефакте `lab2-reports`.

### Статический анализ

Cppcheck исследует исходный C++-код без запуска приложения: выявляет ошибки, потенциально опасные конструкции, проблемы стиля, производительности и переносимости. Локальная проверка Cppcheck 2.17.1 прошла без предупреждений и ошибок.

```powershell
& "$env:ProgramFiles\Cppcheck\cppcheck.exe" --check-level=exhaustive --std=c++17 --language=c++ --enable=warning,style,performance,portability --error-exitcode=1 --suppress=missingIncludeSystem -I lab2/include lab2/src
```

`--error-exitcode=1` переводит замечания линтера в ошибку сборки. `--check-level=exhaustive` включает более глубокую проверку ветвлений. Исключаются только сообщения об отсутствующих системных заголовках, поскольку компилятор проверяет их при сборке.

### Проверка покрытия в Windows

Установить Cppcheck и OpenCppCoverage можно через Chocolatey:

```powershell
choco install cppcheck opencppcoverage -y
```

После Debug-сборки:

```powershell
$root = (Resolve-Path 'lab2').Path
$coverage = Join-Path $env:ProgramFiles 'OpenCppCoverage\OpenCppCoverage.exe'
& $coverage --continue_after_cpp_exception --modules "$root\build\Debug\AllTests.exe" --sources "$root\src" --sources "$root\include" --export_type "cobertura:$root\coverage.xml" -- "$root\build\Debug\AllTests.exe"
[xml]$report = Get-Content "$root\coverage.xml" -Raw
$total = [long]$report.coverage.'lines-valid'
$covered = [long]$report.coverage.'lines-covered'
if ($total -le 0) { throw 'Пустой отчёт' }
100.0 * $covered / $total
```

Собранный XML содержит число покрытых и всех исполняемых строк. CI проверяет именно условие `covered * 100 > total * 90`. Пограничные 90% не проходят. Отчёт включает предметную область и UI, связанный с тестовым исполняемым файлом, а не код GoogleTest.

### GitHub Actions

Пайплайн: [lab2.yml](../.github/workflows/lab2.yml). Он запускается при изменении второй лабораторной в ветке и Pull Request в `main`, не изменяя пайплайн первой лабораторной.

| Шаг | Назначение |
|---|---|
| Checkout | Загружает код текущего коммита |
| Install tools | Устанавливает Cppcheck и OpenCppCoverage на Windows |
| Static analysis | Проверяет исходный код; замечания останавливают пайплайн |
| Configure | Генерирует проект CMake для MSVC x64, подключает GoogleTest |
| Build Debug with PDB symbols | Собирает тестовый и консольный exe с отладочными символами |
| Run all tests including CLI | Запускает все CTest-тесты |
| Enforce line coverage greater than 90 percent | Запускает AllTests под OpenCppCoverage и проверяет строгий порог |
| Build Release | Собирает оптимизированную версию приложения |
| Verify Release tests | Повторно запускает тесты для Release |
| Upload artifacts | Публикует `lab2-windows` (exe) и `lab2-reports` (отчёты) |
| Publish verified Windows build | После успешной сборки публикует Release с exe |

При пуше в `feature/lab2-repair-firm` создаётся **pre-release** до проверки преподавателем. При пуше в `main` после одобренного PR создаётся обычный релиз. На событии pull request идут проверки, но новый релиз не создаётся. Каждый автоматический релиз связан с конкретным коммитом и тегом `lab2-N`, где N — номер запуска. Отчёты скачиваются из Actions → успешный запуск → Artifacts, exe также доступен в Releases → Assets.

## Демонстрация

### Основные команды меню

| № | Действие |
|---:|---|
| 1 | Приём клиента, устройства и заявки с актом |
| 2 | Диагностика симптома, измерения, неисправности |
| 3 | План, резерв детали и расчёт сметы |
| 4 | Согласование сметы и договора клиентом |
| 5 | Назначение мастера и начало работ |
| 6 | Выполнение операции в минутах; при завершении — списание и закрытие ремонта |
| 7 | Контроль функции и безопасности |
| 8 | Выставление счёта |
| 9 | Полная/частичная оплата (cash/card) |
| 10 | Выдача и гарантия |
| 11–12 | Список заказов и остатки склада |
| 13 | Регистрация поставки известного артикула |
| 14 | Гарантийное обращение по коду дефекта выданного заказа |
| 15–16 | Запись на приём и расходы |
| 17–18 | Отчёт дня и уведомления (локальный журнал) |
| 19–20 | Отмена незавершённого заказа, переход к следующему дню |
| 21–22 | Обслуживание инструментов, закрытие гарантийного обращения |
| 0 | Выход |

### Готовый сценарий для защиты

После сборки можно прогнать полностью автоматический сценарий, не набирая все данные вручную:

```powershell
cmd /c "lab2\build\Release\ppois-lab2.exe < lab2\tests\smoke_input.txt"
```

Сценарий начинается с приёма телефона (обычный тариф, возраст 2 года), фиксирует дефект F1, создаёт операцию замены модуля на 60 минут с деталью `phone-1`, согласует смету 140 ден. ед. (20 диагностика + 60 труд + 60 деталь с наценкой), назначает мастера, завершает ремонт и контроль, принимает 140 картой, выдаёт устройство, подаёт и закрывает гарантийное обращение и показывает дневной отчёт с выручкой 140. После закрытия ремонта свободный запас `phone-1` уменьшается с 10 до 9. Можно также вводить команды вручную. Для демонстрации ошибки попробуйте выставить счёт до окончания ремонта либо получить одиннадцать деталей при остатке десять.

## Сводная таблица классов

В столбце «Поведения» учитываются только содержательные методы, а не все объявленные методы. Ссылки в первой колонке ведут к описанию, затем к исходным файлам.

| Класс | Поля | Поведения | Ассоциации (поля и параметры) |
|---|---:|---:|---|
| [ContactInfo](#contactinfo) | 3 | 3 | — |
| [Address](#address) | 4 | 2 | — |
| [Device](#device) | 6 | 4 | — |
| [Customer](#customer) | 5 | 3 | Address, ContactInfo |
| [IntakeRequest](#intakerequest) | 5 | 2 | Customer, Device |
| [IntakeChecklist](#intakechecklist) | 4 | 3 | Device |
| [IntakeReceipt](#intakereceipt) | 4 | 2 | IntakeChecklist, IntakeRequest |
| [Appointment](#appointment) | 5 | 3 | Customer |
| [ReceptionDesk](#receptiondesk) | 5 | 4 | Appointment, IntakeChecklist, IntakeRequest |
| [Symptom](#symptom) | 4 | 2 | — |
| [DiagnosticCheck](#diagnosticcheck) | 5 | 3 | — |
| [Fault](#fault) | 6 | 3 | — |
| [DiagnosticReport](#diagnosticreport) | 5 | 9 | Device, DiagnosticCheck, Fault, Symptom |
| [Employee](#employee) | 6 | 3 | ContactInfo |
| [Skill](#skill) | 4 | 3 | Device |
| [Technician](#technician) | 5 | 6 | Device, Employee, Skill |
| [WorkAssignment](#workassignment) | 7 | 7 | Device, Technician |
| [RepairTeam](#repairteam) | 3 | 4 | Device, Technician |
| [Supplier](#supplier) | 5 | 3 | Address, ContactInfo |
| [Part](#part) | 5 | 2 | Device |
| [StockBatch](#stockbatch) | 5 | 5 | Part, Supplier |
| [StockReservation](#stockreservation) | 3 | 3 | StockBatch |
| [Warehouse](#warehouse) | 4 | 5 | Address, Device, StockBatch |
| [PurchaseOrder](#purchaseorder) | 6 | 4 | Part, Supplier |
| [Tool](#tool) | 4 | 4 | Device |
| [ToolKit](#toolkit) | 3 | 4 | Device, Tool |
| [RepairTask](#repairtask) | 5 | 4 | Device |
| [RepairPlan](#repairplan) | 3 | 8 | DiagnosticReport, RepairTask |
| [RepairJob](#repairjob) | 5 | 4 | RepairPlan, StockReservation, ToolKit, WorkAssignment |
| [ServicePolicy](#servicepolicy) | 4 | 2 | Device |
| [ServicePrice](#serviceprice) | 4 | 3 | Device, StockReservation |
| [EstimateLine](#estimateline) | 4 | 3 | — |
| [Estimate](#estimate) | 4 | 5 | EstimateLine |
| [PricingService](#pricingservice) | 3 | 3 | Customer, Device, RepairPlan, ServicePolicy, ServicePrice, StockReservation |
| [Invoice](#invoice) | 5 | 5 | Estimate |
| [Payment](#payment) | 6 | 4 | Invoice |
| [PaymentReceipt](#paymentreceipt) | 3 | 2 | Invoice, Payment |
| [CashRegister](#cashregister) | 3 | 5 | Invoice, Payment |
| [Expense](#expense) | 5 | 2 | — |
| [ExpenseLedger](#expenseledger) | 3 | 5 | Expense |
| [QualityTest](#qualitytest) | 4 | 3 | — |
| [QualityChecklist](#qualitychecklist) | 3 | 6 | Device, QualityTest |
| [InspectionReport](#inspectionreport) | 3 | 2 | Device, Employee, QualityChecklist |
| [QualityInspector](#qualityinspector) | 4 | 3 | Device, Employee, QualityChecklist |
| [Warranty](#warranty) | 5 | 3 | Device, Fault |
| [WarrantyClaim](#warrantyclaim) | 5 | 4 | Fault, Warranty |
| [WarrantyService](#warrantyservice) | 3 | 4 | DiagnosticReport, Fault, InspectionReport, ServicePolicy, Warranty, WarrantyClaim |
| [DeliveryReceipt](#deliveryreceipt) | 7 | 2 | Customer, Device, InspectionReport, Invoice, Warranty |
| [ServiceAgreement](#serviceagreement) | 5 | 4 | Customer, Estimate |
| [Notification](#notification) | 5 | 2 | ContactInfo |
| [NotificationCenter](#notificationcenter) | 2 | 2 | Customer, Notification |
| [RepairOrder](#repairorder) | 14 | 13 | CashRegister, DeliveryReceipt, Device, DiagnosticReport, Estimate, InspectionReport, IntakeReceipt, Invoice, PaymentReceipt, PricingService, QualityChecklist, QualityInspector, RepairJob, RepairPlan, RepairTeam, ServiceAgreement, ServicePolicy, StockReservation, ToolKit, WarrantyService |
| [OrderBook](#orderbook) | 3 | 6 | Device, IntakeReceipt, RepairOrder |
| [DailyReport](#dailyreport) | 6 | 2 | — |
| [RepairFirm](#repairfirm) | 13 | 6 | CashRegister, Expense, ExpenseLedger, IntakeChecklist, IntakeRequest, NotificationCenter, OrderBook, PricingService, PurchaseOrder, QualityInspector, ReceptionDesk, RepairOrder, RepairTeam, ServicePolicy, ToolKit, Warehouse, WarrantyService |
| **Итого** | **260** | **213** | **130 направленных пар** |

## Подробное описание классов

### ContactInfo

**Назначение:** Контактные данные с проверкой доступного канала связи.

Файлы: [`include/core/ContactInfo.h`](include/core/ContactInfo.h), [`src/core/ContactInfo.cpp`](src/core/ContactInfo.cpp).

**Конструктор:** `ContactInfo(std::string phone, std::string email, bool preferPhone)`.

**Поля (3):**

- `std::string phone_` — Телефон.
- `std::string email_` — Электронная почта.
- `bool preferPhone_` — Предпочтение телефонного канала.

**Содержательные методы (3):**

- `bool canCall() const` — Проверяет наличие номера с цифрами.
- `bool canEmail() const` — Проверяет базовый формат адреса.
- `std::string destination() const` — Выбирает доступный адрес связи.

**Остальные методы (не включены в число поведений):**

- `const std::string& phone() const noexcept` — Возвращает номер телефона.
- `const std::string& email() const noexcept` — Возвращает электронную почту.

**Связи:**

Нет выходящих связей через другие предметные классы в полях или параметрах.

### Address

**Назначение:** Почтовый адрес клиента или мастерской.

Файлы: [`include/core/Address.h`](include/core/Address.h), [`src/core/Address.cpp`](src/core/Address.cpp).

**Конструктор:** `Address(std::string city, std::string street, std::string house, std::string postalCode)`.

**Поля (4):**

- `std::string city_` — Город.
- `std::string street_` — Улица.
- `std::string house_` — Дом.
- `std::string postalCode_` — Почтовый индекс.

**Содержательные методы (2):**

- `std::string format() const` — Формирует полный адрес для обслуживания.
- `bool sameArea(const Address& other) const` — Проверяет нахождение в одной зоне обслуживания.

**Связи:**

Нет выходящих связей через другие предметные классы в полях или параметрах.

### Device

**Назначение:** Устройство, принимаемое в ремонт.

Файлы: [`include/core/Device.h`](include/core/Device.h), [`src/core/Device.cpp`](src/core/Device.cpp).

**Конструктор:** `Device(std::string serial, std::string brand, std::string model, std::string category, int ageYears)`.

**Поля (6):**

- `std::string serial_` — Серийный номер.
- `std::string brand_` — Производитель.
- `std::string model_` — Модель.
- `std::string category_` — Категория устройства.
- `int ageYears_` — Возраст устройства.
- `bool working_` — Признак исправности.

**Содержательные методы (4):**

- `std::string description() const` — Формирует описание устройства.
- `bool matchesCategory(const std::string& category) const` — Определяет совместимость по категории.
- `bool sameDevice(const Device& other) const` — Сравнивает идентичность экземпляра устройства.
- `bool requiresExtraInspection() const` — Определяет необходимость дополнительной проверки.

**Остальные методы (не включены в число поведений):**

- `void markRestored()` — Отмечает восстановленное состояние.
- `const std::string& serial() const noexcept` — Возвращает серийный номер.
- `const std::string& category() const noexcept` — Возвращает категорию.
- `bool isWorking() const noexcept` — Возвращает состояние исправности.

**Связи:**

Нет выходящих связей через другие предметные классы в полях или параметрах.

### Customer

**Назначение:** Клиент ремонтной фирмы и его история обслуживания.

Файлы: [`include/core/Customer.h`](include/core/Customer.h), [`src/core/Customer.cpp`](src/core/Customer.cpp).

**Конструктор:** `Customer(std::string name, ContactInfo contact, Address address, bool business)`.

**Поля (5):**

- `std::string name_` — Имя клиента.
- `ContactInfo contact_` — Контактные данные.
- `Address address_` — Адрес.
- `bool business_` — Корпоративный клиент.
- `int completedRepairs_` — Число завершённых ремонтов.

**Содержательные методы (3):**

- `int discountPercent() const` — Рассчитывает скидку по истории и типу клиента.
- `void recordCompletedRepair()` — Учитывает выданный клиенту ремонт.
- `bool canBeNotified() const` — Проверяет возможность уведомить клиента.

**Остальные методы (не включены в число поведений):**

- `const ContactInfo& contact() const noexcept` — Возвращает контактные данные.
- `const Address& address() const noexcept` — Возвращает адрес.
- `const std::string& name() const noexcept` — Возвращает имя клиента.
- `int completedRepairs() const noexcept` — Возвращает число завершённых ремонтов.

**Связи:**

- [Address](#address) — поле `address_`; параметр `Customer()`.
- [ContactInfo](#contactinfo) — поле `contact_`; параметр `Customer()`.

### IntakeRequest

**Назначение:** Заявка на приём техники в ремонт.

Файлы: [`include/intake/IntakeRequest.h`](include/intake/IntakeRequest.h), [`src/intake/IntakeRequest.cpp`](src/intake/IntakeRequest.cpp).

**Конструктор:** `IntakeRequest(std::shared_ptr<Customer> customer, Device device, std::string complaint, bool urgent)`.

**Поля (5):**

- `std::shared_ptr<Customer> customer_` — Клиент как объект.
- `Device device_` — Принимаемое устройство.
- `std::string complaint_` — Жалоба клиента.
- `bool urgent_` — Срочный заказ.
- `bool accepted_` — Заявка принята.

**Содержательные методы (2):**

- `void accept()` — Принимает заявку после проверки клиента.
- `int priority() const` — Определяет приоритет обслуживания.

**Остальные методы (не включены в число поведений):**

- `const std::shared_ptr<Customer>& customer() const noexcept` — Возвращает объект клиента.
- `const Device& device() const noexcept` — Возвращает устройство.
- `const std::string& complaint() const noexcept` — Возвращает жалобу клиента.
- `bool isUrgent() const noexcept` — Возвращает срочность.
- `bool isAccepted() const noexcept` — Возвращает признак приёма.

**Связи:**

- [Customer](#customer) — поле `customer_`; параметр `IntakeRequest()`.
- [Device](#device) — поле `device_`; параметр `IntakeRequest()`.

### IntakeChecklist

**Назначение:** Акт внешнего осмотра и комплектации при приёме.

Файлы: [`include/intake/IntakeChecklist.h`](include/intake/IntakeChecklist.h), [`src/intake/IntakeChecklist.cpp`](src/intake/IntakeChecklist.cpp).

**Конструктор:** `IntakeChecklist(std::string damageNote, bool consent)`.

**Поля (4):**

- `std::vector<std::string> accessories_` — Перечень принадлежностей.
- `std::string damageNote_` — Описание внешнего состояния.
- `bool consent_` — Согласие на диагностику.
- `bool verified_` — Акт проверен.

**Содержательные методы (3):**

- `bool addAccessory(const std::string& accessory)` — Добавляет неповторяющуюся принадлежность.
- `void verify(const Device& device)` — Проверяет возможность приёма устройства.
- `std::string summary() const` — Формирует запись о состоянии и комплектации.

**Остальные методы (не включены в число поведений):**

- `bool isVerified() const noexcept` — Возвращает признак проверки.

**Связи:**

- [Device](#device) — параметр `verify()`.

### IntakeReceipt

**Назначение:** Квитанция о приёме устройства.

Файлы: [`include/intake/IntakeReceipt.h`](include/intake/IntakeReceipt.h), [`src/intake/IntakeReceipt.cpp`](src/intake/IntakeReceipt.cpp).

**Конструктор:** `IntakeReceipt(int number, IntakeRequest request, IntakeChecklist checklist, int day)`.

**Поля (4):**

- `int number_` — Номер квитанции.
- `IntakeRequest request_` — Принятая заявка.
- `IntakeChecklist checklist_` — Проверенный акт.
- `int day_` — День приёма.

**Содержательные методы (2):**

- `bool canProcess() const` — Проверяет готовность квитанции к работе.
- `std::string summary() const` — Формирует квитанцию для клиента.

**Остальные методы (не включены в число поведений):**

- `int number() const noexcept` — Возвращает номер.
- `int day() const noexcept` — Возвращает день приёма.
- `const IntakeRequest& request() const noexcept` — Возвращает заявку.

**Связи:**

- [IntakeChecklist](#intakechecklist) — поле `checklist_`; параметр `IntakeReceipt()`.
- [IntakeRequest](#intakerequest) — поле `request_`; параметр `IntakeReceipt()`.

### Appointment

**Назначение:** Предварительная запись клиента на приём.

Файлы: [`include/intake/Appointment.h`](include/intake/Appointment.h), [`src/intake/Appointment.cpp`](src/intake/Appointment.cpp).

**Конструктор:** `Appointment(std::shared_ptr<Customer> customer, int day, int startMinute, int duration)`.

**Поля (5):**

- `std::shared_ptr<Customer> customer_` — Записавшийся клиент.
- `int day_` — День записи.
- `int startMinute_` — Начало в минутах.
- `int duration_` — Длительность записи.
- `bool confirmed_` — Подтверждение записи.

**Содержательные методы (3):**

- `void confirm()` — Подтверждает запись при наличии связи.
- `bool overlaps(const Appointment& other) const` — Определяет пересечение временных интервалов.
- `void cancel()` — Отменяет подтверждённую запись.

**Остальные методы (не включены в число поведений):**

- `int day() const noexcept` — Возвращает день записи.
- `bool isConfirmed() const noexcept` — Возвращает статус записи.

**Связи:**

- [Customer](#customer) — поле `customer_`; параметр `Appointment()`.

### ReceptionDesk

**Назначение:** Управление записью клиентов и дневной пропускной способностью.

Файлы: [`include/intake/ReceptionDesk.h`](include/intake/ReceptionDesk.h), [`src/intake/ReceptionDesk.cpp`](src/intake/ReceptionDesk.cpp).

**Конструктор:** `explicit ReceptionDesk(int dailyCapacity)`.

**Поля (5):**

- `std::vector<Appointment> appointments_` — Записи клиентов.
- `int nextReceipt_` — Следующий номер квитанции.
- `int dailyCapacity_` — Максимум приёмов за день.
- `int acceptedToday_` — Принято за день.
- `int day_` — Текущий день.

**Содержательные методы (4):**

- `void schedule(Appointment appointment)` — Подтверждает запись без пересечений.
- `IntakeReceipt accept(IntakeRequest request, IntakeChecklist checklist)` — Принимает устройство с учётом дневного лимита.
- `void advanceDay()` — Переходит к следующему дню и обновляет лимит.
- `int scheduledToday() const` — Подсчитывает актуальные записи на сегодня.

**Остальные методы (не включены в число поведений):**

- `int day() const noexcept` — Возвращает текущий день.

**Связи:**

- [Appointment](#appointment) — поле `appointments_`; параметр `schedule()`.
- [IntakeChecklist](#intakechecklist) — параметр `accept()`.
- [IntakeRequest](#intakerequest) — параметр `accept()`.

### Symptom

**Назначение:** Наблюдаемый признак неисправности.

Файлы: [`include/diagnosis/Symptom.h`](include/diagnosis/Symptom.h), [`src/diagnosis/Symptom.cpp`](src/diagnosis/Symptom.cpp).

**Конструктор:** `Symptom(std::string description, int severity, bool intermittent, bool safetyRisk)`.

**Поля (4):**

- `std::string description_` — Описание симптома.
- `int severity_` — Тяжесть от 1 до 3.
- `bool intermittent_` — Периодический характер.
- `bool safetyRisk_` — Риск для безопасности.

**Содержательные методы (2):**

- `int priority() const` — Определяет приоритет с учётом безопасности.
- `bool requiresLongObservation() const` — Определяет необходимость повторного наблюдения.

**Остальные методы (не включены в число поведений):**

- `bool requiresIsolation() const noexcept` — Возвращает наличие риска.
- `const std::string& description() const noexcept` — Возвращает описание.

**Связи:**

Нет выходящих связей через другие предметные классы в полях или параметрах.

### DiagnosticCheck

**Назначение:** Измерение диагностического параметра.

Файлы: [`include/diagnosis/DiagnosticCheck.h`](include/diagnosis/DiagnosticCheck.h), [`src/diagnosis/DiagnosticCheck.cpp`](src/diagnosis/DiagnosticCheck.cpp).

**Конструктор:** `DiagnosticCheck(std::string name, int expected, int tolerance)`.

**Поля (5):**

- `std::string name_` — Название измерения.
- `int expected_` — Норматив.
- `int tolerance_` — Допуск.
- `int measured_` — Измеренное значение.
- `bool performed_` — Измерение выполнено.

**Содержательные методы (3):**

- `void perform(int measurement)` — Выполняет измерение с валидацией.
- `int deviation() const` — Рассчитывает отклонение от норматива.
- `bool passed() const` — Проверяет попадание в допустимый диапазон.

**Остальные методы (не включены в число поведений):**

- `const std::string& name() const noexcept` — Возвращает название измерения.
- `bool isPerformed() const noexcept` — Возвращает признак выполнения.

**Связи:**

Нет выходящих связей через другие предметные классы в полях или параметрах.

### Fault

**Назначение:** Выявленная неисправность устройства.

Файлы: [`include/diagnosis/Fault.h`](include/diagnosis/Fault.h), [`src/diagnosis/Fault.cpp`](src/diagnosis/Fault.cpp).

**Конструктор:** `Fault(std::string code, std::string description, int severity, bool repairable, bool replacement, bool safetyRisk)`.

**Поля (6):**

- `std::string code_` — Код неисправности.
- `std::string description_` — Описание дефекта.
- `int severity_` — Тяжесть дефекта.
- `bool repairable_` — Ремонтопригодность.
- `bool replacement_` — Требуется запчасть.
- `bool safetyRisk_` — Риск для безопасности.

**Содержательные методы (3):**

- `int priority() const` — Вычисляет приоритет устранения дефекта.
- `bool requiresReplacement() const` — Определяет необходимость запасной части.
- `bool matches(const Fault& other) const` — Сравнивает тип и описание дефекта.

**Остальные методы (не включены в число поведений):**

- `bool canRepair() const noexcept` — Возвращает ремонтопригодность.
- `bool isSafetyRisk() const noexcept` — Возвращает наличие опасности.
- `const std::string& code() const noexcept` — Возвращает код.
- `const std::string& description() const noexcept` — Возвращает описание.

**Связи:**

Нет выходящих связей через другие предметные классы в полях или параметрах.

### DiagnosticReport

**Назначение:** Отчёт диагностики с результатами измерений и дефектами.

Файлы: [`include/diagnosis/DiagnosticReport.h`](include/diagnosis/DiagnosticReport.h), [`src/diagnosis/DiagnosticReport.cpp`](src/diagnosis/DiagnosticReport.cpp).

**Конструктор:** `explicit DiagnosticReport(Device device)`.

**Поля (5):**

- `Device device_` — Диагностируемое устройство.
- `std::vector<Symptom> symptoms_` — Наблюдаемые симптомы.
- `std::vector<DiagnosticCheck> checks_` — Измерения.
- `std::vector<Fault> faults_` — Выявленные дефекты.
- `bool finalized_` — Признак завершённости.

**Содержательные методы (9):**

- `void addSymptom(const Symptom& symptom)` — Добавляет уникальный симптом.
- `void addCheck(const DiagnosticCheck& check)` — Добавляет завершённое уникальное измерение.
- `void recordFault(const Fault& fault)` — Фиксирует неисправность без повторного кода.
- `void finalize()` — Завершает диагностику после проверки полноты.
- `bool repairable() const` — Проверяет ремонтопригодность всех дефектов.
- `bool requiresPart() const` — Определяет потребность в запчастях.
- `bool requiresSafetyTest() const` — Определяет обязательность дополнительного контроля безопасности.
- `int priority() const` — Находит максимальный приоритет диагностики.
- `int failedChecks() const` — Подсчитывает отклонённые измерения.

**Остальные методы (не включены в число поведений):**

- `const Device& device() const noexcept` — Возвращает устройство.
- `const std::vector<Fault>& faults() const noexcept` — Возвращает записанные неисправности.
- `bool isFinalized() const noexcept` — Возвращает статус.
- `void requireOpen() const` — Запрещает изменение закрытого отчёта.

**Связи:**

- [Device](#device) — поле `device_`; параметр `DiagnosticReport()`.
- [DiagnosticCheck](#diagnosticcheck) — поле `checks_`; параметр `addCheck()`.
- [Fault](#fault) — поле `faults_`; параметр `recordFault()`.
- [Symptom](#symptom) — поле `symptoms_`; параметр `addSymptom()`.

### Employee

**Назначение:** Сотрудник ремонтной фирмы.

Файлы: [`include/staff/Employee.h`](include/staff/Employee.h), [`src/staff/Employee.cpp`](src/staff/Employee.cpp).

**Конструктор:** `Employee(std::string id, std::string name, ContactInfo contact, std::string position, Money hourlyRate)`.

**Поля (6):**

- `std::string id_` — Табельный номер.
- `std::string name_` — Имя.
- `ContactInfo contact_` — Контакты.
- `std::string position_` — Должность.
- `Money hourlyRate_` — Почасовая ставка.
- `bool active_` — Активность сотрудника.

**Содержательные методы (3):**

- `Money laborCost(int minutes) const` — Рассчитывает стоимость рабочего времени с округлением вверх.
- `void deactivate()` — Прекращает доступность сотрудника.
- `bool canContact() const` — Проверяет возможность связаться с действующим сотрудником.

**Остальные методы (не включены в число поведений):**

- `const std::string& id() const noexcept` — Возвращает табельный номер.
- `const std::string& name() const noexcept` — Возвращает имя.
- `const std::string& position() const noexcept` — Возвращает должность.
- `bool isActive() const noexcept` — Возвращает активность.

**Связи:**

- [ContactInfo](#contactinfo) — поле `contact_`; параметр `Employee()`.

### Skill

**Назначение:** Квалификация мастера по категории техники.

Файлы: [`include/staff/Skill.h`](include/staff/Skill.h), [`src/staff/Skill.cpp`](src/staff/Skill.cpp).

**Конструктор:** `Skill(std::string category, int level, bool certified)`.

**Поля (4):**

- `std::string category_` — Категория техники.
- `int level_` — Уровень квалификации.
- `int trainingHours_` — Часы обучения.
- `bool certified_` — Наличие допуска.

**Содержательные методы (3):**

- `bool qualifies(const Device& device, int requiredLevel) const` — Проверяет подтверждённую квалификацию для устройства.
- `void train(int hours)` — Учитывает пройденное обучение.
- `void promote()` — Повышает уровень после обучения.

**Остальные методы (не включены в число поведений):**

- `const std::string& category() const noexcept` — Возвращает категорию.
- `int level() const noexcept` — Возвращает квалификационный уровень.

**Связи:**

- [Device](#device) — параметр `qualifies()`.

### Technician

**Назначение:** Мастер с квалификациями и ограничением рабочей нагрузки.

Файлы: [`include/staff/Technician.h`](include/staff/Technician.h), [`src/staff/Technician.cpp`](src/staff/Technician.cpp).

**Конструктор:** `Technician(Employee employee, int capacityMinutes)`.

**Поля (5):**

- `Employee employee_` — Общие данные сотрудника.
- `std::vector<Skill> skills_` — Квалификации.
- `int capacityMinutes_` — Доступное рабочее время.
- `int reservedMinutes_` — Зарезервированное время.
- `bool onDuty_` — На смене.

**Содержательные методы (6):**

- `void addSkill(const Skill& skill)` — Регистрирует квалификацию без дубликатов.
- `bool qualifies(const Device& device, int requiredLevel) const` — Проверяет готовность и квалификацию мастера.
- `int availableMinutes() const` — Вычисляет незанятое рабочее время.
- `void reserve(int minutes)` — Резервирует рабочее время мастера.
- `bool release(int minutes) noexcept` — Освобождает ранее зарезервированное время.
- `void changeDuty(bool onDuty)` — Изменяет смену при отсутствии активных работ.

**Остальные методы (не включены в число поведений):**

- `Money laborCost(int minutes) const` — Передаёт расчёт стоимости сотруднику.
- `const Employee& employee() const noexcept` — Возвращает данные сотрудника.

**Связи:**

- [Device](#device) — параметр `qualifies()`.
- [Employee](#employee) — поле `employee_`; параметр `Technician()`.
- [Skill](#skill) — поле `skills_`; параметр `addSkill()`.

### WorkAssignment

**Назначение:** Назначение мастера на ремонт устройства.

Файлы: [`include/staff/WorkAssignment.h`](include/staff/WorkAssignment.h), [`src/staff/WorkAssignment.cpp`](src/staff/WorkAssignment.cpp).

**Конструктор:** `WorkAssignment(std::shared_ptr<Technician> technician, Device device, int plannedMinutes, int requiredLevel)`.

Копирование объекта запрещено: он управляет состоянием заказа или резервом ресурсов.

**Поля (7):**

- `std::shared_ptr<Technician> technician_` — Связанный мастер.
- `Device device_` — Устройство.
- `int plannedMinutes_` — Плановые минуты.
- `int spentMinutes_` — Фактические минуты.
- `bool active_` — Время зарезервировано.
- `bool finished_` — Работа завершена или отменена.
- `int requiredLevel_` — Необходимая квалификация.

**Содержательные методы (7):**

- `void start()` — Начинает назначение и резервирует время мастера.
- `bool canRecord(int minutes) const` — Проверяет возможность записать затраченное время.
- `void record(int minutes)` — Учитывает выполненную работу в пределах назначения.
- `int remaining() const` — Рассчитывает остаток рабочего времени назначения.
- `void complete()` — Завершает назначение и освобождает мастера.
- `void cancel()` — Отменяет назначение и освобождает время.
- `Money actualCost() const` — Рассчитывает фактическую стоимость труда.

**Остальные методы (не включены в число поведений):**

- `const Technician& technician() const noexcept` — Возвращает связанного мастера.
- `const Device& device() const noexcept` — Возвращает устройство.
- `bool isActive() const noexcept` — Возвращает признак активного назначения.
- `int spentMinutes() const noexcept` — Возвращает потраченное время.
- `~WorkAssignment()` — Освобождает время при уничтожении.

**Связи:**

- [Device](#device) — поле `device_`; параметр `WorkAssignment()`.
- [Technician](#technician) — поле `technician_`; параметр `WorkAssignment()`.

### RepairTeam

**Назначение:** Бригада мастеров и подбор исполнителя.

Файлы: [`include/staff/RepairTeam.h`](include/staff/RepairTeam.h), [`src/staff/RepairTeam.cpp`](src/staff/RepairTeam.cpp).

**Конструктор:** `explicit RepairTeam(std::string name)`.

**Поля (3):**

- `std::string name_` — Название бригады.
- `std::vector<std::shared_ptr<Technician>> technicians_` — Список мастеров.
- `int issuedAssignments_` — Количество созданных назначений.

**Содержательные методы (4):**

- `void addTechnician(const std::shared_ptr<Technician>& technician)` — Регистрирует уникального мастера.
- `std::shared_ptr<Technician> select(const Device& device, int minutes, int requiredLevel) const` — Подбирает подходящего мастера с наибольшим свободным временем.
- `std::shared_ptr<WorkAssignment> createAssignment(const Device& device, int minutes, int requiredLevel)` — Формирует назначение на основе квалификации.
- `int availableCount(const Device& device, int requiredLevel) const` — Подсчитывает доступных квалифицированных мастеров.

**Остальные методы (не включены в число поведений):**

- `const std::vector<std::shared_ptr<Technician>>& technicians() const noexcept` — Возвращает состав бригады.

**Связи:**

- [Device](#device) — параметр `select()`; параметр `createAssignment()`; параметр `availableCount()`.
- [Technician](#technician) — поле `technicians_`; параметр `addTechnician()`.

### Supplier

**Назначение:** Поставщик запасных частей.

Файлы: [`include/stock/Supplier.h`](include/stock/Supplier.h), [`src/stock/Supplier.cpp`](src/stock/Supplier.cpp).

**Конструктор:** `Supplier(std::string name, ContactInfo contact, Address address, int leadDays)`.

**Поля (5):**

- `std::string name_` — Название организации.
- `ContactInfo contact_` — Контакты поставщика.
- `Address address_` — Адрес поставщика.
- `int leadDays_` — Срок поставки.
- `bool approved_` — Допуск к закупкам.

**Содержательные методы (3):**

- `void approve()` — Допускает поставщика с доступным контактом.
- `int expectedDay(int day) const` — Рассчитывает день доставки после допуска.
- `bool servesArea(const Address& address) const` — Определяет местного поставщика.

**Остальные методы (не включены в число поведений):**

- `const std::string& name() const noexcept` — Название поставщика.

**Связи:**

- [Address](#address) — поле `address_`; параметр `Supplier()`; параметр `servesArea()`.
- [ContactInfo](#contactinfo) — поле `contact_`; параметр `Supplier()`.

### Part

**Назначение:** Каталожная запасная часть.

Файлы: [`include/stock/Part.h`](include/stock/Part.h), [`src/stock/Part.cpp`](src/stock/Part.cpp).

**Конструктор:** `Part(std::string sku, std::string name, std::string category, Money price, bool safetyCritical)`.

**Поля (5):**

- `std::string sku_` — Артикул.
- `std::string name_` — Наименование.
- `std::string category_` — Совместимая категория.
- `Money price_` — Закупочная цена.
- `bool safetyCritical_` — Влияние на безопасность.

**Содержательные методы (2):**

- `bool fits(const Device& device) const` — Проверяет совместимость с техникой.
- `Money cost(int quantity) const` — Вычисляет закупочную стоимость партии.

**Остальные методы (не включены в число поведений):**

- `const std::string& sku() const noexcept` — Артикул.
- `const std::string& name() const noexcept` — Наименование.
- `bool isSafetyCritical() const noexcept` — Признак критичности.

**Связи:**

- [Device](#device) — параметр `fits()`.

### StockBatch

**Назначение:** Складская партия деталей от поставщика.

Файлы: [`include/stock/StockBatch.h`](include/stock/StockBatch.h), [`src/stock/StockBatch.cpp`](src/stock/StockBatch.cpp).

**Конструктор:** `StockBatch(Part part, Supplier supplier, int quantity, int receivedDay)`.

**Поля (5):**

- `Part part_` — Характеристики детали.
- `Supplier supplier_` — Поставщик партии.
- `int quantity_` — Фактический остаток.
- `int reserved_` — Зарезервированное количество.
- `int receivedDay_` — День поступления.

**Содержательные методы (5):**

- `int available() const` — Вычисляет свободный остаток.
- `void reserve(int quantity)` — Резервирует свободные детали.
- `bool release(int quantity) noexcept` — Снимает резерв.
- `void consumeReserved(int quantity)` — Списывает детали из партии.
- `Money stockValue() const` — Вычисляет стоимость остатка.

**Остальные методы (не включены в число поведений):**

- `const Part& part() const noexcept` — Связанная деталь.
- `const Supplier& supplier() const noexcept` — Связанный поставщик.
- `int receivedDay() const noexcept` — День поступления.

**Связи:**

- [Part](#part) — поле `part_`; параметр `StockBatch()`.
- [Supplier](#supplier) — поле `supplier_`; параметр `StockBatch()`.

### StockReservation

**Назначение:** Временный резерв деталей для ремонта.

Файлы: [`include/stock/StockReservation.h`](include/stock/StockReservation.h), [`src/stock/StockReservation.cpp`](src/stock/StockReservation.cpp).

**Конструктор:** `StockReservation(std::shared_ptr<StockBatch> batch, int quantity)`.

Копирование объекта запрещено: он управляет состоянием заказа или резервом ресурсов.

**Поля (3):**

- `std::shared_ptr<StockBatch> batch_` — Связанная складская партия.
- `int quantity_` — Количество зарезервированных деталей.
- `bool active_` — Действующий резерв.

**Содержательные методы (3):**

- `void consume()` — Списывает зарезервированные детали.
- `void cancel()` — Возвращает резерв в свободный остаток.
- `Money value() const` — Рассчитывает закупочную стоимость резерва.

**Остальные методы (не включены в число поведений):**

- `const Part& part() const noexcept` — Связанная запчасть.
- `int quantity() const noexcept` — Количество.
- `bool isActive() const noexcept` — Активность.
- `~StockReservation()` — Освобождает незакрытый резерв.

**Связи:**

- [StockBatch](#stockbatch) — поле `batch_`; параметр `StockReservation()`.

### Warehouse

**Назначение:** Склад запчастей ремонтной фирмы.

Файлы: [`include/stock/Warehouse.h`](include/stock/Warehouse.h), [`src/stock/Warehouse.cpp`](src/stock/Warehouse.cpp).

**Конструктор:** `Warehouse(std::string name, Address address, int lowStockLimit)`.

**Поля (4):**

- `std::string name_` — Название склада.
- `Address address_` — Адрес склада.
- `int lowStockLimit_` — Порог пополнения.
- `std::vector<std::shared_ptr<StockBatch>> batches_` — Партии на складе.

**Содержательные методы (5):**

- `void addBatch(const std::shared_ptr<StockBatch>& batch)` — Принимает уникальную складскую партию.
- `int availableQuantity(const std::string& sku) const` — Суммирует свободный остаток артикула.
- `std::shared_ptr<StockReservation> reserve(const std::string& sku, int quantity, const Device& device)` — Резервирует совместимые детали из одной партии.
- `bool needsReorder(const std::string& sku) const` — Определяет необходимость пополнения.
- `Money stockValue() const` — Суммирует стоимость склада.

**Остальные методы (не включены в число поведений):**

- `const std::vector<std::shared_ptr<StockBatch>>& batches() const noexcept` — Партии склада.
- `const Address& address() const noexcept` — Адрес.

**Связи:**

- [Address](#address) — поле `address_`; параметр `Warehouse()`.
- [Device](#device) — параметр `reserve()`.
- [StockBatch](#stockbatch) — поле `batches_`; параметр `addBatch()`.

### PurchaseOrder

**Назначение:** Заявка на закупку запасных частей.

Файлы: [`include/stock/PurchaseOrder.h`](include/stock/PurchaseOrder.h), [`src/stock/PurchaseOrder.cpp`](src/stock/PurchaseOrder.cpp).

**Конструктор:** `PurchaseOrder(Supplier supplier, Part part, int quantity, int day)`.

**Поля (6):**

- `Supplier supplier_` — Выбранный поставщик.
- `Part part_` — Заказываемая запчасть.
- `int quantity_` — Заказанное количество.
- `int received_` — Получено деталей.
- `int expectedDay_` — Ожидаемая дата.
- `bool cancelled_` — Отмена заказа.

**Содержательные методы (4):**

- `int remaining() const` — Вычисляет недопоставленное количество.
- `std::shared_ptr<StockBatch> receive(int quantity, int day)` — Принимает часть поставки и создаёт партию.
- `void cancel()` — Отменяет неполученный остаток.
- `Money remainingCost() const` — Рассчитывает стоимость недопоставленных деталей.

**Остальные методы (не включены в число поведений):**

- `int expectedDay() const noexcept` — Ожидаемый день.

**Связи:**

- [Part](#part) — поле `part_`; параметр `PurchaseOrder()`.
- [Supplier](#supplier) — поле `supplier_`; параметр `PurchaseOrder()`.

### Tool

**Назначение:** Инструмент с ограниченным ресурсом до обслуживания.

Файлы: [`include/stock/Tool.h`](include/stock/Tool.h), [`src/stock/Tool.cpp`](src/stock/Tool.cpp).

**Конструктор:** `Tool(std::string name, std::string category, int serviceLimit)`.

**Поля (4):**

- `std::string name_` — Название инструмента.
- `std::string category_` — Категория техники.
- `int serviceLimit_` — Максимальное число применений.
- `int uses_` — Применений после обслуживания.

**Содержательные методы (4):**

- `bool suitable(const Device& device) const` — Проверяет назначение инструмента.
- `bool ready() const` — Проверяет оставшийся ресурс.
- `void use(const Device& device)` — Учитывает применение подходящего инструмента.
- `void service()` — Восстанавливает ресурс после обслуживания.

**Остальные методы (не включены в число поведений):**

- `const std::string& name() const noexcept` — Название.

**Связи:**

- [Device](#device) — параметр `suitable()`; параметр `use()`.

### ToolKit

**Назначение:** Комплект оборудования мастерской.

Файлы: [`include/stock/ToolKit.h`](include/stock/ToolKit.h), [`src/stock/ToolKit.cpp`](src/stock/ToolKit.cpp).

**Конструктор:** `explicit ToolKit(std::string name)`.

**Поля (3):**

- `std::string name_` — Название комплекта.
- `std::vector<Tool> tools_` — Инструменты.
- `int applications_` — Общее число применений.

**Содержательные методы (4):**

- `void addTool(const Tool& tool)` — Добавляет инструмент без дубликатов.
- `bool canUse(const Device& device) const` — Проверяет доступность инструмента.
- `void useFor(const Device& device)` — Использует первый готовый инструмент.
- `void serviceAll()` — Обслуживает весь комплект.

**Остальные методы (не включены в число поведений):**

- `int applications() const noexcept` — Число применений.

**Связи:**

- [Device](#device) — параметр `canUse()`; параметр `useFor()`.
- [Tool](#tool) — поле `tools_`; параметр `addTool()`.

### RepairTask

**Назначение:** Отдельная технологическая операция ремонта.

Файлы: [`include/work/RepairTask.h`](include/work/RepairTask.h), [`src/work/RepairTask.cpp`](src/work/RepairTask.cpp).

**Конструктор:** `RepairTask(std::string description, std::string category, int plannedMinutes, bool needsPart)`.

**Поля (5):**

- `std::string description_` — Описание операции.
- `std::string category_` — Категория техники.
- `int plannedMinutes_` — Плановая длительность.
- `int spentMinutes_` — Затраченные минуты.
- `bool needsPart_` — Нужна запчасть.

**Содержательные методы (4):**

- `bool matches(const Device& device) const` — Проверяет применимость операции.
- `int remaining() const` — Вычисляет оставшуюся работу.
- `void record(int minutes)` — Регистрирует выполненную часть операции.
- `bool isComplete() const` — Проверяет завершённость операции.

**Остальные методы (не включены в число поведений):**

- `int plannedMinutes() const noexcept` — Длительность.
- `bool needsPart() const noexcept` — Потребность в деталях.
- `const std::string& description() const noexcept` — Название операции.

**Связи:**

- [Device](#device) — параметр `matches()`.

### RepairPlan

**Назначение:** Последовательность операций по результатам диагностики.

Файлы: [`include/work/RepairPlan.h`](include/work/RepairPlan.h), [`src/work/RepairPlan.cpp`](src/work/RepairPlan.cpp).

**Конструктор:** `explicit RepairPlan(DiagnosticReport report)`.

**Поля (3):**

- `DiagnosticReport report_` — Отчёт диагностики.
- `std::vector<RepairTask> tasks_` — Операции ремонта.
- `bool approved_` — План согласован технически.

**Содержательные методы (8):**

- `void addTask(const RepairTask& task)` — Дополняет открытый план новыми подходящими операциями.
- `void approve()` — Согласует полный план ремонта.
- `int plannedDuration() const` — Суммирует длительности операций.
- `bool requiresPart() const` — Проверяет потребность в деталях.
- `bool canPerform(int minutes) const` — Проверяет допустимость очередного шага.
- `int nextRemaining() const` — Находит остаток ближайшей незавершённой операции.
- `void performNext(int minutes)` — Регистрирует прогресс первой незавершённой операции.
- `bool isComplete() const` — Проверяет завершение всего плана.

**Остальные методы (не включены в число поведений):**

- `const DiagnosticReport& report() const noexcept` — Исходная диагностика.
- `bool isApproved() const noexcept` — Согласование.
- `const std::vector<RepairTask>& tasks() const noexcept` — Операции.

**Связи:**

- [DiagnosticReport](#diagnosticreport) — поле `report_`; параметр `RepairPlan()`.
- [RepairTask](#repairtask) — поле `tasks_`; параметр `addTask()`.

### RepairJob

**Назначение:** Выполнение согласованного плана назначенным мастером.

Файлы: [`include/work/RepairJob.h`](include/work/RepairJob.h), [`src/work/RepairJob.cpp`](src/work/RepairJob.cpp).

**Конструктор:** `RepairJob(RepairPlan plan, std::shared_ptr<WorkAssignment> assignment, std::vector<std::shared_ptr<StockReservation>> parts)`.

Копирование объекта запрещено: он управляет состоянием заказа или резервом ресурсов.

**Поля (5):**

- `RepairPlan plan_` — План операций.
- `std::shared_ptr<WorkAssignment> assignment_` — Назначение мастера.
- `std::vector<std::shared_ptr<StockReservation>> parts_` — Резервы деталей.
- `bool finished_` — Ремонт завершён.
- `bool cancelled_` — Ремонт отменён.

**Содержательные методы (4):**

- `void performNext(int minutes, ToolKit& tools)` — Выполняет очередной шаг с учётом оборудования и времени.
- `void finish()` — Закрывает работу, списывает детали и освобождает мастера.
- `void cancel()` — Отменяет незавершённую работу и возвращает ресурсы.
- `Money actualCost() const` — Вычисляет затраты на труд и детали.

**Остальные методы (не включены в число поведений):**

- `const RepairPlan& plan() const noexcept` — Текущий план.
- `const WorkAssignment& assignment() const noexcept` — Назначенный мастер.
- `bool isFinished() const noexcept` — Завершение.

**Связи:**

- [RepairPlan](#repairplan) — поле `plan_`; параметр `RepairJob()`.
- [StockReservation](#stockreservation) — поле `parts_`; параметр `RepairJob()`.
- [ToolKit](#toolkit) — параметр `performNext()`.
- [WorkAssignment](#workassignment) — поле `assignment_`; параметр `RepairJob()`.

### ServicePolicy

**Назначение:** Правила сроков, диагностики, срочности и гарантии.

Файлы: [`include/work/ServicePolicy.h`](include/work/ServicePolicy.h), [`src/work/ServicePolicy.cpp`](src/work/ServicePolicy.cpp).

**Конструктор:** `ServicePolicy(Money diagnosticFee, int urgentPercent, int warrantyDays, int repairDays)`.

**Поля (4):**

- `Money diagnosticFee_` — Плата за диагностику.
- `int urgentPercent_` — Надбавка срочности.
- `int warrantyDays_` — Стандартная гарантия.
- `int repairDays_` — Стандартный срок ремонта.

**Содержательные методы (2):**

- `int dueDay(int day, bool urgent) const` — Определяет обещанный срок по срочности.
- `int warrantyDays(const Device& device) const` — Определяет договорный срок гарантии с учётом возраста.

**Остальные методы (не включены в число поведений):**

- `Money diagnosticFee() const noexcept` — Тариф диагностики.
- `int urgentPercent() const noexcept` — Процент срочности.

**Связи:**

- [Device](#device) — параметр `warrantyDays()`.

### ServicePrice

**Назначение:** Тариф на труд и детали одной категории техники.

Файлы: [`include/work/ServicePrice.h`](include/work/ServicePrice.h), [`src/work/ServicePrice.cpp`](src/work/ServicePrice.cpp).

**Конструктор:** `ServicePrice(std::string category, Money hourlyRate, int markupPercent, Money minimumCharge)`.

**Поля (4):**

- `std::string category_` — Категория техники.
- `Money hourlyRate_` — Почасовой тариф.
- `int markupPercent_` — Наценка на детали.
- `Money minimumCharge_` — Минимальная стоимость труда.

**Содержательные методы (3):**

- `bool supports(const Device& device) const` — Проверяет применимость тарифа.
- `Money quoteLabor(int minutes) const` — Рассчитывает цену труда с минимальным тарифом.
- `Money quoteParts(const StockReservation& reservation) const` — Рассчитывает цену зарезервированных деталей с наценкой.

**Остальные методы (не включены в число поведений):**

- `const std::string& category() const noexcept` — Категория.

**Связи:**

- [Device](#device) — параметр `supports()`.
- [StockReservation](#stockreservation) — параметр `quoteParts()`.

### EstimateLine

**Назначение:** Строка коммерческой сметы ремонта.

Файлы: [`include/work/EstimateLine.h`](include/work/EstimateLine.h), [`src/work/EstimateLine.cpp`](src/work/EstimateLine.cpp).

**Конструктор:** `EstimateLine(std::string description, int quantity, Money unitAmount, bool discountable)`.

**Поля (4):**

- `std::string description_` — Наименование позиции.
- `int quantity_` — Количество.
- `Money unitAmount_` — Цена единицы.
- `bool discountable_` — Разрешена скидка.

**Содержательные методы (3):**

- `Money total() const` — Вычисляет стоимость позиции.
- `Money discountAmount(int percent) const` — Рассчитывает разрешённую скидку позиции.
- `std::string summary() const` — Форматирует строку с количеством и ценой.

**Связи:**

Нет выходящих связей через другие предметные классы в полях или параметрах.

### Estimate

**Назначение:** Смета работ, деталей, скидки и срочности.

Файлы: [`include/work/Estimate.h`](include/work/Estimate.h), [`src/work/Estimate.cpp`](src/work/Estimate.cpp).

**Конструктор:** `Estimate(int discountPercent, int urgentPercent)`.

**Поля (4):**

- `std::vector<EstimateLine> lines_` — Позиции сметы.
- `int discountPercent_` — Скидка клиента.
- `int urgentPercent_` — Надбавка срочности.
- `bool approved_` — Согласование клиентом.

**Содержательные методы (5):**

- `void addLine(const EstimateLine& line)` — Дополняет несогласованную смету.
- `Money subtotal() const` — Суммирует позиции.
- `Money discountAmount() const` — Суммирует применимые скидки.
- `Money total() const` — Вычисляет итог со скидкой и срочностью.
- `void approve()` — Фиксирует согласованную стоимость.

**Остальные методы (не включены в число поведений):**

- `bool isApproved() const noexcept` — Согласование.
- `const std::vector<EstimateLine>& lines() const noexcept` — Строки.

**Связи:**

- [EstimateLine](#estimateline) — поле `lines_`; параметр `addLine()`.

### PricingService

**Назначение:** Формирование сметы по тарифам и политике фирмы.

Файлы: [`include/work/PricingService.h`](include/work/PricingService.h), [`src/work/PricingService.cpp`](src/work/PricingService.cpp).

**Конструктор:** `explicit PricingService(ServicePolicy policy)`.

**Поля (3):**

- `ServicePolicy policy_` — Правила обслуживания.
- `std::vector<ServicePrice> prices_` — Тарифы по категориям.
- `int quotesIssued_` — Количество сформированных смет.

**Содержательные методы (3):**

- `void registerPrice(const ServicePrice& price)` — Регистрирует уникальный тариф категории.
- `const ServicePrice& priceFor(const Device& device) const` — Подбирает тариф для устройства.
- `Estimate quote(const Customer& customer, const RepairPlan& plan, const std::vector<std::shared_ptr<StockReservation>>& parts, bool urgent)` — Создаёт смету из плана, деталей, скидки клиента и срочности.

**Остальные методы (не включены в число поведений):**

- `int quotesIssued() const noexcept` — Число сформированных смет.

**Связи:**

- [Customer](#customer) — параметр `quote()`.
- [Device](#device) — параметр `priceFor()`.
- [RepairPlan](#repairplan) — параметр `quote()`.
- [ServicePolicy](#servicepolicy) — поле `policy_`; параметр `PricingService()`.
- [ServicePrice](#serviceprice) — поле `prices_`; параметр `registerPrice()`.
- [StockReservation](#stockreservation) — параметр `quote()`.

### Invoice

**Назначение:** Счёт по согласованной смете.

Файлы: [`include/finance/Invoice.h`](include/finance/Invoice.h), [`src/finance/Invoice.cpp`](src/finance/Invoice.cpp).

**Конструктор:** `Invoice(Estimate estimate, int number, int day)`.

**Поля (5):**

- `Estimate estimate_` — Согласованная смета.
- `int number_` — Номер счёта.
- `int day_` — День выставления.
- `Money paid_` — Сумма оплаты.
- `bool voided_` — Аннулирование.

**Содержательные методы (5):**

- `Money remaining() const` — Вычисляет задолженность.
- `void accept(Money amount)` — Принимает полную или частичную оплату.
- `void refund(Money amount)` — Учитывает возврат оплаты.
- `bool isPaid() const` — Проверяет полную оплату.
- `void cancel()` — Аннулирует только неоплаченный счёт.

**Остальные методы (не включены в число поведений):**

- `int number() const noexcept` — Номер.
- `int day() const noexcept` — День счёта.
- `Money paid() const noexcept` — Оплаченная сумма.
- `Money total() const` — Итог согласованной сметы.

**Связи:**

- [Estimate](#estimate) — поле `estimate_`; параметр `Invoice()`.

### Payment

**Назначение:** Платёж, применяемый к конкретному счёту.

Файлы: [`include/finance/Payment.h`](include/finance/Payment.h), [`src/finance/Payment.cpp`](src/finance/Payment.cpp).

**Конструктор:** `Payment(int number, Money amount, std::string method, int day)`.

**Поля (6):**

- `int number_` — Номер платежа.
- `Money amount_` — Сумма.
- `std::string method_` — Способ оплаты.
- `int day_` — День оплаты.
- `int invoiceNumber_` — Номер связанного счёта для учёта.
- `bool refunded_` — Возвращён.

**Содержательные методы (4):**

- `void applyTo(Invoice& invoice)` — Проводит платёж по переданному объекту счёта.
- `void refund(Invoice& invoice)` — Возвращает проведённый платёж.
- `bool belongsTo(const Invoice& invoice) const` — Сверяет документ счёта с проведённым платежом.
- `std::string summary() const` — Формирует сведения о платеже.

**Остальные методы (не включены в число поведений):**

- `Money amount() const noexcept` — Сумма.
- `int number() const noexcept` — Номер.
- `int day() const noexcept` — День.
- `bool isRefunded() const noexcept` — Возврат.

**Связи:**

- [Invoice](#invoice) — параметр `applyTo()`; параметр `refund()`; параметр `belongsTo()`.

### PaymentReceipt

**Назначение:** Подтверждение проведённого платежа.

Файлы: [`include/finance/PaymentReceipt.h`](include/finance/PaymentReceipt.h), [`src/finance/PaymentReceipt.cpp`](src/finance/PaymentReceipt.cpp).

**Конструктор:** `PaymentReceipt(Payment payment, Invoice invoice)`.

**Поля (3):**

- `Payment payment_` — Данные платежа.
- `Invoice invoice_` — Снимок счёта после оплаты.
- `Money balanceDue_` — Остаток к оплате.

**Содержательные методы (2):**

- `bool closesInvoice() const` — Подтверждает погашение задолженности.
- `std::string summary() const` — Формирует кассовый чек.

**Остальные методы (не включены в число поведений):**

- `const Payment& payment() const noexcept` — Платёж.

**Связи:**

- [Invoice](#invoice) — поле `invoice_`; параметр `PaymentReceipt()`.
- [Payment](#payment) — поле `payment_`; параметр `PaymentReceipt()`.

### CashRegister

**Назначение:** Касса с учётом платежей и смены.

Файлы: [`include/finance/CashRegister.h`](include/finance/CashRegister.h), [`src/finance/CashRegister.cpp`](src/finance/CashRegister.cpp).

**Конструктор:** `CashRegister()`.

**Поля (3):**

- `std::vector<Payment> payments_` — Журнал платежей.
- `bool open_` — Открытая смена.
- `int nextNumber_` — Следующий номер платежа.

**Содержательные методы (5):**

- `PaymentReceipt takePayment(Invoice& invoice, Money amount, const std::string& method, int day)` — Проводит платёж и выдаёт чек.
- `void refund(Invoice& invoice, int paymentNumber)` — Возвращает платёж по журналу кассы.
- `Money revenue(int day) const` — Считает выручку дня без возвращённых платежей.
- `void close()` — Закрывает смену.
- `void reopen()` — Открывает новую смену.

**Связи:**

- [Invoice](#invoice) — параметр `takePayment()`; параметр `refund()`.
- [Payment](#payment) — поле `payments_`.

### Expense

**Назначение:** Расход фирмы, подлежащий согласованию.

Файлы: [`include/finance/Expense.h`](include/finance/Expense.h), [`src/finance/Expense.cpp`](src/finance/Expense.cpp).

**Конструктор:** `Expense(std::string category, Money amount, int day, std::string description)`.

**Поля (5):**

- `std::string category_` — Категория расхода.
- `Money amount_` — Сумма.
- `int day_` — День расхода.
- `std::string description_` — Назначение расхода.
- `bool approved_` — Расход утверждён.

**Содержательные методы (2):**

- `void approve(Money limit)` — Утверждает расход в пределах лимита.
- `bool isFor(const std::string& category) const` — Классифицирует расход.

**Остальные методы (не включены в число поведений):**

- `Money amount() const noexcept` — Сумма.
- `int day() const noexcept` — День.
- `bool isApproved() const noexcept` — Согласование.

**Связи:**

Нет выходящих связей через другие предметные классы в полях или параметрах.

### ExpenseLedger

**Назначение:** Реестр расходов фирмы с бюджетным ограничением.

Файлы: [`include/finance/ExpenseLedger.h`](include/finance/ExpenseLedger.h), [`src/finance/ExpenseLedger.cpp`](src/finance/ExpenseLedger.cpp).

**Конструктор:** `ExpenseLedger(std::string name, Money budget)`.

**Поля (3):**

- `std::string name_` — Название реестра.
- `Money budget_` — Лимит бюджета.
- `std::vector<Expense> expenses_` — Утверждённые расходы.

**Содержательные методы (5):**

- `Money spent() const` — Суммирует расходы.
- `Money remaining() const` — Рассчитывает свободный бюджет.
- `void record(const Expense& expense)` — Регистрирует утверждённый расход в пределах бюджета.
- `Money spentOn(int day) const` — Считает расходы за выбранный день.
- `Money totalByCategory(const std::string& category) const` — Суммирует расходы по назначению.

**Связи:**

- [Expense](#expense) — поле `expenses_`; параметр `record()`.

### QualityTest

**Назначение:** Испытание отремонтированной техники.

Файлы: [`include/quality/QualityTest.h`](include/quality/QualityTest.h), [`src/quality/QualityTest.cpp`](src/quality/QualityTest.cpp).

**Конструктор:** `QualityTest(std::string name, bool required)`.

**Поля (4):**

- `std::string name_` — Название испытания.
- `bool required_` — Обязательность.
- `bool performed_` — Испытание проведено.
- `bool passed_` — Успешность.

**Содержательные методы (3):**

- `void run(bool result)` — Регистрирует результат испытания.
- `bool blocksRelease() const` — Определяет, препятствует ли испытание выдаче.
- `void reset()` — Сбрасывает результат для повторной проверки.

**Остальные методы (не включены в число поведений):**

- `const std::string& name() const noexcept` — Название.
- `bool isRequired() const noexcept` — Обязательность.
- `bool isPerformed() const noexcept` — Выполнение.
- `bool passed() const noexcept` — Результат.

**Связи:**

Нет выходящих связей через другие предметные классы в полях или параметрах.

### QualityChecklist

**Назначение:** Акт обязательных и дополнительных проверок устройства.

Файлы: [`include/quality/QualityChecklist.h`](include/quality/QualityChecklist.h), [`src/quality/QualityChecklist.cpp`](src/quality/QualityChecklist.cpp).

**Конструктор:** `explicit QualityChecklist(Device device)`.

**Поля (3):**

- `Device device_` — Проверяемая техника.
- `std::vector<QualityTest> tests_` — Испытания.
- `bool finalized_` — Акт закрыт.

**Содержательные методы (6):**

- `void addTest(const QualityTest& test)` — Добавляет испытание без дубликата.
- `bool hasTest(const std::string& name) const` — Проверяет наличие испытания.
- `bool hasRequiredTest(const std::string& name) const` — Проверяет обязательность заданного испытания.
- `void finalize()` — Закрывает акт после выполнения обязательных испытаний.
- `bool allRequiredPassed() const` — Проверяет разрешение на выдачу.
- `int rejectedCount() const` — Подсчитывает проваленные испытания.

**Остальные методы (не включены в число поведений):**

- `const Device& device() const noexcept` — Устройство.
- `bool isFinalized() const noexcept` — Статус акта.

**Связи:**

- [Device](#device) — поле `device_`; параметр `QualityChecklist()`.
- [QualityTest](#qualitytest) — поле `tests_`; параметр `addTest()`.

### InspectionReport

**Назначение:** Заключение контролёра о пригодности техники к выдаче.

Файлы: [`include/quality/InspectionReport.h`](include/quality/InspectionReport.h), [`src/quality/InspectionReport.cpp`](src/quality/InspectionReport.cpp).

**Конструктор:** `InspectionReport(QualityChecklist checklist, Employee inspector, int day)`.

**Поля (3):**

- `QualityChecklist checklist_` — Закрытый акт испытаний.
- `Employee inspector_` — Контролёр качества.
- `int day_` — День проверки.

**Содержательные методы (2):**

- `bool permitsRelease(const Device& device) const` — Разрешает выдачу именно проверенного устройства.
- `std::string summary() const` — Формирует заключение контролёра.

**Остальные методы (не включены в число поведений):**

- `int day() const noexcept` — День.
- `const QualityChecklist& checklist() const noexcept` — Акт.

**Связи:**

- [Device](#device) — параметр `permitsRelease()`.
- [Employee](#employee) — поле `inspector_`; параметр `InspectionReport()`.
- [QualityChecklist](#qualitychecklist) — поле `checklist_`; параметр `InspectionReport()`.

### QualityInspector

**Назначение:** Сотрудник, допущенный к контролю качества определённой техники.

Файлы: [`include/quality/QualityInspector.h`](include/quality/QualityInspector.h), [`src/quality/QualityInspector.cpp`](src/quality/QualityInspector.cpp).

**Конструктор:** `QualityInspector(Employee employee, std::vector<std::string> categories)`.

**Поля (4):**

- `Employee employee_` — Данные контролёра.
- `std::vector<std::string> categories_` — Допущенные категории.
- `int inspected_` — Всего проверено.
- `int rejected_` — Отклонено.

**Содержательные методы (3):**

- `bool canInspect(const Device& device) const` — Проверяет полномочия контролёра.
- `InspectionReport inspect(QualityChecklist checklist, int day)` — Проводит контроль и учитывает результаты.
- `int failurePercent() const` — Вычисляет процент отклонённых устройств.

**Связи:**

- [Device](#device) — параметр `canInspect()`.
- [Employee](#employee) — поле `employee_`; параметр `QualityInspector()`.
- [QualityChecklist](#qualitychecklist) — параметр `inspect()`.

### Warranty

**Назначение:** Гарантия на устранённые неисправности конкретного устройства.

Файлы: [`include/quality/Warranty.h`](include/quality/Warranty.h), [`src/quality/Warranty.cpp`](src/quality/Warranty.cpp).

**Конструктор:** `Warranty(Device device, std::vector<Fault> faults, int startDay, int duration)`.

**Поля (5):**

- `Device device_` — Устройство.
- `std::vector<Fault> faults_` — Покрываемые дефекты.
- `int startDay_` — Начало гарантии.
- `int duration_` — Длительность.
- `bool active_` — Действительность.

**Содержательные методы (3):**

- `int remainingDays(int day) const` — Рассчитывает оставшийся срок с исключённой конечной датой.
- `bool covers(const Device& device, const Fault& fault, int day) const` — Проверяет устройство, дефект и срок.
- `void revoke()` — Прекращает действие гарантии.

**Остальные методы (не включены в число поведений):**

- `const Device& device() const noexcept` — Устройство.
- `int startDay() const noexcept` — День начала.

**Связи:**

- [Device](#device) — поле `device_`; параметр `Warranty()`; параметр `covers()`.
- [Fault](#fault) — поле `faults_`; параметр `Warranty()`; параметр `covers()`.

### WarrantyClaim

**Назначение:** Обращение по повторной гарантийной неисправности.

Файлы: [`include/quality/WarrantyClaim.h`](include/quality/WarrantyClaim.h), [`src/quality/WarrantyClaim.cpp`](src/quality/WarrantyClaim.cpp).

**Конструктор:** `WarrantyClaim(std::shared_ptr<Warranty> warranty, Fault fault, int day)`.

**Поля (5):**

- `std::shared_ptr<Warranty> warranty_` — Связанная гарантия.
- `Fault fault_` — Заявленный дефект.
- `int day_` — День обращения.
- `bool submitted_` — Зарегистрировано.
- `bool resolved_` — Рассмотрено.

**Содержательные методы (4):**

- `bool eligible() const` — Проверяет гарантийность повторного дефекта.
- `void submit()` — Регистрирует допустимое обращение.
- `void resolve()` — Закрывает обработанное обращение.
- `bool isOpen() const` — Определяет незакрытое обращение.

**Остальные методы (не включены в число поведений):**

- `const Warranty& warranty() const noexcept` — Гарантия.

**Связи:**

- [Fault](#fault) — поле `fault_`; параметр `WarrantyClaim()`.
- [Warranty](#warranty) — поле `warranty_`; параметр `WarrantyClaim()`.

### WarrantyService

**Назначение:** Учёт выданных гарантий и повторных обращений.

Файлы: [`include/quality/WarrantyService.h`](include/quality/WarrantyService.h), [`src/quality/WarrantyService.cpp`](src/quality/WarrantyService.cpp).

**Конструктор:** `WarrantyService()`.

**Поля (3):**

- `std::vector<std::shared_ptr<Warranty>> warranties_` — Выданные гарантии.
- `std::vector<WarrantyClaim> claims_` — Гарантийные обращения.
- `int resolvedCount_` — Рассмотрено обращений.

**Содержательные методы (4):**

- `std::shared_ptr<Warranty> issue(const InspectionReport& report, const DiagnosticReport& diagnosis, const ServicePolicy& policy, int day)` — Выдаёт гарантию после успешного контроля.
- `int submit(const std::shared_ptr<Warranty>& warranty, const Fault& fault, int day)` — Регистрирует обращение по выданной гарантии.
- `void resolve(int number)` — Закрывает указанное обращение.
- `int openCount() const` — Подсчитывает открытые обращения.

**Связи:**

- [DiagnosticReport](#diagnosticreport) — параметр `issue()`.
- [Fault](#fault) — параметр `submit()`.
- [InspectionReport](#inspectionreport) — параметр `issue()`.
- [ServicePolicy](#servicepolicy) — параметр `issue()`.
- [Warranty](#warranty) — поле `warranties_`; параметр `submit()`.
- [WarrantyClaim](#warrantyclaim) — поле `claims_`.

### DeliveryReceipt

**Назначение:** Акт выдачи исправной и оплаченной техники клиенту.

Файлы: [`include/quality/DeliveryReceipt.h`](include/quality/DeliveryReceipt.h), [`src/quality/DeliveryReceipt.cpp`](src/quality/DeliveryReceipt.cpp).

**Конструктор:** `DeliveryReceipt(Device device, std::shared_ptr<Customer> customer, Invoice invoice, InspectionReport inspection, std::shared_ptr<Warranty> warranty, int day)`.

**Поля (7):**

- `Device device_` — Выдаваемое устройство.
- `std::shared_ptr<Customer> customer_` — Получатель.
- `Invoice invoice_` — Оплаченный счёт.
- `InspectionReport inspection_` — Заключение контролёра.
- `std::shared_ptr<Warranty> warranty_` — Гарантийный документ.
- `int day_` — Дата выдачи.
- `bool signed_` — Подпись клиента.

**Содержательные методы (2):**

- `void sign(const Customer& customer)` — Подтверждает выдачу владельцу и обновляет историю.
- `std::string summary() const` — Формирует акт выдачи с гарантией.

**Остальные методы (не включены в число поведений):**

- `bool isSigned() const noexcept` — Подпись.
- `int day() const noexcept` — День.
- `const std::shared_ptr<Warranty>& warranty() const noexcept` — Гарантия.

**Связи:**

- [Customer](#customer) — поле `customer_`; параметр `DeliveryReceipt()`; параметр `sign()`.
- [Device](#device) — поле `device_`; параметр `DeliveryReceipt()`.
- [InspectionReport](#inspectionreport) — поле `inspection_`; параметр `DeliveryReceipt()`.
- [Invoice](#invoice) — поле `invoice_`; параметр `DeliveryReceipt()`.
- [Warranty](#warranty) — поле `warranty_`; параметр `DeliveryReceipt()`.

### ServiceAgreement

**Назначение:** Согласие клиента на смету и срок исполнения.

Файлы: [`include/orders/ServiceAgreement.h`](include/orders/ServiceAgreement.h), [`src/orders/ServiceAgreement.cpp`](src/orders/ServiceAgreement.cpp).

**Конструктор:** `ServiceAgreement(std::shared_ptr<Customer> customer, Estimate estimate, int dueDay)`.

**Поля (5):**

- `std::shared_ptr<Customer> customer_` — Сторона договора.
- `Estimate estimate_` — Согласованная стоимость.
- `int dueDay_` — Крайний срок начала работ.
- `int signedDay_` — День согласования.
- `bool withdrawn_` — Договор отозван.

**Содержательные методы (4):**

- `void authorize(int day)` — Подписывает договор в допустимый срок.
- `bool permitsStart(int day) const` — Проверяет согласие клиента и срок начала ремонта.
- `void withdraw()` — Отзывает согласие на работы.
- `Money agreedPrice() const` — Определяет согласованную цену.

**Остальные методы (не включены в число поведений):**

- `int dueDay() const noexcept` — Крайний день.

**Связи:**

- [Customer](#customer) — поле `customer_`; параметр `ServiceAgreement()`.
- [Estimate](#estimate) — поле `estimate_`; параметр `ServiceAgreement()`.

### Notification

**Назначение:** Уведомление клиента о состоянии ремонта.

Файлы: [`include/orders/Notification.h`](include/orders/Notification.h), [`src/orders/Notification.cpp`](src/orders/Notification.cpp).

**Конструктор:** `Notification(ContactInfo contact, std::string message, int day)`.

**Поля (5):**

- `ContactInfo contact_` — Контакт получателя.
- `std::string message_` — Текст сообщения.
- `int day_` — День уведомления.
- `std::string destination_` — Выбранный канал.
- `bool sent_` — Передано в журнал.

**Содержательные методы (2):**

- `void send()` — Выбирает канал и имитирует отправку в локальный журнал.
- `std::string summary() const` — Формирует запись уведомления.

**Остальные методы (не включены в число поведений):**

- `int day() const noexcept` — День.
- `bool isSent() const noexcept` — Статус.

**Связи:**

- [ContactInfo](#contactinfo) — поле `contact_`; параметр `Notification()`.

### NotificationCenter

**Назначение:** Локальный журнал уведомлений ремонтной фирмы.

Файлы: [`include/orders/NotificationCenter.h`](include/orders/NotificationCenter.h), [`src/orders/NotificationCenter.cpp`](src/orders/NotificationCenter.cpp).

**Конструктор:** `NotificationCenter()`.

**Поля (2):**

- `std::vector<Notification> notifications_` — Зарегистрированные уведомления.
- `int sentCount_` — Количество переданных уведомлений.

**Содержательные методы (2):**

- `void notify(const Customer& customer, const std::string& message, int day)` — Создаёт уведомление по контактам реального клиента.
- `int countOn(int day) const` — Подсчитывает сообщения за день.

**Остальные методы (не включены в число поведений):**

- `const std::vector<Notification>& history() const noexcept` — История уведомлений.
- `int sentCount() const noexcept` — Число сообщений.

**Связи:**

- [Customer](#customer) — параметр `notify()`.
- [Notification](#notification) — поле `notifications_`.

### RepairOrder

**Назначение:** Заказ ремонта с последовательными разрешёнными переходами состояния.

Файлы: [`include/orders/RepairOrder.h`](include/orders/RepairOrder.h), [`src/orders/RepairOrder.cpp`](src/orders/RepairOrder.cpp).

**Конструктор:** `explicit RepairOrder(IntakeReceipt receipt)`.

Копирование объекта запрещено: он управляет состоянием заказа или резервом ресурсов.

**Поля (14):**

- `IntakeReceipt receipt_` — Квитанция приёма.
- `Device device_` — Текущее состояние устройства.
- `std::optional<DiagnosticReport> diagnosis_` — Диагностика.
- `std::optional<RepairPlan> plan_` — План ремонта.
- `std::optional<Estimate> estimate_` — Смета.
- `std::optional<ServiceAgreement> agreement_` — Договор.
- `std::vector<std::shared_ptr<StockReservation>> parts_` — Резервы деталей.
- `std::shared_ptr<RepairJob> job_` — Исполняемая работа.
- `std::optional<InspectionReport> inspection_` — Контроль качества.
- `std::optional<Invoice> invoice_` — Счёт.
- `std::vector<PaymentReceipt> payments_` — Чеки оплаты.
- `std::optional<DeliveryReceipt> delivery_` — Акт выдачи.
- `State state_` — Стадия заказа.
- `int lastDay_` — День последнего изменения.

**Содержательные методы (13):**

- `void recordDiagnosis(const DiagnosticReport& diagnosis, int day)` — Принимает завершённую диагностику своего устройства.
- `void prepareQuote(RepairPlan plan, PricingService& pricing, const std::vector<std::shared_ptr<StockReservation>>& parts, int day)` — Формирует смету согласованного плана и резервирует связь с деталями.
- `void approveQuote(const ServicePolicy& policy, int day)` — Фиксирует договор и согласованную цену.
- `void startRepair(RepairTeam& team, int day)` — Назначает квалифицированного мастера и начинает ремонт.
- `void performWork(int minutes, ToolKit& tools, int day)` — Регистрирует технологическую операцию ремонта.
- `void finishRepair(int day)` — Заканчивает операции и отмечает исправность.
- `bool inspect(QualityInspector& inspector, QualityChecklist checklist, int day)` — Контролирует качество и оставляет возможность повторного теста при отказе.
- `void issueInvoice(int day)` — Выставляет согласованный счёт после контроля.
- `PaymentReceipt pay(CashRegister& cash, Money amount, const std::string& method, int day)` — Принимает полную или частичную оплату заказа.
- `DeliveryReceipt deliver(WarrantyService& service, const ServicePolicy& policy, int day)` — Выдаёт исправную оплаченную технику с гарантией.
- `void cancel(int day)` — Отменяет заказ до выполнения ремонта и освобождает ресурсы.
- `std::string stateName() const` — Обозначает текущую стадию для оператора.
- `bool isOpen() const` — Проверяет открытость заказа.

**Остальные методы (не включены в число поведений):**

- `void requirePhase(State phase) const` — Проверяет необходимый этап.
- `void requireDay(int day) const` — Запрещает обратный ход времени.
- `bool sameFaults(const DiagnosticReport& report) const` — Сверяет набор дефектов.
- `const DiagnosticReport& diagnosis() const` — Возвращает диагностику.
- `const Estimate& estimate() const` — Возвращает смету.
- `const RepairJob& job() const` — Возвращает работу.
- `const Invoice& invoice() const` — Возвращает счёт.
- `const DeliveryReceipt& delivery() const` — Возвращает акт выдачи.
- `const Device& device() const noexcept` — Устройство.
- `const IntakeReceipt& receipt() const noexcept` — Квитанция.
- `State state() const noexcept` — Состояние.
- `int number() const noexcept` — Номер заказа.

**Связи:**

- [CashRegister](#cashregister) — параметр `pay()`.
- [DeliveryReceipt](#deliveryreceipt) — поле `delivery_`.
- [Device](#device) — поле `device_`.
- [DiagnosticReport](#diagnosticreport) — поле `diagnosis_`; параметр `recordDiagnosis()`; параметр `sameFaults()`.
- [Estimate](#estimate) — поле `estimate_`.
- [InspectionReport](#inspectionreport) — поле `inspection_`.
- [IntakeReceipt](#intakereceipt) — поле `receipt_`; параметр `RepairOrder()`.
- [Invoice](#invoice) — поле `invoice_`.
- [PaymentReceipt](#paymentreceipt) — поле `payments_`.
- [PricingService](#pricingservice) — параметр `prepareQuote()`.
- [QualityChecklist](#qualitychecklist) — параметр `inspect()`.
- [QualityInspector](#qualityinspector) — параметр `inspect()`.
- [RepairJob](#repairjob) — поле `job_`.
- [RepairPlan](#repairplan) — поле `plan_`; параметр `prepareQuote()`.
- [RepairTeam](#repairteam) — параметр `startRepair()`.
- [ServiceAgreement](#serviceagreement) — поле `agreement_`.
- [ServicePolicy](#servicepolicy) — параметр `approveQuote()`; параметр `deliver()`.
- [StockReservation](#stockreservation) — поле `parts_`; параметр `prepareQuote()`.
- [ToolKit](#toolkit) — параметр `performWork()`.
- [WarrantyService](#warrantyservice) — параметр `deliver()`.

### OrderBook

**Назначение:** Реестр фактических заказов ремонтной фирмы.

Файлы: [`include/orders/OrderBook.h`](include/orders/OrderBook.h), [`src/orders/OrderBook.cpp`](src/orders/OrderBook.cpp).

**Конструктор:** `OrderBook(std::string name, int capacity)`.

**Поля (3):**

- `std::vector<std::shared_ptr<RepairOrder>> orders_` — Зарегистрированные заказы.
- `int capacity_` — Максимальное количество заказов.
- `std::string name_` — Название реестра.

**Содержательные методы (6):**

- `bool containsOpenDevice(const Device& device) const` — Предотвращает дублирование открытого ремонта устройства.
- `std::shared_ptr<RepairOrder> registerOrder(const IntakeReceipt& receipt)` — Регистрирует квитанцию как уникальный заказ.
- `std::shared_ptr<RepairOrder> find(int number) const` — Находит реальный объект заказа по номеру для оператора.
- `int receivedOn(int day) const` — Считает принятые заказы за день.
- `int deliveredOn(int day) const` — Считает выданные ремонты за день.
- `int openCount() const` — Определяет незакрытые заказы.

**Остальные методы (не включены в число поведений):**

- `const std::vector<std::shared_ptr<RepairOrder>>& orders() const noexcept` — Заказы.

**Связи:**

- [Device](#device) — параметр `containsOpenDevice()`.
- [IntakeReceipt](#intakereceipt) — параметр `registerOrder()`.
- [RepairOrder](#repairorder) — поле `orders_`.

### DailyReport

**Назначение:** Дневной отчёт о движении заказов и денежных средств.

Файлы: [`include/orders/DailyReport.h`](include/orders/DailyReport.h), [`src/orders/DailyReport.cpp`](src/orders/DailyReport.cpp).

**Конструктор:** `DailyReport(int day, int received, int delivered, Money revenue, Money expenses, int notifications)`.

**Поля (6):**

- `int day_` — День отчёта.
- `int received_` — Число принятых.
- `int delivered_` — Число выданных.
- `Money revenue_` — Выручка.
- `Money expenses_` — Расходы.
- `int notifications_` — Уведомления.

**Содержательные методы (2):**

- `Money netCashFlow() const` — Вычисляет разницу поступлений и расходов.
- `std::string summary() const` — Формирует управленческий отчёт.

**Связи:**

Нет выходящих связей через другие предметные классы в полях или параметрах.

### RepairFirm

**Назначение:** Ремонтная фирма, объединяющая подразделения и журналы.

Файлы: [`include/orders/RepairFirm.h`](include/orders/RepairFirm.h), [`src/orders/RepairFirm.cpp`](src/orders/RepairFirm.cpp).

**Конструктор:** `RepairFirm(std::string name, ServicePolicy policy, ReceptionDesk reception, RepairTeam team, Warehouse warehouse, ToolKit tools, QualityInspector inspector, ExpenseLedger expenses, OrderBook orders)`.

**Поля (13):**

- `std::string name_` — Название фирмы.
- `ServicePolicy policy_` — Политика обслуживания.
- `ReceptionDesk reception_` — Приёмная.
- `RepairTeam team_` — Бригада.
- `Warehouse warehouse_` — Склад.
- `PricingService pricing_` — Расчёт цен.
- `ToolKit tools_` — Инструменты.
- `QualityInspector inspector_` — Контролёр.
- `CashRegister cash_` — Касса.
- `WarrantyService warranties_` — Гарантийный отдел.
- `ExpenseLedger expenses_` — Расходы.
- `OrderBook orders_` — Реестр заказов.
- `NotificationCenter notifications_` — Журнал уведомлений.

**Содержательные методы (6):**

- `std::shared_ptr<RepairOrder> acceptOrder(IntakeRequest request, IntakeChecklist checklist)` — Принимает устройство в реестр и уведомляет клиента.
- `void notify(const RepairOrder& order)` — Передаёт клиенту актуальное состояние заказа в журнал.
- `void advanceDay()` — Переводит фирму на следующий рабочий день.
- `DailyReport report(int day) const` — Собирает дневные данные подразделений.
- `void recordExpense(Expense expense)` — Согласует и учитывает расход текущего дня.
- `void receivePurchase(PurchaseOrder& purchase, int quantity)` — Принимает поставку в складской учёт.

**Остальные методы (не включены в число поведений):**

- `int day() const noexcept` — Текущий день.
- `ReceptionDesk& reception() noexcept` — Приёмная.
- `RepairTeam& team() noexcept` — Бригада.
- `Warehouse& warehouse() noexcept` — Склад.
- `PricingService& pricing() noexcept` — Тарифы.
- `ToolKit& tools() noexcept` — Инструменты.
- `QualityInspector& inspector() noexcept` — Контролёр.
- `CashRegister& cash() noexcept` — Касса.
- `WarrantyService& warranties() noexcept` — Гарантийный отдел.
- `OrderBook& orders() noexcept` — Реестр заказов.
- `NotificationCenter& notifications() noexcept` — Уведомления.
- `const ServicePolicy& policy() const noexcept` — Политика.
- `const std::string& name() const noexcept` — Название фирмы.

**Связи:**

- [CashRegister](#cashregister) — поле `cash_`.
- [Expense](#expense) — параметр `recordExpense()`.
- [ExpenseLedger](#expenseledger) — поле `expenses_`; параметр `RepairFirm()`.
- [IntakeChecklist](#intakechecklist) — параметр `acceptOrder()`.
- [IntakeRequest](#intakerequest) — параметр `acceptOrder()`.
- [NotificationCenter](#notificationcenter) — поле `notifications_`.
- [OrderBook](#orderbook) — поле `orders_`; параметр `RepairFirm()`.
- [PricingService](#pricingservice) — поле `pricing_`.
- [PurchaseOrder](#purchaseorder) — параметр `receivePurchase()`.
- [QualityInspector](#qualityinspector) — поле `inspector_`; параметр `RepairFirm()`.
- [ReceptionDesk](#receptiondesk) — поле `reception_`; параметр `RepairFirm()`.
- [RepairOrder](#repairorder) — параметр `notify()`.
- [RepairTeam](#repairteam) — поле `team_`; параметр `RepairFirm()`.
- [ServicePolicy](#servicepolicy) — поле `policy_`; параметр `RepairFirm()`.
- [ToolKit](#toolkit) — поле `tools_`; параметр `RepairFirm()`.
- [Warehouse](#warehouse) — поле `warehouse_`; параметр `RepairFirm()`.
- [WarrantyService](#warrantyservice) — поле `warranties_`.

## Исключения

Все собственные исключения находятся в каталоге [include/exceptions](include/exceptions). Базовый `RepairException` наследуется от `std::runtime_error`; все специализированные перегруппированы под общим базовым типом, который перехватывает меню. Это позволяет обрабатывать предметные ошибки, не завершать приложение и выбирать другую операцию. Исключения не входят в 55 предметных классов.

| Исключение | Когда возникает | Пример |
|---|---|---|
| [InvalidDataException](include/exceptions/InvalidDataException.h) | Некорректные данные, диапазон, дубликат, переполнение | [requireRange](src/DomainRules.cpp) |
| [InvalidStateException](include/exceptions/InvalidStateException.h) | Действие не разрешено на текущей стадии | [requirePhase](src/orders/RepairOrder.cpp) |
| [ContactUnavailableException](include/exceptions/ContactUnavailableException.h) | Невозможно связаться с клиентом | [accept](src/intake/IntakeRequest.cpp) |
| [ScheduleConflictException](include/exceptions/ScheduleConflictException.h) | Запись в прошлом или пересечение времени | [schedule](src/intake/ReceptionDesk.cpp) |
| [CapacityExceededException](include/exceptions/CapacityExceededException.h) | Превышен лимит приёма, бюджета или времени | [accept](src/intake/ReceptionDesk.cpp) |
| [DiagnosisIncompleteException](include/exceptions/DiagnosisIncompleteException.h) | Диагностика не завершена или нет измерения | [finalize](src/diagnosis/DiagnosticReport.cpp) |
| [UnrepairableDeviceException](include/exceptions/UnrepairableDeviceException.h) | Неустранимая неисправность | [конструктор](src/work/RepairPlan.cpp) |
| [TechnicianUnavailableException](include/exceptions/TechnicianUnavailableException.h) | Нет свободного мастера нужной квалификации | [select](src/staff/RepairTeam.cpp) |
| [InsufficientStockException](include/exceptions/InsufficientStockException.h) | Недостаточно свободных деталей | [reserve](src/stock/Warehouse.cpp) |
| [IncompatiblePartException](include/exceptions/IncompatiblePartException.h) | Запчасть или резерв несовместимы с устройством | [reserve](src/stock/Warehouse.cpp) |
| [ToolUnavailableException](include/exceptions/ToolUnavailableException.h) | Нет исправного подходящего инструмента | [useFor](src/stock/ToolKit.cpp) |
| [PaymentException](include/exceptions/PaymentException.h) | Неверная оплата или возврат | [accept](src/finance/Invoice.cpp) |
| [QualityCheckException](include/exceptions/QualityCheckException.h) | Неполный контроль или нарушение правил выдачи | [finalize](src/quality/QualityChecklist.cpp) |
| [WarrantyException](include/exceptions/WarrantyException.h) | Обращение вне срока или по другому дефекту | [submit](src/quality/WarrantyClaim.cpp) |

Базовый класс: [RepairException.h](include/exceptions/RepairException.h).
