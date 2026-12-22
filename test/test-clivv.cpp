#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>
#include <string>

constexpr const char* SERVER_IP = "127.0.0.1";
constexpr int PORT = 8080;
constexpr int BUFFER_SIZE = 1024;

int main() {
    // 1. Utworzenie gniazda TCP
    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        std::perror("socket");
        return 1;
    }

    // 2. Adres docelowy serwera
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        std::perror("inet_pton");
        close(sock_fd);
        return 1;
    }

    // 3. Nawiązanie połączenia TCP (3-way handshake)
    if (connect(sock_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) < 0) {
        std::perror("connect");
        close(sock_fd);
        return 1;
    }

    std::cout << "Polaczono z serwerem. Wpisz tekst (Ctrl+D aby zakonczyc):\n";

    std::string line;
    char buffer[BUFFER_SIZE];
    while (std::getline(std::cin, line)) {
        line += '\n';
        send(sock_fd, line.data(), line.size(), 0);

        ssize_t bytes_read = recv(sock_fd, buffer, sizeof(buffer) - 1, 0);
        if (bytes_read <= 0) {
            break;
        }
        buffer[bytes_read] = '\0';
        std::cout << "Echo: " << buffer;
    }

    close(sock_fd);
    return 0;
}