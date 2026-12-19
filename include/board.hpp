#pragma once
#include <iostream>

class board
{
    private:
        unsigned int player_id;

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

            char row = 'A';
            std::system("clear");
            std::cout << "    1   2   3   4   5   6   7   8  " << std::endl;
            std::cout << "  +---+---+---+---+---+---+---+---+" << std::endl;

            for (size_t i = 0; i < 8; i++){

                row += i;
                std::cout << row << " | ";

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

        void shot(int row,int column){
    
            grid[column][row] = 'x';
        }

        void get_cordinate(char cordinates[2]){
            int row = cordinates[0] - 64;
            int col = cordinates[1] - 48;
            shot(row,col);
        }
};

