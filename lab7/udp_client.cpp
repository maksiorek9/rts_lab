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

    socket_t client = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (client == bad_socket)
    {
        std::cerr << "Не удалось создать UDP сокет.\n";
        stop_sockets();
        return 1;
    }

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(54000);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    std::string message;
    char buffer[1024];

    while (true)
    {
        std::cout << "> ";
        if (!std::getline(std::cin, message))
        {
            break;
        }

        int sent = sendto(client, message.c_str(), static_cast<int>(message.size()), 0,
                          reinterpret_cast<sockaddr*>(&server), sizeof(server));
        if (sent < 0)
        {
            std::cerr << "Не удалось отправить сообщение.\n";
            break;
        }

        address_length_t server_size = sizeof(server);
        int received = recvfrom(client, buffer, sizeof(buffer), 0,
                                reinterpret_cast<sockaddr*>(&server), &server_size);
        if (received < 0)
        {
            std::cerr << "Не удалось получить ответ.\n";
            break;
        }

        std::cout << "Сервер: " << std::string(buffer, static_cast<std::size_t>(received)) << "\n";
        if (message == "exit")
        {
            break;
        }
    }

    close_socket(client);
    stop_sockets();
    return 0;
}
