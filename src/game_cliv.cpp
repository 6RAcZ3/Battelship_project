#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include "../include/board.hpp"
#include "../include/game_con.hpp"

void menu();

int main(int argc, char* argv[]){

    int timeout = 0;

    std::srand(static_cast<unsigned int>(time(nullptr)));
    menu();
    if (GAME_FLAG) con_setup(argc , argv);

    while (1)
    {
        if (GAME_FLAG){

            std::cout << "Looking for oponnents...\n";
            
            if (PARTY_FLAG){
                PARTY_FLAG = false;
                board player(rand() % 1000 + 1);
                player.place_ship();
                
                while (1)
                {
                    if(END_FLAG) break;
                    player.shot();
                }
            }

            sleep(10);
            if (++timeout > 6){
                system("clear");
                std::cout << "Not founded oponetns.";
                break;
            }

            if(END_FLAG) break;
        }
    }
    

    
    return 0;
}

void menu(){

    std::string opt = "0";
    std::cout << "============================ \n";
    std::cout << "1. PLAY \n";
    std::cout << "2. INTRODUCTION \n";
    std::cout << "3. EXIT \n";
    std::cout << "============================ \n";
    std::getline(std::cin , opt);
    std::system("clear");

    if(opt == "1"){
            GAME_FLAG = 1;
            std::system("clear");
    }else if (opt == "2"){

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
        std::cout << "============================ \n";
        std::cout << "PRESS ENTER TO BACK TO THE MENU";
        std::getline(std::cin, opt);
        std::system("clear");
        menu();
    }else if (opt == "3"){
        con_close();
        return;
    }else{

        std::system("clear");
        std::cout << "Wrong option, try again. \n \n";
        menu();
    }
}