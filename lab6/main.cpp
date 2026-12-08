#include <iostream>
#include <coroutine>
#include <thread>
#include <chrono>
#include <string>

struct SimpleCoroutine
{
    struct promise_type;
    using handle_type = std::coroutine_handle<promise_type>;

    handle_type handle;

    explicit SimpleCoroutine(handle_type h) : handle(h) {}
    ~SimpleCoroutine()
    {
        if (handle)
        {
            handle.destroy();
        }
    }

    void resume()
    {
        handle.resume();
    }

    struct promise_type
    {
        SimpleCoroutine get_return_object();
        std::suspend_always initial_suspend() { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        void return_void() {}
        void unhandled_exception() {}
    };
};

SimpleCoroutine SimpleCoroutine::promise_type::get_return_object()
{
    return SimpleCoroutine(handle_type::from_promise(*this));
}

SimpleCoroutine show_number()
{
    std::cout << "Моё число: 37" << std::endl;
    co_return;
}

struct ProgressTask
{
    struct promise_type;
    using handle_type = std::coroutine_handle<promise_type>;

    handle_type handle;

    explicit ProgressTask(handle_type h) : handle(h) {}
    ~ProgressTask()
    {
        if (handle)
        {
            handle.destroy();
        }
    }

    void resume() { handle.resume(); }
    bool done() const { return handle.done(); }
    int get_value() const { return handle.promise().current_value; }

    struct promise_type
    {
        int current_value = 0;

        ProgressTask get_return_object();
        std::suspend_always initial_suspend() { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        void return_void() {}
        void unhandled_exception() {}

        std::suspend_always yield_value(int value)
        {
            current_value = value;
            return {};
        }
    };
};

ProgressTask ProgressTask::promise_type::get_return_object()
{
    return ProgressTask(handle_type::from_promise(*this));
}

ProgressTask long_computation(int steps)
{
    for (int i = 1; i <= steps; ++i)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        co_yield i;
    }
    co_return;
}

void print_progress(int current, int total, const std::string& name)
{
    const int width = 40;
    int filled = current * width / total;

    std::string bar;
    size_t name_pos = 0;
    for (int i = 0; i < width; ++i)
    {
        if (i < filled)
        {
            unsigned char ch = static_cast<unsigned char>(name[name_pos]);
            size_t char_size = 1;
            if ((ch & 0xE0) == 0xC0) char_size = 2;
            else if ((ch & 0xF0) == 0xE0) char_size = 3;
            else if ((ch & 0xF8) == 0xF0) char_size = 4;

            bar += name.substr(name_pos, char_size);
            name_pos += char_size;
            if (name_pos >= name.size()) name_pos = 0;
        }
        else
        {
            bar += '-';
        }
    }

    int percent = current * 100 / total;
    std::cout << "\r[" << bar << "] " << percent << "%" << std::flush;
}

int main()
{
    std::cout << "Пункт 1. Пример корутины.\n";
    auto number = show_number();
    number.resume();

    std::cout << "\nПункт 2. Прогресс-бар.\n";
    const int total_steps = 40;
    const std::string student_name = "Ишков Вадим";
    auto task = long_computation(total_steps);

    while (!task.done())
    {
        task.resume();
        print_progress(task.get_value(), total_steps, student_name);
        std::this_thread::yield();
    }

    std::cout << "\nГотово.\n";
    return 0;
}
