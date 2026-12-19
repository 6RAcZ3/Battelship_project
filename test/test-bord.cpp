#include <iostream>
#include <string>
#include "../include/board.hpp"
#include "../include/game.hpp"
volatile bool GAME_FLAG = 0;

void menu(){

    int opt = 0;
    std::cout << "============================ \n";
    std::cout << "1. PLAY \n";
    std::cout << "2. INTRODUCTION \n";
    std::cout << "3. EXIT \n";
    std::cout << "============================ \n";
    std::cin >> opt;
    std::system("clear");

    switch (opt)
    {
        case 1:{

            GAME_FLAG = 1;
            break;
        }
        case 2:{

            std::cout << "Game has basic rulse of battelship paper game \n";
            std::cout << "============================ \n";
            std::cout << "symbols meaning: \n";
            std::cout << "x - missed shot \n";
            std::cout << "# - enemy shoted ship \n";
            std::cout << "O - ship \n";
            std::cout << "$ - enemy shoted in your ship \n";
            std::cout << "* - your shoted ship \n";
            std::cout << "============================ \n";
            std::cout << "You have: \n";
            std::cout << "1 x 4-size ship \n";
            std::cout << "2 x 3-size ships \n";
            std::cout << "3 x 2-size ships \n";
            std::cout << "3 x 1-size ships \n";
            std::cout << "============================ \n";
            std::cout << "PRESS ENTER TO BACK TO THE MENU";
            std::cin >> opt;
            std::system("clear");
            break;
        }
        case 3:
            return;
            break;
        default:
            std::system("clear");
            std::cout << "Wrong option, try again. \n \n";
            break;
    }
    
    
}

int main(){

    board b1(1);

    while (1)
    {
        if (GAME_FLAG){
            b1.get_cordinate();
            b1.shot();
            b1.board_write();
        }
        else{
            menu();
        }
        
    }
    
    
    
    return 0;
}