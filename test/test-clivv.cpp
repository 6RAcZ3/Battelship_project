#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>
#include <string>
#include "../include/board.hpp"

constexpr int PORT = 8080;
constexpr int BUFFER_SIZE = 1024;

int main(int argc, char* argv[]) {
    
    addrinfo hitnts{};
    hitnts.ai_family = AF_INET;
    hitnts.ai_socktype = SOCK_STREAM;

    addrinfo *res = nullptr;
    getaddrinfo(argv[1], "8080", &hitnts, &res);

    int sock_fd = -1;
    for(addrinfo *p= res; p != nullptr; p = p->ai_next){
        sock_fd =socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (sock_fd >= 0 && connect(sock_fd, p->ai_addr, p->ai_addrlen) == 0){
            break;
        }
        close(sock_fd);
        sock_fd = -1;    
    }
    freeaddrinfo(res);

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