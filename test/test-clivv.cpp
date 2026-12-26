#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>
#include <string>
#include "../include/board.hpp"



int main(int argc, char* argv[]) {

    std::string line;
    char buffer[BUFFER_SIZE];
    while (std::getline(std::cin, line))
    {
        line += '\n';
        send(sock_fd, line.data(), line.size(), 0);    

        ssize_t n = recv(sock_fd, buffer, sizeof(buffer) - 1, 0);
        if (n <=0) break;
        buffer[n] = '\0';
        std::cout << "Echo: " << buffer;
    }
    
    close(sock_fd);
    return 0;
}