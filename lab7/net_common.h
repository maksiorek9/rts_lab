#pragma once

#include <string>
#include <cstddef>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
using socket_t = SOCKET;
using address_length_t = int;
const socket_t bad_socket = INVALID_SOCKET;
inline bool start_sockets()
{
    WSADATA data;
    return WSAStartup(MAKEWORD(2, 2), &data) == 0;
}
inline void stop_sockets() { WSACleanup(); }
inline void close_socket(socket_t s) { closesocket(s); }
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
using socket_t = int;
using address_length_t = socklen_t;
const socket_t bad_socket = -1;
inline bool start_sockets() { return true; }
inline void stop_sockets() {}
inline void close_socket(socket_t s) { close(s); }
#endif

inline unsigned long make_hash(const std::string& text)
{
    unsigned long value = 0;
    for (unsigned char ch : text)
    {
        value = value * 31 + ch;
    }
    return value;
}

inline bool send_line(socket_t s, const std::string& text)
{
    std::string data = text + "\n";
    std::size_t sent = 0;
    while (sent < data.size())
    {
        int result = send(s, data.c_str() + sent, static_cast<int>(data.size() - sent), 0);
        if (result <= 0)
        {
            return false;
        }
        sent += static_cast<std::size_t>(result);
    }
    return true;
}

inline bool receive_line(socket_t s, std::string& text)
{
    text.clear();
    char ch;
    while (true)
    {
        int result = recv(s, &ch, 1, 0);
        if (result <= 0)
        {
            return false;
        }
        if (ch == '\n')
        {
            return true;
        }
        if (ch != '\r')
        {
            text += ch;
        }
        if (text.size() > 4096)
        {
            return false;
        }
    }
}
