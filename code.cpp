#include <iostream>
#include <vector>
#include <cmath>
#include <chrono>
#include <algorithm>
#include <limits>

// Функция для отображения главного меню
void show_menu() {
    std::cout << "\n=== ГЕНЕРАТОР ПРОСТЫХ ЧИСЕЛ ===\n";
    std::cout << "1. Выполнение (генерация простых чисел)\n";
    std::cout << "2. Тестирование (автотесты)\n";
    std::cout << "3. Выход\n";
    std::cout << "Выберите пункт: ";
}

// Функция для получения корректного диапазона от пользователя
bool get_valid_range(int& start, int& end) {
    std::cout << "\nВведите начало диапазона (N >= 2): ";
    std::cin >> start;
    std::cout << "Введите конец диапазона (M > N): ";
    std::cin >> end;

    if (std::cin.fail() || start < 2 || end <= start) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка! N должно быть >= 2, M > N. Повторите ввод.\n";
        return false;
    }
    return true;
}

// Наивный метод генерации простых чисел
std::vector<int> naive_prime_generator(int start, int end) {
    std::vector<int> primes;
    for (int num = start; num <= end; ++num) {
        bool is_prime = true;
        if (num < 2) is_prime = false;
        for (int i = 2; i <= sqrt(num); ++i) {
            if (num % i == 0) {
                is_prime = false;
                break;
            }
        }
        if (is_prime) {
            primes.push_back(num);
        }
    }
    return primes;
}

// Решето Эратосфена
std::vector<int> sieve_of_eratosthenes(int start, int end) {
    if (end < 2) return {};

    std::vector<bool> is_prime(end + 1, true);
    is_prime[0] = is_prime[1] = false;

    for (int p = 2; p * p <= end; ++p) {
        if (is_prime[p]) {
            for (int i = p * p; i <= end; i += p) {
                is_prime[i] = false;
            }
        }
    }

    std::vector<int> primes;
    for (int i = std::max(2, start); i <= end; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
        }
    }
    return primes;
}

// Функция выполнения (ручной режим)
void run_execution_mode() {
    int start, end;
    while (!get_valid_range(start, end)) {}

    std::cout << "\nВыберите алгоритм:\n";
    std::cout << "1. Наивный метод\n";
    std::cout << "2. Решето Эратосфена\n";
    std::cout << "Ваш выбор: ";

    int choice;
    std::cin >> choice;

    std::vector<int> primes;
    auto start_time = std::chrono::high_resolution_clock::now();

    if (choice == 1) {
        primes = naive_prime_generator(start, end);
    }
    else if (choice == 2) {
        primes = sieve_of_eratosthenes(start, end);
    }
    else {
        std::cout << "Неверный выбор алгоритма.\n";
        return;
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

    // Вывод результатов
    std::cout << "\nНайдено простых чисел: " << primes.size() << "\n";
    if (!primes.empty() && primes.size() <= 50) {
        std::cout << "Простые числа: ";
        for (int prime : primes) {
            std::cout << prime << " ";
        }
        std::cout << "\n";
    }
    else if (primes.size() > 50) {
        std::cout << "Первые 50 простых чисел: ";
        for (size_t i = 0; i < 50 && i < primes.size(); ++i) {
            std::cout << primes[i] << " ";
        }
        std::cout << "\n";
    }
    std::cout << "Время выполнения: " << duration.count() << " мс\n";
}

// Функция автоматического тестирования
void run_autotests() {
    std::cout << "\n=== ЗАПУСК АВТОТЕСТОВ ===\n";

    // Тест 1: Наивный метод, малый диапазон
    {
        auto result = naive_prime_generator(1, 10);
        std::vector<int> expected = { 2, 3, 5, 7 };
        bool passed = (result == expected);
        std::cout << "Тест 1 (Наивный, 1-10): " << (passed ? "ПРОЙДЕН" : "НЕ ПРОЙДЕН") << "\n";
    }

    // Тест 2: Решето Эратосфена, малый диапазон
    {
        auto result = sieve_of_eratosthenes(1, 30);
        std::vector<int> expected = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29 };
        bool passed = (result == expected);
        std::cout << "Тест 2 (Решето, 1-30): " << (passed ? "ПРОЙДЕН" : "НЕ ПРОЙДЕН") << "\n";
    }

    // Тест 3: Оба метода дают одинаковый результат для диапазона 100-200
    {
        auto naive_result = naive_prime_generator(100, 200);
        auto sieve_result = sieve_of_eratosthenes(100, 200);
        bool passed = (naive_result == sieve_result);
        std::cout << "Тест 3 (Сравнение методов, 100-200): " << (passed ? "ПРОЙДЕН" : "НЕ ПРОЙДЕН") << "\n";
    }

    // Тест 4: Некорректный диапазон (обработка в основной программе)
    std::cout << "Тест 4 (Некорректный ввод): Требует ручной проверки\n";

    std::cout << "=== АВТОТЕСТЫ ЗАВЕРШЕНЫ ===\n";
}

int main() {
    setlocale(LC_ALL, "Russian");

    while (true) {
        show_menu();
        int choice;
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка ввода. Пожалуйста, введите число.\n";
            continue;
        }

        switch (choice) {
        case 1:
            run_execution_mode();
            break;
        case 2:
            run_autotests();
            break;
        case 3:
            std::cout << "До свидания!\n";
            return 0;
        default:
            std::cout << "Неверный выбор. Пожалуйста, введите 1, 2 или 3.\n";
            break;
        }
    }

    return 0;
}