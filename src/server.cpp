#include "server.h"
#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <cstring>

Server::Server(int port) : port(port), server_fd(-1) {

}

void Server::start() {
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        perror("socket failed"); exit(EXIT_FAILURE);
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(server_fd, (sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind failed"); exit(EXIT_FAILURE);
    }

    if(listen(server_fd, 10) < 0) {
        perror("Listen"); exit(EXIT_FAILURE);
    }

    std::cout << "Server listening on port " << port << std::endl;

    while(true) {
        int client_fd = accept(server_fd, nullptr, nullptr);

        if (client_fd < 0) {
            perror("accept"); continue;
        }

        handle_client(client_fd);
        close(client_fd);
    }
}

void Server::handle_client(int client_fd) {
    char buffer[1024] = {0};
    read(client_fd, buffer, 1023);
    std::cout << "Request:\n" << buffer << std::endl;

    std::string response = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: 13\r\n"
        "Connection: close\r\n"
        "\r\n"
        "Hello Week 1";

    int bytes_sent = send(client_fd, response.c_str(), response.size(), 0);
    if(bytes_sent < 0) perror("send failed");
    else std::cout << "Sent " << bytes_sent << " bytes\n"; 
}