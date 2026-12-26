#pragma once
#include "board.hpp"
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <string>

bool GAME_FLAG = false;
bool END_FLAG = false;
constexpr int PORT = 8080;
constexpr int BUFFER_SIZE = 1024;
int client_fd = -1;
int server_fd = -1;

void svr_setup()
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    bind(server_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
    listen(server_fd, 5);

    client_fd = accept(server_fd, nullptr, nullptr);
}

void svr_close()
{
    close(client_fd);
    close(server_fd);

}