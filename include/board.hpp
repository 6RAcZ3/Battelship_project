#pragma once
#include <iostream>

class board
{
private:
    unsigned int player_id;
public:
    char brd[18][38];

    board(){
        player_id = 0;
        char brd[18][38] = {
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

    board(int id):player_id(id){}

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

    void shot(int row,int column){
    
        row = row*4;
        column = column*2;

        brd[column][row] = 'x';
    }

    void get_cordinate(char cordinates[2]){
        
        int row = cordinates[0];
        int col = cordinates[1];
        
        std::cout << row;
        std::cout << col;
    }
};

