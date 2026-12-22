#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>
#include <string>

constexpr int PORT = 8080;
constexpr int BUFFER_SIZE = 1024;

int main() {
    // 1. Utworzenie gniazda TCP (AF_INET = IPv4, SOCK_STREAM = TCP)
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        std::perror("socket");
        return 1;
    }

    // Pozwala szybko ponownie użyć portu po restarcie serwera
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // 2. Przypisanie adresu IP i portu (bind)
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY; // nasłuch na wszystkich interfejsach
    addr.sin_port = htons(PORT);        // konwersja portu do network byte order

    if (bind(server_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::perror("bind");
        close(server_fd);
        return 1;
    }

    // 3. Przejście w tryb nasłuchiwania (listen)
    if (listen(server_fd, 5) < 0) {
        std::perror("listen");
        close(server_fd);
        return 1;
    }

    std::cout << "Serwer Echo TCP nasluchuje na porcie " << PORT << "...\n";

    // 4. Akceptowanie połączenia (blokuje do czasu podłączenia klienta)
    int client_fd = accept(server_fd, nullptr, nullptr);
    if (client_fd < 0) {
        std::perror("accept");
        close(server_fd);
        return 1;
    }

    std::cout << "Klient polaczony.\n";

    // 5. Pętla odbierania i odsyłania (echo)
    char buffer[BUFFER_SIZE];
    while (true) {
        ssize_t bytes_read = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
        if (bytes_read <= 0) {
            break; // 0 = klient zamknął połączenie, <0 = błąd
        }

        buffer[bytes_read] = '\0';
        std::cout << "Odebrano: " << buffer;

        // Odsyłamy dokładnie to, co przyszło
        ssize_t total_sent = 0;
        while (total_sent < bytes_read) {
            ssize_t sent = send(client_fd, buffer + total_sent, bytes_read - total_sent, 0);
            if (sent <= 0) {
                std::perror("send");
                break;
            }
            total_sent += sent;
        }
    }

    // 6. Sprzątanie
    close(client_fd);
    close(server_fd);
    std::cout << "Polaczenie zakonczone.\n";
    return 0;
}