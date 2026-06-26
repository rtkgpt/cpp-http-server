#pragma once
#include <string>

class Server {
public:
    Server(int port);
    void start();

private:
    int port;
    int server_fd;
    void handle_client(int client_fd);
};