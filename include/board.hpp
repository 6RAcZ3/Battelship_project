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

                for (int i = -1; i < 2; i++){
                    
                    if ((row + i > -1) && (row + i < 8)){

                        for (int j = -1; j < ship_size + 1; j++){

                            if ((col + j > -1) && (col + j < 8) ){
                                if(grid[row + i][col + j] != ' ') return false;
                            }
                        }    
                    }
                }
                
            }else if (pos == 'V'){
                
                if (row + ship_size > 8) return false;

                for (int i = -1; i < ship_size + 1; i++){
                    
                    if ((row + i > -1) && (row + i < 8)){

                        for (int j = -1; j < 2; j++){

                            if ((col + j > -1) && (col + j < 8)){
                                if(grid[row + i][col + j] != ' ') return false;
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
                    std::cout << "Remeber ships can't touch. \n";
                    get_cordinate('p');
                    char position = get_postion();

                    int ship_size = 0;

                    if (hp < 4){
                        ship_size = 4;
                    }
                    else if (hp < 10){
                        ship_size = 3;
                    }
                    else{
                        ship_size = 2;
                    }

                    if (check_board_placment(position, ship_size)){
                        if (position == 'H'){
                            for (int i = 0; i < ship_size; i++){
                                grid[row][col + i] = 'O';
                            }
                        }
                        else if(position == 'V'){
                            for (int i = 0; i < ship_size; i++){
                                grid[row + i][col] = 'O';
                            }
                        }
                        hp += ship_size;
                    }
                    else{
                        std::cout << "Ships can't touch. \n";
                    }
                }
                else{
                    board_write();
                    //wanna reset ship placement?
                    break;
                }

                
            }  
        }


        void shot(){
            board_write();
            get_cordinate('s');
            if (grid[row][col] == ' ' || grid[row][col] == 'O'){
                
                con_send(&hp, &row, &col, grid);
            }else{

                std::cout << "Wrong point. \n";
                shot();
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

