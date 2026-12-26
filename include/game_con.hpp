#pragma once
#include "board.hpp"
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <string>

bool GAME_FLAG = false;
bool PARTY_FLAG = false;
bool END_FLAG = false;

int sock_fd = -1;
addrinfo *res = nullptr;
constexpr int PORT = 8080;
constexpr int BUFFER_SIZE = 1024;

void con_setup(int argc, char* argv[]){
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

int con_send(int *p_hp, int *p_row, int *p_col, char *p_grid[8][8]){

    send(sock_fd , p_hp , sizeof(p_hp), 0);
    send(sock_fd , p_row , sizeof(p_row), 0);
    send(sock_fd , p_col , sizeof(p_col), 0);
}

void con_close(){
    freeaddrinfo(res);
    close(sock_fd);
}

