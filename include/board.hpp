#pragma once
#include <iostream>

// x - miss
// # - shooted 
// O - ship
// $ - shooted in your ship
class board
{
    private:
        unsigned int player_id;
        unsigned int hp = 16;
        unsigned int row;
        unsigned int col;

    public:

        char grid[8][8];

        board(){
            player_id = 0;
            init_board();
        }

        board(int id):player_id(id){
            init_board();
        }

        void board_write(){

            std::system("clear");
            std::cout << "    1   2   3   4   5   6   7   8  " << std::endl;
            std::cout << "  +---+---+---+---+---+---+---+---+" << std::endl;

            for (size_t i = 0; i < 8; i++){
                std::cout << static_cast<char>('A' + i) << " | ";

                for (size_t j = 0; j < 8; j++)
                {
                    std::cout << grid[i][j] << " | ";
                    
                }
                std::cout << "\n  +---+---+---+---+---+---+---+---+" << std::endl;
            }
        }

        void init_board(){
            for (size_t i = 0; i < 8; i++){
             for (size_t j = 0; j < 8; j++){
                grid[i][j] = ' ';
             }
                
            }
        }

        void shot(){
    
            grid[col][row] = 'O';
        }

        void get_cordinate(){
            
            char cordinates[3];

            while (1)
            {
                std::cout << "Enter codrinates [ex: A1]: " ;
                std::cin >> cordinates;

                col = toupper(cordinates[0]) - 65;
                row = cordinates[1] - 49;

                if ((row >= 0 && row <= 7) || (col <= 0 && col <= 7))
                {
                    break;
                }

                std::cout << "\n Wrong data pleas try again. \n";
            }
        }
};

