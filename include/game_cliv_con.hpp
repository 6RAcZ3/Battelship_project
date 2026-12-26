#pragma once
#include "board.hpp"
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <string>

bool GAME_FLAG = false;
//bool PARTY_FLAG = false;
bool END_FLAG = false;

int sock_fd = -1;
addrinfo *res = nullptr;
constexpr int PORT = 8080;
constexpr int BUFFER_SIZE = 1024;
struct S_PACKET
{
    uint8_t hp;
    uint8_t row;
    uint8_t col;
    bool end = 0;
    char grid[8][8];
};


void cliv_setup(int argc, char* argv[]){
    addrinfo hitnts{};
    hitnts.ai_family = AF_INET;
    hitnts.ai_socktype = SOCK_STREAM;

    getaddrinfo(argv[1], "8080", &hitnts, &res);

    
    for(addrinfo *p= res; p != nullptr; p = p->ai_next){
        sock_fd =socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (sock_fd >= 0 && connect(sock_fd, p->ai_addr, p->ai_addrlen) == 0){
            break;
        }
        close(sock_fd);
        std::cout << "Connection error. \n";
        sock_fd = -1;    
    }
    freeaddrinfo(res);
}

void cliv_send(int *p_hp, int *p_row, int *p_col, char p_grid[8][8]){

    S_PACKET packet{};
    packet.hp = htonl(static_cast<uint8_t>(*p_hp));
    packet.row = htonl(static_cast<uint8_t>(*p_row));
    packet.col = htonl(static_cast<uint8_t>(*p_col));
    
    for (size_t i = 0; i < 8; i++){
        for (size_t j = 0; i < 8; j++){
            packet.grid[i][j] = p_grid[i][j];
        }
    }

    send(sock_fd, &packet, sizeof(packet), 0);
}

void cliv_close(){
    freeaddrinfo(res);
    close(sock_fd);
}

