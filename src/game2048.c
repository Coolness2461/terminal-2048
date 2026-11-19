#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "utility.h"

int main() {
    srand(time(NULL)); 

        bool active = true;    
        char input;
        int board[4][4] = {0};

        initialize_board(board);
    
    while (active) {

        print_board(board);

        input = getch_unix();

        if (is_game_over(input, board)) {
            end_game();
        }

        movement(input, board);

        add_num(board);

        }
    return 0;
}