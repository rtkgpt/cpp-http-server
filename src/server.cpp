#include "server.h"
#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <cstring>
#include <fstream>
#include <sstream>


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
    // Read the request
    char request_buffer[1024] = {0};
    read(client_fd, request_buffer, 1023);
    std::cout << "Request:\n" << request_buffer << std::endl;

    // Parse the path from the request line
    std::string request(request_buffer);
    std::string path = "/";
    size_t pos1 = request.find(" ");
    size_t pos2 = request.find(" ", pos1 + 1);
    if (pos1 != std::string::npos && pos2 != std::string::npos) {
        path = request.substr(pos1 + 1, pos2 - pos1 - 1);
    }

    // Decide which file to serve
    std::string file_path = "public/index.html";
    if (path == "/about") file_path = "public/about.html";
    else if (path == "/contact") file_path = "public/contact.html";

    // Try to open the file
    std::ifstream file(file_path);
    std::string body;
    if (file) {
        std::stringstream file_buffer;
        file_buffer << file.rdbuf();
        body = file_buffer.str();
    } else {
        // Fallback if file not found
        body = "<h1>404 Not Found</h1>";
    }

    // Build the response
    std::string response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Content-Length: " + std::to_string(body.size()) + "\r\n"
        "Connection: close\r\n"
        "\r\n" +
        body;

    // Send response
    int bytes_sent = send(client_fd, response.c_str(), response.size(), 0);
    if (bytes_sent < 0) perror("send failed");
    else std::cout << "Sent " << bytes_sent << " bytes\n";
}
