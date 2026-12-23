#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>
#include <string>

constexpr int PORT = 8080;
constexpr int BUFFER_SIZE = 1024;

int main(){
    
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    bind(server_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
    listen(server_fd, 5);

    int client_fd = accept(server_fd, nullptr, nullptr);

    char buffer[BUFFER_SIZE];
    size_t n = 0;
    while ((n = recv(client_fd, buffer, sizeof(buffer) - 1, 0)) > 0){
        buffer[n] = '\0';
        std::cout << buffer;
        send(client_fd, buffer, n, 0);
    }
    
    close(client_fd);
    close(server_fd);

    return 0;
}