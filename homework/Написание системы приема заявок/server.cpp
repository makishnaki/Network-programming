#include <network_common.hpp>

#include <iostream>
#include <fstream>
#include <cstring>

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

    std::string address = "127.0.0.1";
    short port = 12345;

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, address.c_str(), &addr.sin_addr);

    int rv = bind(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(sockaddr_in));
    if (rv == -1)
    {
        std::cerr << "error binding socket: " << std::strerror(errno) << std::endl;
        close(sock);
        return 1;
    }

    rv = listen(sock, 1);
    if (rv == -1)
    {
        std::cerr << "error listening socket: " << std::strerror(errno) << std::endl;
        close(sock);
        return 1;
    }

    std::cout << "started listening connections on " << address << ":" << port << std::endl;

    socket_t client = accept(sock, nullptr, nullptr);
    if (client == INVALID_SOCKET)
    {
        std::cerr << "error accepting client: " << std::strerror(errno) << std::endl;
        close(sock);
        return 1;
    }

    std::ofstream file("tickets.txt", std::ios::app);

    TicketPacket packet{};
    while (true)
    {
        ssize_t bytes = recv(client, reinterpret_cast<char*>(&packet), sizeof(packet), 0);
        if (bytes <= 0)
            break;

        std::cout << "New Ticket\n"
                  << "name: " << packet.name << "\n"
                  << "description: " << packet.description << "\n"
                  << "priority: " << packet.priority << "\n"
                  << "time: " << packet.resolutionTime << std::endl;

        if (file.is_open())
        {
            file << "New Ticket\n"
                 << "name: " << packet.name << "\n"
                 << "description: " << packet.description << "\n"
                 << "priority: " << packet.priority << "\n"
                 << "time: " << packet.resolutionTime << " h\n";
            file.flush();
        }
    }

    file.close();
    close(client);
    close(sock);

    Cleanup();
    return 0;
}
