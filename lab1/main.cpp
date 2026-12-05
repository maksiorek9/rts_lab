#include <iostream>
#include <string>
#include <ctime>
#include <thread>
#include <cstdint>

unsigned long long factorial(unsigned int n)
{
    unsigned long long result = 1;
    for (unsigned int i = 1; i <= n; ++i)
    {
        result *= i;
    }
    return result;
}

unsigned long long calculate_many()
{
    const volatile unsigned int number = 10;
    unsigned long long sum = 0;

    for (unsigned int i = 0; i < 10000000; ++i)
    {
        sum += factorial(number);
    }

    return sum;
}

int main()
{
    std::string text = "01234";
    std::cout << "Пункт 1.1. Обратный порядок: ";
    for (unsigned int i = static_cast<unsigned int>(text.size()); i > 0; --i)
    {
        std::cout << text[i - 1];
    }
    std::cout << "\n";
    std::cout << "В исходном цикле i >= 0 для unsigned всегда истинно.\n\n";

    std::cout << "Пункт 1.2. 10! вычисляется 10 000 000 раз.\n";
    clock_t start = clock();
    unsigned long long sum = calculate_many();
    clock_t end = clock();
    double seconds = static_cast<double>(end - start) / CLOCKS_PER_SEC;
    std::cout << "Сумма результатов: " << sum << "\n";
    std::cout << "Время: " << seconds << " сек.\n\n";

    std::cout << "Пункт 1.3. Два последовательных вычисления.\n";
    start = clock();
    unsigned long long first = calculate_many();
    unsigned long long second = calculate_many();
    end = clock();
    double sequential_time = static_cast<double>(end - start) / CLOCKS_PER_SEC;
    std::cout << "Контрольная сумма: " << first + second << "\n";
    std::cout << "Время: " << sequential_time << " сек.\n\n";

    std::cout << "Два потока.\n";
    unsigned long long result1 = 0;
    unsigned long long result2 = 0;
    start = clock();
    std::thread thread1([&]() { result1 = calculate_many(); });
    std::thread thread2([&]() { result2 = calculate_many(); });
    thread1.join();
    thread2.join();
    end = clock();
    double parallel_time = static_cast<double>(end - start) / CLOCKS_PER_SEC;
    std::cout << "Контрольная сумма: " << result1 + result2 << "\n";
    std::cout << "Время: " << parallel_time << " сек.\n";

    return 0;
}
