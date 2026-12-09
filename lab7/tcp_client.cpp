#include "net_common.h"
#include <iostream>
#include <string>

int main()
{
    if (!start_sockets())
    {
        std::cerr << "Не удалось запустить сокеты.\n";
        return 1;
    }

    socket_t client = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (client == bad_socket)
    {
        std::cerr << "Не удалось создать TCP сокет.\n";
        stop_sockets();
        return 1;
    }

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(54000);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    if (connect(client, reinterpret_cast<sockaddr*>(&server), sizeof(server)) < 0)
    {
        std::cerr << "Не удалось подключиться к серверу.\n";
        close_socket(client);
        stop_sockets();
        return 1;
    }

    std::cout << "Подключено к TCP серверу. Введите exit для выхода.\n";
    std::string message;
    std::string answer;

    while (true)
    {
        std::cout << "> ";
        if (!std::getline(std::cin, message))
        {
            break;
        }

        if (!send_line(client, message))
        {
            std::cerr << "Ошибка отправки.\n";
            break;
        }
        if (!receive_line(client, answer))
        {
            std::cerr << "Сервер закрыл соединение.\n";
            break;
        }

        std::cout << "Сервер: " << answer << "\n";
        if (message == "exit")
        {
            break;
        }
    }

    close_socket(client);
    stop_sockets();
    return 0;
}
