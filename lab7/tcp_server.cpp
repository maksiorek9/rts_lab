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

    socket_t listening = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listening == bad_socket)
    {
        std::cerr << "Не удалось создать TCP сокет.\n";
        stop_sockets();
        return 1;
    }

    int yes = 1;
    setsockopt(listening, SOL_SOCKET, SO_REUSEADDR,
#ifdef _WIN32
               reinterpret_cast<const char*>(&yes), sizeof(yes)
#else
               &yes, sizeof(yes)
#endif
    );

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(54000);
    address.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(listening, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0 ||
        listen(listening, 1) < 0)
    {
        std::cerr << "Не удалось запустить TCP сервер на порту 54000.\n";
        close_socket(listening);
        stop_sockets();
        return 1;
    }

    std::cout << "TCP сервер ожидает клиента на порту 54000.\n";
    sockaddr_in client_address{};
    address_length_t client_size = sizeof(client_address);
    socket_t client = accept(listening, reinterpret_cast<sockaddr*>(&client_address), &client_size);
    if (client == bad_socket)
    {
        std::cerr << "Ошибка подключения клиента.\n";
        close_socket(listening);
        stop_sockets();
        return 1;
    }

    close_socket(listening);
    std::string message;

    while (receive_line(client, message))
    {
        std::cout << "Получено: " << message << "\n";
        if (message == "exit")
        {
            send_line(client, "Сервер завершает работу");
            break;
        }

        send_line(client, "ACK hash=" + std::to_string(make_hash(message)));
    }

    close_socket(client);
    stop_sockets();
    return 0;
}
