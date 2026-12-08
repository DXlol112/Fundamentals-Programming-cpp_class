# Функциональная декомпозиция CLI-команды

## Практическая работа

Время: 30 минут реализации и 10 минут разбора. Возьмите рабочую типизированную утилиту пары 10. Если она ещё не закончена, сначала соберите выданный исходник с Command и Status. Сохраните его копию для сравнительной проверки.

### Условия

Устройство управляется через команды 0 — выход, 1 — состояние, 2 — запуск, 3 — остановка. Температура читается в начале сеанса и должна входить в диапазон от −50 до 100. Запуск допускается только при остановленном устройстве и температуре от 0 до 40 включительно. Повторный запуск и выход за диапазон дают отказ. Остановка работает также в состоянии Stopped. Неизвестные команды и отказы не увеличивают счётчик. Лимит успешных команд — 10. После успешной команды выводится сообщение, затем Running: **true** или Running: **false**.

Правила завершения приложения на этой паре: 0 — штатный выход или достижение лимита; 1 — ошибка чтения; 2 — недопустимая начальная температура. Внутри сеанса ошибка известности команды или отказ запуска позволяют продолжать ввод. Ранее при недопустимой начальной температуре программа возвращала 0; для этой ситуации вводим отдельный код 2. Консольные сообщения сохраняются.

### Этап 1 Выделение контрактов

1. Просмотрите Command, Status, Temperature, CommandCount и настройки. Сохраните все числовые значения, объявления и ограничения.
2. Объявите тип CommandError с вариантами None, AlreadyRunning, TemperatureOutsideStartRange. Для результата работы процесса создайте отдельный ExitCode с числами 0, 1 и 2.
3. Напишите функцию **isValidTemperature**, которая принимает температуру и возвращает **bool**. Используйте именованные пределы.
4. Напишите **validateCommand**, которая принимает Command, Status и Temperature. Для Start сначала проверьте, запущено ли устройство, затем температуру. Верните подходящий CommandError. Для ShowStatus и Stop проверка разрешает обработку. Exit проверяется в управляющем цикле до вызова этой функции. Контракт функции: принимается известная команда, допустимая исходная температура и корректное состояние.
5. Для **executeCommand** определите результат типа Status. Функция получает разрешённую команду и текущее состояние. Start возвращает Running, Stop возвращает Stopped, ShowStatus сохраняет состояние. В вычислении статуса не используйте **std::cin**, **std::cout** или счётчик сеанса.

### Этап 2 Разделение вывода и управления

1. Выделите функцию **printCommandError**. Она получает CommandError и при отказе выводит прежнее Start denied. Оба кода отказа можно обработать отдельно или объединить в **switch**.
2. Выделите **printCommandResult** для сообщения об успешной команде. Сохраните строки Status, Started и Stopped. Используйте функцию **printStatus** из пары 10 для отображения текущего состояния.
3. Соберите функцию **runSession**. Она получает проверенную температуру по значению, создаёт исходное состояние и счётчик внутри своей области, организует цикл ввода. При ошибке потока возвращается InputError. При неизвестном коде появляется Unknown command и выполняется **continue** до преобразования числа в Command.
4. После успешного преобразования проверьте Exit, затем вызовите **validateCommand**. В случае отказа выведите сообщение и перейдите к следующему запросу.
5. При разрешении вызовите **executeCommand**, присвойте вернувшийся статус переменной, увеличьте счётчик, отобразите результат. После выхода из цикла выведите итоговые Completed и Count.
6. В **main** оставьте чтение температуры, проверку, вызов **runSession** и преобразование его результата в **int**. Возвратите InvalidTemperature при выходе за допустимый диапазон.

### Пример работы

```text
Temperature: 20
Command 0/1/2/3: 2
Started
Running: true
Command 0/1/2/3: 2
Start denied
Command 0/1/2/3: 1
Status
Running: true
Command 0/1/2/3: 3
Stopped
Running: false
Command 0/1/2/3: 0
Completed: 3
Count: 3
```

Код завершения 0. Отказ сохранил предыдущий статус и не увеличил счётчик. Второй пример — температура 101:

```text
Temperature: 101
Invalid temperature
```

Код завершения 2, приглашения вводить команду не появляется.

### Этап 3 Проверки

Используйте отдельную сборку с тестовой **main**, в которой напрямую вызываются чистые функции. Проверьте значения и коды без ввода через консоль. После проверки верните обычную **main**.

| Проверка | Ожидаемый результат |
| --- | --- |
| validateCommand(Start, Stopped, 0) | None |
| validateCommand(Start, Stopped, 40) | None |
| validateCommand(Start, Stopped, 41) | TemperatureOutsideStartRange |
| validateCommand(Start, Stopped, -1) | TemperatureOutsideStartRange |
| validateCommand(Start, Running, 20) | AlreadyRunning |
| validateCommand(ShowStatus, Running, 80) | None |
| executeCommand(Start, Stopped) | Running |
| executeCommand(Stop, Running) | Stopped |
| executeCommand(ShowStatus, Running) | Running |
| isValidTemperature(-50), isValidTemperature(100) | true, true |
| isValidTemperature(-51), isValidTemperature(101) | false, false |

В таблице имена перечислителей сокращены для удобства чтения; в C++ используйте квалифицированные Command::Start, Status::Stopped и остальные полные имена.

Затем проверьте всю программу. Для каждого сценария используйте новый запуск.

| Ввод температуры и команд | Ожидаемое поведение | Код |
| --- | --- | --- |
| 20; 0 | Completed: 0; Count: 0 | 0 |
| 20; 2, 2, 1, 3, 0 | Один отказ; true, true, false; Completed: 3 | 0 |
| 20; 9, -1, 1, 0 | Два Unknown command; Completed: 1 | 0 |
| 40; 2, 0 | Started; Completed: 1 | 0 |
| 41; 2, 0 | Start denied; Completed: 0 | 0 |
| 0; 2, 0 | Started; Completed: 1 | 0 |
| -1; 2, 0 | Start denied; Completed: 0 | 0 |
| -50; 1, 0; или 100; 1, 0 | Status; Completed: 1 | 0 |
| -51 или 101 | Invalid temperature | 2 |
| 20; десять команд 1 | Completed: 10; Count: 10 | 0 |
| abc; либо 20; abc | Input error; итог не выводится | 1 |

## Исходник

```cpp
#include <iostream>

using Temperature = int;
using CommandCount = int;

enum class Command : int
{
    Exit = 0,
    ShowStatus = 1,
    Start = 2,
    Stop = 3
};

enum class Status { Stopped, Running };

namespace settings
{
    constexpr Temperature minTemperature{-50};
    constexpr Temperature maxTemperature{100};
    constexpr Temperature minStartTemperature{0};
    constexpr Temperature maxStartTemperature{40};
    constexpr CommandCount commandLimit{10};
}

bool canStart(Status status, Temperature temperature,
              Temperature maxTemp = settings::maxStartTemperature)
{
    return status == Status::Stopped
        && temperature >= settings::minStartTemperature
        && temperature <= maxTemp;
}

bool isKnownCommand(int code)
{
    return code == static_cast<int>(Command::Exit)
        || code == static_cast<int>(Command::ShowStatus)
        || code == static_cast<int>(Command::Start)
        || code == static_cast<int>(Command::Stop);
}

Status handleCommand(Command command, Status status)
{
    switch (command)
    {
    case Command::ShowStatus:
        std::cout << "Status\n";
        return status;
    case Command::Start:
        std::cout << "Started\n";
        return Status::Running;
    case Command::Stop:
        std::cout << "Stopped\n";
        return Status::Stopped;
    case Command::Exit:
    default:
        return status;
    }
}

namespace telemetry
{
    void printValue(int value)
    {
        std::cout << "Count: " << value << "\n";
    }

    void printValue(double value)
    {
        std::cout << "Reading: " << value << "\n";
    }

    void printSummary(int commandCount, double reading)
    {
        printValue(commandCount);
        printValue(reading);
    }
}

void printStatus(Status status)
{
    std::cout << "Running: "
              << (status == Status::Running) << "\n";
}

int main()
{
    Temperature temperature{};
    std::cout << "Temperature: ";
    if (!(std::cin >> temperature))
    {
        std::cout << "Input error\n";
        return 1;
    }
    if (temperature < settings::minTemperature
        || temperature > settings::maxTemperature)
    {
        std::cout << "Invalid temperature\n";
        return 0;
    }

    Status status{Status::Stopped};
    CommandCount completed{};
    std::cout << std::boolalpha;

    while (completed < settings::commandLimit)
    {
        int code{};
        std::cout << "Command 0/1/2/3: ";
        if (!(std::cin >> code))
        {
            std::cout << "Input error\n";
            return 1;
        }
        if (!isKnownCommand(code))
        {
            std::cout << "Unknown command\n";
            continue;
        }
        Command command{static_cast<Command>(code)};
        if (command == Command::Exit)
            break;
        if (command == Command::Start
            && !canStart(status, temperature))
        {
            std::cout << "Start denied\n";
            continue;
        }
        status = handleCommand(command, status);
        ++completed;
        printStatus(status);
    }

    std::cout << "Completed: " << completed << "\n";
    telemetry::printValue(completed);
    return 0;
}
```

### Решение

После рефакторингa

```cpp
#include <iostream>

using Temperature = int;
using CommandCount = int;

enum class Command : int{
    Exit = 0,
    ShowStatus = 1,
    Start = 2,
    Stop = 3
};

enum class Status{
    Stopped,
    Running
};

enum class CommandError{
    None,
    AlreadyRunning,
    TemperatureOutsideStartRange
};

enum class ExitCode{
    Success = 0,
    InputError = 1,
    InvalidTemperature = 2
};

namespace settings{
    constexpr Temperature minTemperature{-50};
    constexpr Temperature maxTemperature{100};
    constexpr Temperature minStartTemperature{0};
    constexpr Temperature maxStartTemperature{40};
    constexpr CommandCount commandLimit{10};
}

bool isValidTemperature(Temperature temperature){
    return temperature >= settings::minTemperature
        && temperature <= settings::maxTemperature;
}

bool isKnownCommand(int code){
    return code == static_cast<int>(Command::Exit)
        || code == static_cast<int>(Command::ShowStatus)
        || code == static_cast<int>(Command::Start)
        || code == static_cast<int>(Command::Stop);
}

CommandError validateCommand(Command command, Status status, Temperature temperature){
    if (command == Command::Start){
        if (status == Status::Running){
            return CommandError::AlreadyRunning;
        }

        if (temperature < settings::minStartTemperature
            || temperature > settings::maxStartTemperature){
            return CommandError::TemperatureOutsideStartRange;
        }
    }

    return CommandError::None;
}

Status executeCommand(Command command, Status status){
    switch (command){
        case Command::Start:
            return Status::Running;
        case Command::Stop:
            return Status::Stopped;
        case Command::ShowStatus:
        case Command::Exit:
            return status;
    }

    return status;
}

namespace telemetry{
    void printValue(int value){
        std::cout << "Count: " << value << "\n";
    }

    void printValue(double value){
        std::cout << "Reading: " << value << "\n";
    }

    void printSummary(int commandCount, double reading){
        printValue(commandCount);
        printValue(reading);
    }
}

void printStatus(Status status){
    std::cout << "Running: " << (status == Status::Running) << "\n";
}

void printCommandError(CommandError error){
    switch (error){
        case CommandError::AlreadyRunning:
        case CommandError::TemperatureOutsideStartRange:
            std::cout << "Start denied\n";
            break;
        case CommandError::None:
            break;
    }
}

void printCommandResult(Command command, Status status){
    switch (command){
        case Command::ShowStatus:
            std::cout << "Status\n";
            break;
        case Command::Start:
            std::cout << "Started\n";
            break;
        case Command::Stop:
            std::cout << "Stopped\n";
            break;
        case Command::Exit:
            return;
    }

    printStatus(status);
}

ExitCode runSession(Temperature temperature){
    Status status{Status::Stopped};
    CommandCount completed{};
    std::cout << std::boolalpha;

    while (completed < settings::commandLimit){
        int code{};
        std::cout << "Command 0/1/2/3: ";

        if (!(std::cin >> code)){
            std::cout << "Input error\n";
            return ExitCode::InputError;
        }

        if (!isKnownCommand(code)){
            std::cout << "Unknown command\n";
            continue;
        }

        const Command command{static_cast<Command>(code)};

        if (command == Command::Exit){
            break;
        }

        const CommandError error{validateCommand(command, status, temperature)};

        if (error != CommandError::None){
            printCommandError(error);
            continue;
        }

        status = executeCommand(command, status);
        ++completed;
        printCommandResult(command, status);
    }

    std::cout << "Completed: " << completed << "\n";
    telemetry::printValue(completed);
    return ExitCode::Success;
}

int main()
{
    Temperature temperature{};
    std::cout << "Temperature: ";

    if (!(std::cin >> temperature)){
        std::cout << "Input error\n";
        return static_cast<int>(ExitCode::InputError);
    }

    if (!isValidTemperature(temperature)){
        std::cout << "Invalid temperature\n";
        return static_cast<int>(ExitCode::InvalidTemperature);
    }

    return static_cast<int>(runSession(temperature));
}
```

## Результаты проверок

Проверен [typed_menu_solution.cpp](typed_menu_solution.cpp).

| Проверка или ввод | Ожидаемый результат | Код завершения | Да/нет |
| --- | --- | :---: | :---: |
| `validateCommand(Start, Stopped, 0)` | `None` | — | Да |
| `validateCommand(Start, Stopped, 40)` | `None` | — | Да |
| `validateCommand(Start, Stopped, 41)` | `TemperatureOutsideStartRange` | — | Да |
| `validateCommand(Start, Stopped, -1)` | `TemperatureOutsideStartRange` | — | Да |
| `validateCommand(Start, Running, 20)` | `AlreadyRunning` | — | Да |
| `validateCommand(Start, Running, 41)` | `AlreadyRunning` | — | Да |
| `validateCommand(ShowStatus, Running, 80)` | `None` | — | Да |
| `validateCommand(Stop, Stopped, 20)` | `None` | — | Да |
| `executeCommand(Start, Stopped)` | `Running` | — | Да |
| `executeCommand(Stop, Running)` | `Stopped` | — | Да |
| `executeCommand(Stop, Stopped)` | `Stopped` | — | Да |
| `executeCommand(ShowStatus, Running)` | `Running` | — | Да |
| `isValidTemperature(-50), isValidTemperature(100)` | `true, true` | — | Да |
| `isValidTemperature(-51), isValidTemperature(101)` | `false, false` | — | Да |
| `20 0` | `Completed: 0` и `Count: 0` | `0` | Да |
| `20 2 2 1 3 0` | Повторный запуск отклонён, итоговый счётчик равен 3 | `0` | Да |
| `20 9 -1 1 0` | Два сообщения `Unknown command`, итоговый счётчик равен 1 | `0` | Да |
| `40 2 0` | `Started`, итоговый счётчик равен 1 | `0` | Да |
| `41 2 0` | `Start denied`, итоговый счётчик равен 0 | `0` | Да |
| `0 2 0` | `Started`, итоговый счётчик равен 1 | `0` | Да |
| `-1 2 0` | `Start denied`, итоговый счётчик равен 0 | `0` | Да |
| `-50 1 0` | `Status`, итоговый счётчик равен 1 | `0` | Да |
| `100 1 0` | `Status`, итоговый счётчик равен 1 | `0` | Да |
| `-51` | `Invalid temperature`, команда не запрашивается | `2` | Да |
| `101` | `Invalid temperature`, команда не запрашивается | `2` | Да |
| `20 1 1 1 1 1 1 1 1 1 1` | `Completed: 10` и `Count: 10` | `0` | Да |
| `abc` | `Input error` при чтении температуры | `1` | Да |
| `20 abc` | `Input error` при чтении команды, итог не выводится | `1` | Да |
| `20 3 0` | `Stopped` и `Running: false`, итоговый счётчик равен 1 | `0` | Да |
