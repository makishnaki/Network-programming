#include <network_common.hpp>

#include <iostream>
#include <string>
#include <cstring>
#include <exception>

int main()
{
    Startup();

    socket_t sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET)
    {
        std::cerr << "error creating socket: " << std::strerror(errno) << std::endl;
        return 1;
    }

    std::cout << "enter IP-address to connect to 127.0.0.1:12345: " << std::endl;

    std::string line;
    std::getline(std::cin, line);

    std::string address;
    short port;
    try
    {
        size_t colon = line.find(':');
        if (colon == std::string::npos)
        {
            throw std::exception{};
        }
        address = line.substr(0, colon);
        port = static_cast<short>(std::stoi(line.substr(colon + 1)));
    }
    catch (const std::exception&)
    {
        std::cerr << "error occured, wrong ip address format" << std::endl;
        close(sock);
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, address.c_str(), &addr.sin_addr);

    if (connect(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(sockaddr_in)) == -1)
    {
        std::cerr << "error connecting to server: " << std::strerror(errno) << std::endl;
        close(sock);
        return 1;
    }

    std::cout << "connected. choose your move 1 - rock, 2 - scissors, 3 - paper:" << std::endl;

    std::string choice;
    while (true)
    {
        std::getline(std::cin, choice);
        if (choice == "1" || choice == "2" || choice == "3")
        {
            break;
        }
        std::cout << "invalid input, enter 1, 2 or 3:" << std::endl;
    }

    send(sock, choice.c_str(), 1, 0);
    std::cout << "waiting for opponent" << std::endl;

    char buffer[64]{};
    ssize_t bytes = recv(sock, buffer, static_cast<netsize_t>(sizeof(buffer) - 1), 0);
    if (bytes > 0)
    {
        std::cout << "result: " << buffer << std::endl;
    }
    else
    {
        std::cerr << "connection closed by server" << std::endl;
    }

    close(sock);

    Cleanup();
    return 0;
}
