#include <network_common.hpp>

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <filesystem>
#include <cstring>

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
    short port = 8080;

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

    if (listen(sock, 10) == -1)
    {
        std::cerr << "error listening socket: " << std::strerror(errno) << std::endl;
        close(sock);
        return 1;
    }

    std::cout << "server started on" << address << ":" << port << std::endl;

    while (true)
    {
        socket_t client = accept(sock, nullptr, nullptr);
        if (client == INVALID_SOCKET)
            continue;

        char buffer[4096]{};
        ssize_t bytes = recv(client, buffer, sizeof(buffer) - 1, 0);
        if (bytes > 0)
        {
            std::istringstream req(buffer);
            std::string method, uri;
            req >> method >> uri;

            if (!uri.empty() && uri[0] == '/')
                uri.erase(0, 1);

            std::filesystem::path filePath = std::filesystem::current_path() / uri;
            std::string ext = filePath.extension().string();

            std::string status = "404 not found";
            std::string body = "404 file does not exist";

            if (method == "GET" && (ext == ".txt" || ext == ".log") && std::filesystem::is_regular_file(filePath))
            {
                std::ifstream file(filePath, std::ios::binary);
                if (file.is_open())
                {
                    std::ostringstream content;
                    content << file.rdbuf();
                    status = "200 OK";
                    body = content.str();
                }
            }

            std::string response =
                "http/1.1 " + status + "\r\n"
                "content-type: text/plain; charset=utf-8\r\n"
                "content-length: " + std::to_string(body.size()) + "\r\n"
                "connection: close\r\n\r\n" + body;

            send(client, response.c_str(), static_cast<netsize_t>(response.size()), 0);
        }

        close(client);
    }

    close(sock);
    Cleanup();
    return 0;
}
