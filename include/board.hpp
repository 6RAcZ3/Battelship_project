#pragma once
#include <iostream>
#include <cstdlib>

class board
{
    private:
        unsigned int player_id;

    public:

        char brd[18][38];

        board(){
            player_id = 0;
            init_board(*brd);
        }

        board(int id):player_id(id){
            init_board(*brd);
        }

        void board_write(){

            std::system("clear");

            for (size_t j = 0; j < 18; j++){
                for (size_t i = 0; i < 36; i++)
                {
                    std::cout << brd[j][i];
                }
                std::cout << "\n";
            }
        }

        void init_board(char *brd){
                brd = {
                {"    1   2   3   4   5   6   7   8  "},
                {"  +---+---+---+---+---+---+---+---+"},
                {"A |   |   |   |   |   |   |   |   |"},
                {"  +---+---+---+---+---+---+---+---+"},
                {"B |   |   |   |   |   |   |   |   |"},
                {"  +---+---+---+---+---+---+---+---+"},
                {"C |   |   |   |   |   |   |   |   |"},
                {"  +---+---+---+---+---+---+---+---+"},
                {"D |   |   |   |   |   |   |   |   |"},
                {"  +---+---+---+---+---+---+---+---+"},
                {"E |   |   |   |   |   |   |   |   |"},
                {"  +---+---+---+---+---+---+---+---+"},
                {"F |   |   |   |   |   |   |   |   |"},
                {"  +---+---+---+---+---+---+---+---+"},
                {"G |   |   |   |   |   |   |   |   |"},
                {"  +---+---+---+---+---+---+---+---+"},
                {"H |   |   |   |   |   |   |   |   |"},
                {"  +---+---+---+---+---+---+---+---+"}
            };
        }

        void shot(int row,int column){
        
            row = row*4;
            column = column*2;

            brd[column][row] = 'x';
        }

        void get_cordinate(char cordinates[2]){
            int row = cordinates[0] - 64;
            int col = cordinates[1] - 48;
            std::cout << row << std::endl;
            std::cout << col << std::endl;
            shot(row,col);
        }
};

