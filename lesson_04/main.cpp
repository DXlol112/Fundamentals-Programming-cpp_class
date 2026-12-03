#include <iostream>
#include <iomanip>
#ifdef _WIN32
#include <windows.h>
#endif

void task1() {
    constexpr int size = 4;
    int scores[size]{};

    std::cout << "--- Баллы за задания ---\n";
    for (int i = 0; i < size; ++i) {
        std::cout << "Балл " << (i + 1) << ": ";
        std::cin >> scores[i];
    }

    std::cout << "Баллы: ";
    for (int i = 0; i < size; ++i) {
        std::cout << scores[i] << " ";
    }
    std::cout << '\n';

    int number = 0;
    std::cout << "Номер задания (1-4): ";
    std::cin >> number;

    if (number >= 1 && number <= size) {
        std::cout << "Балл за задание " << number << ": " << scores[number - 1] << '\n';
    } else {
        std::cout << "Ошибка: неверный номер задания.\n";
    }
}

void task2() {
    constexpr int SIZE = 6;
    int temperatures[SIZE]{};

    std::cout << "--- Температура за шесть часов ---\n";
    std::cout << "Введите 6 температур: ";
    for (int i = 0; i < SIZE; ++i) {
        std::cin >> temperatures[i];
    }

    int sum = 0;
    int positive = 0;
    int minValue = temperatures[0];
    int maxValue = temperatures[0];

    for (int i = 0; i < SIZE; ++i) {
        sum += temperatures[i];
        if (temperatures[i] < minValue) {
            minValue = temperatures[i];
        }
        if (temperatures[i] > maxValue) {
            maxValue = temperatures[i];
        } 
        if (temperatures[i] > 0) {
            ++positive;
        }
    }
    double average = static_cast<double>(sum) / SIZE;

    std::cout << "Сумма: " << sum << '\n';
    std::cout << "Минимум: " << minValue << '\n';
    std::cout << "Максимум: " << maxValue << '\n';
    std::cout << "Среднее: " << std::fixed << std::setprecision(2) << average << '\n';
    std::cout << "Положительных: " << positive << '\n';
}

void task3() {
    constexpr int SIZE = 5;
    int stock[SIZE]{};

    std::cout << "--- Остатки товара ---\n";
    std::cout << "Введите 5 остатков:\n";
    for (int i = 0; i < SIZE; ++i) {
        std::cin >> stock[i];
    }
    int target = 0;
    std::cout << "Искомое значение: ";
    std::cin >> target;

    int found = -1;
    for (int i = 0; i < SIZE; ++i) {
        if (stock[i] == target) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        std::cout << "Значение не найдено\n";
    } else {
        std::cout << "Первое совпадение: ячейка " << (found + 1) << '\n';
    }

    int numbers = 0;
    std::cout << "Номер ячейки (1-5): ";
    std::cin >> numbers;

    int newValue = 0;
    std::cout << "Новый остаток: ";
    std::cin >> newValue;

    if (numbers >= 1 && numbers <= SIZE && newValue >= 0 && newValue <= 1000) {
        stock[numbers - 1] = newValue;
    } else {
        std::cout << "Ошибка: некорректные данные.\n";
    }
    std::cout << "Массив: ";
    for (int i = 0; i < SIZE; ++i) {
        std::cout << stock[i] << " ";
    }
    std::cout << '\n';
}

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);       
    SetConsoleOutputCP(1251);
#endif

    task1();
    std::cout << '\n';
    task2();
    std::cout << '\n';
    task3();

    return 0;
}
