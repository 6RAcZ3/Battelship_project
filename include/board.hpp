#pragma once
#include <iostream>
#include "game.hpp"
// x - miss
// # - shooted 
// O - ship
// $ - shooted in your ship
class board
{
    private:
        unsigned int player_id;
        unsigned int hp = 0;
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

        void place_ship(){
            while (1)
            {

                board_write();

                if (hp < 16){
                    
                    std::cout << "Enter location of your ship (oredr: 1x4-size, 2x3-size, 3x2-size \n)";
                    get_cordinate('p');
                    char position = get_postion();

                    if (check_board_placment())
                    {
                        //petla do kladzenia stakow
                    }
                    
                    
                }
                else{
                    board_write();
                    //wanna reset ship placement?
                    break;
                }

                
            }  
        }

        void shot(int id){
    
            if (id != player_id)
            {
                get_cordinate('s');
                if (grid[col][row] == '0'){
                    grid[col][row] == '#';
                }
                else{
                    grid[col][row] = 'x';
                }   
            }
        }

        void get_cordinate(char option){
            
            char cordinates[3];

            while (1)
            {
                std::cout << "Enter codrinates [ex: A1]: " ;
                std::cin >> cordinates;

                col = toupper(cordinates[0]) - 65;
                row = cordinates[1] - 49;

                if ((row >= 0 && row <= 7) || (col >= 0 && col <= 7))
                {
                    if (option = 'p')
                    {
                        if (grid[col][row] == ' ')
                        {
                            break;
                        }
                        
                    }
                    else if (option = 's')
                    {
                        if (grid[col][row] == ' ' || grid[col][row] == 'O')
                        {
                            break;
                        }
                    }
                    
                    
                }

                std::cout << "\n Wrong data pleas try again. \n";
            }
        }

        char get_postion(){
            
            char pos[2];

            while (1)
            {
                std::cout << "Enter position vertical/horizontal [V/H]: " ;
                std::cin >> pos;

                col = toupper(pos[0]);

                if (pos[0] == 'V' || pos[0]== 'H')
                {
                    return pos[0];
                }
                

                std::cout << "\n Wrong data pleas try again. \n";
            }
        }
};

