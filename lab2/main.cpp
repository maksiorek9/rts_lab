#include <iostream>
#include <thread>
#include <mutex>
#include <string>
#include <chrono>
#include <iomanip>

std::mutex m;

void Func(std::string name, bool use_mutex)
{
    long double i = 0;
    auto start = std::chrono::steady_clock::now();

    while (std::chrono::steady_clock::now() - start < std::chrono::seconds(1))
    {
        i += 1e-9L;
    }

    if (use_mutex)
    {
        m.lock();
        std::cout << name << ": " << std::setprecision(12) << i << std::endl;
        m.unlock();
    }
    else
    {
        std::cout << name << ": " << std::setprecision(12) << i << std::endl;
    }
}

int main(int argc, char* argv[])
{
    bool use_mutex = true;
    if (argc > 1 && std::string(argv[1]) == "--no-mutex")
    {
        use_mutex = false;
    }

    std::cout << "Три потока работают по одной секунде.\n";
    std::cout << "Мьютекс: " << (use_mutex ? "включен" : "выключен") << "\n";

    std::thread thread1(Func, "t1", use_mutex);
    std::thread thread2(Func, "t2", use_mutex);
    std::thread thread3(Func, "t3", use_mutex);

    thread1.join();
    thread2.join();
    thread3.join();

    return 0;
}
