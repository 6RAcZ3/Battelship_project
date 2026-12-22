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
        int hp = 0;
        int row = -1;
        int col = -1;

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
            std::cout << "    A   B   C   D   E   F   G   H  " << std::endl;
            std::cout << "  +---+---+---+---+---+---+---+---+" << std::endl;

            for (size_t i = 0; i < 8; i++){
                std::cout << static_cast<char>('1' + i) << " | ";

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

        bool check_board_placment(char pos, int ship_size){

            
            if (pos == 'H'){

                if (col + ship_size > 8) return false;

                for (size_t i = 0; i < 3; i++){
                    
                    if ((row -1 + i > -1) && (row -1 + i < 9)){

                        for (size_t j = 0; i < ship_size + 2; j++){

                            if ((row -1 + j > -1) && (row -1 + j < 9) ){
                                if(grid[row -1 + i][col -1 + j] != ' ') return false;
                            }
                        }    
                    }
                }
                
            }else if (pos == 'V'){
                
                if (row + ship_size > 8) return false;

                for (size_t i = 0; i < 3; i++){
                    
                    if ((row -1 + i > -1) && (row -1 + i < 9)){

                        for (size_t j = 0; i < ship_size+2; j++){

                            if ((col -1 + j > -1) && (col -1 + j < 9)){
                                if(grid[row -1 + j][col -1 + i] != ' ') return false;
                            }
                        }    
                    }
                }
            }else {
                return false;
            }
            
            return true;
        }

        void place_ship(){
            while (1)
            {

                board_write();

                if (hp < 16){
                    
                    std::cout << "Enter location of your ship (oredr: 1x4-size, 2x3-size, 3x2-size) \n";
                    get_cordinate('p');
                    char position = get_postion();

                    int ship_size = 0;

                    if (hp < 4){
                        ship_size = 4;
                        hp += 4;
                    }
                    else if (hp < 10){
                        ship_size = 3;
                        hp += 3;
                    }
                    else{
                        ship_size = 2;
                        hp += 2;
                    }

                    if (check_board_placment(position, ship_size)){
                        if (position == 'H'){
                            for (size_t i = 0; i < ship_size; i++){
                                grid[row][col + i] = 'O';
                            }
                        }
                        else if(position == 'V'){
                            for (size_t i = 0; i < ship_size; i++){
                                grid[row+i][col] = 'O';
                            }
                        }
                    }
                    else{
                        std::cout << "Ships can't touch. \n";
                        ship_size -= ship_size;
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
                if (grid[col][row] == 'O'){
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

                if ((row >= 0 && row <= 7) && (col >= 0 && col <= 7))
                {
                    if (option == 'p')
                    {
                        if (grid[row][col] == ' ')
                        {
                            break;
                        }
                        
                    }
                    else if (option == 's')
                    {
                        if (grid[row][col] == ' ' || grid[row][col] == 'O')
                        {
                            break;
                        }
                    }
                    
                    
                }

                std::cout << "\n Wrong data pleas try again. \n";
            }
        }

        char get_postion(){
            
            char pos[2] = "x";

            while (1)
            {
                std::cout << "Enter position vertical/horizontal [V/H]: " ;
                std::cin >> pos;

                pos[0] = toupper(pos[0]);

                if (pos[0] == 'V' || pos[0]== 'H')
                {
                    return pos[0];
                }
                

                std::cout << "\n Wrong data pleas try again. \n";
            }
        }
};

