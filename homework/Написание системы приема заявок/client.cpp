#include <network_common.hpp>

#include <iostream>
#include <string>
#include <cstring>
#include <exception>

#pragma pack(push, 1)
struct TicketPacket
{
    char name[64];
    char description[256];
    char priority[32];
    double resolutionTime;
};
#pragma pack(pop)

int main()
{
    Startup();

    socket_t sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET)
    {
        std::cerr << "error creating socket: " << std::strerror(errno) << std::endl;
        return 1;
    }

    std::cout << "enter ip address to connect to 127.0.0.1:" << std::endl;

    std::string line;
    std::getline(std::cin, line);

    std::string address;
    short port;
    try
    {
        size_t colon = line.find(':');
        if (colon == std::string::npos)
            throw std::exception{};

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

    int rv = connect(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(sockaddr_in));
    if (rv == -1)
    {
        std::cerr << "error connecting to server: " << std::strerror(errno) << std::endl;
        close(sock);
        return 1;
    }

    std::cout << "connected" << std::endl;

    while (true)
    {
        TicketPacket packet{};

        std::cout << "name: ";
        std::getline(std::cin, line);
        if (line == ".exit" || std::cin.eof())
            break;
        std::strncpy(packet.name, line.c_str(), sizeof(packet.name) - 1);

        std::cout << "description: ";
        std::getline(std::cin, line);
        std::strncpy(packet.description, line.c_str(), sizeof(packet.description) - 1);

        std::cout << "priority: ";
        std::getline(std::cin, line);
        std::strncpy(packet.priority, line.c_str(), sizeof(packet.priority) - 1);

        std::cout << "resolution time: ";
        std::getline(std::cin, line);
        packet.resolutionTime = std::stod(line);

        send(sock, reinterpret_cast<char*>(&packet), sizeof(packet), 0);
        std::cout << "ticket sent\n" << std::endl;
    }

    close(sock);
    Cleanup();
    return 0;
}
