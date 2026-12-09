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

    socket_t server = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (server == bad_socket)
    {
        std::cerr << "Не удалось создать UDP сокет.\n";
        stop_sockets();
        return 1;
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(54000);
    address.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0)
    {
        std::cerr << "Не удалось привязать порт 54000.\n";
        close_socket(server);
        stop_sockets();
        return 1;
    }

    std::cout << "UDP сервер запущен на порту 54000.\n";
    char buffer[1024];

    while (true)
    {
        sockaddr_in client{};
        address_length_t client_size = sizeof(client);
        int bytes = recvfrom(server, buffer, sizeof(buffer), 0,
                             reinterpret_cast<sockaddr*>(&client), &client_size);
        if (bytes < 0)
        {
            std::cerr << "Ошибка получения сообщения.\n";
            break;
        }

        std::string message(buffer, static_cast<std::size_t>(bytes));
        std::cout << "Получено: " << message << "\n";

        std::string answer;
        if (message == "exit")
        {
            answer = "Сервер завершает работу";
        }
        else
        {
            answer = "hash=" + std::to_string(make_hash(message));
        }

        sendto(server, answer.c_str(), static_cast<int>(answer.size()), 0,
               reinterpret_cast<sockaddr*>(&client), client_size);

        if (message == "exit")
        {
            break;
        }
    }

    close_socket(server);
    stop_sockets();
    return 0;
}
