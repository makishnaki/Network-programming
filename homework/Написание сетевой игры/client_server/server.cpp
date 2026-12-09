#include <network_common.hpp>

#include <iostream>
#include <string>
#include <cstring>

int main()
{
    Startup();

    socket_t sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET)
    {
        std::cerr << "error creating socket:" << std::strerror(errno) << std::endl;
        return 1;
    }

    std::string address = "127.0.0.1";
    short port = 12345;

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, address.c_str(), &addr.sin_addr);

    if (bind(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(sockaddr_in)) == -1)
    {
        std::cerr << "error binding socket: " << std::strerror(errno) << std::endl;
        close(sock);
        return 1;
    }

    if (listen(sock, 2) == -1)
    {
        std::cerr << "error listening socket: " << std::strerror(errno) << std::endl;
        close(sock);
        return 1;
    }

    std::cout << "server started on " << address << ":" << port << " waiting for players" << std::endl;

    socket_t player1 = accept(sock, nullptr, nullptr);
    if (player1 == INVALID_SOCKET)
    {
        std::cerr << "error accepting player 1" << std::endl;
        close(sock);
        return 1;
    }
    std::cout << "player 1 connected!" << std::endl;

    socket_t player2 = accept(sock, nullptr, nullptr);
    if (player2 == INVALID_SOCKET)
    {
        std::cerr << "error accepting player 2" << std::endl;
        close(player1);
        close(sock);
        return 1;
    }
    std::cout << "player 2 connected" << std::endl;

    char choice1 = 0;
    char choice2 = 0;

    if (recv(player1, &choice1, 1, 0) <= 0 || recv(player2, &choice2, 1, 0) <= 0)
    {
        std::cerr << "error receiving choices" << std::endl;
        close(player1);
        close(player2);
        close(sock);
        return 1;
    }

    std::string res1;
    std::string res2;

    if (choice1 == choice2)
    {
        res1 = "draw";
        res2 = "draw";
    }
    else if ((choice1 == '1' && choice2 == '2') ||
             (choice1 == '2' && choice2 == '3') ||
             (choice1 == '3' && choice2 == '1'))
    {
        res1 = "you win";
        res2 = "you lose";
    }
    else
    {
        res1 = "you lose";
        res2 = "you win";
    }

    send(player1, res1.c_str(), static_cast<netsize_t>(res1.size()), 0);
    send(player2, res2.c_str(), static_cast<netsize_t>(res2.size()), 0);

    std::cout << "game finished, results sent" << std::endl;

    close(player1);
    close(player2);
    close(sock);

    Cleanup();
    return 0;
}