#include <stdio.h>
#include <stdlib.h>
#include <termios.h> 
#include <unistd.h>  
#include "utility.h"

int score = 0;
int *score_update = &score;
int high_score = 0;



char getch_unix() {
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt); // Gets the current terminal settings
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void print_board(int board[4][4]) {

    printf("2048 Game     Score: %d     High Score: %d\n", score, high_score);
        for (int i=0; i<4; i++) {
            for (int j=0; j<4; j++) {
                if (board[i][j] == 0) {
                    printf("%-6s", ".");
                } else {
                printf("%-6d", board[i][j]);
                }
            }
            printf("\n");
        }
        printf("\n");

    return;
}

void movement(char input, int board[4][4]) {
    
    bool moved = false;
    //Max steps before already merged number
    int max;

    if (input == 'w') {
        for (int i=1; i<4; i++) {
            max = 0;
            for (int j=0; j<4; j++) {
                int row = i;
                while (board[row-1][j] == 0 && board[row][j] != 0 && row-1 >= 0) {
                    board[row-1][j] = board[row][j];
                    board[row][j] = 0;
                    row--;
                    moved = true;
                }    
                if (board[row][j] == board[row-1][j] && board[row][j] != 0 && row-1 >= max) {
                    board[row-1][j] *= 2;
                    board[row][j] = 0;
                    moved = true;
                    max = row;
                    *score_update += board[row-1][j];
                }
            }
        }
    }

    else if (input == 'a') {
        for (int i=0; i<4; i++) {
            max = 0;
            for (int j=1; j<4; j++) {
                int col = j;
                while (board[i][col-1] == 0 && board[i][col] != 0 && col-1 >= 0) {
                    board[i][col-1] = board[i][col];
                    board[i][col] = 0;
                    col--;
                    moved = true;
                }
                if (board[i][col] == board[i][col-1] && board[i][col] != 0 && col-1 >= max) {
                    board[i][col-1] *=2;
                    board[i][col] = 0;
                    moved = true;
                    max = col;
                    *score_update += board[i][col-1];
                }
            }
        }
    }

    else if (input == 's') {
        for (int i=1; i<4; i++) {
            max = 0;
            for (int j=0; j<4; j++) {
                int row = i;
                while (board[4-row][j] == 0 && board[3-row][j] != 0 && 4-row <= 3) {
                    board[4-row][j] = board[3-row][j];
                    board[3-row][j] = 0;
                    row--;
                    moved = true;
                }    
                if (board[4-row][j] == board[3-row][j] && board[4-row][j] != 0 && 4-row >= max) {
                    board[4-row][j] *= 2;
                    board[3-row][j] = 0;
                    moved = true;
                    max = 3-row;
                    *score_update += board[4-row][j];
                }
            }
        }
    }

    else if (input == 'd') {
        for (int i=0; i<4; i++) {
            max = 0;
            for (int j=1; j<4; j++) {
                int col = j;
                while (board[i][4-col] == 0 && board[i][3-col] != 0 && 4-col <= 3) {
                    board[i][4-col] = board[i][3-col];
                    board[i][3-col] = 0;
                    col--;
                    moved = true;
                }
                if (board[i][4-col] == board[i][3-col] && board[i][4-col] != 0 && 4-col >= max) {
                    board[i][4-col] *= 2;
                    board[i][3-col] = 0;
                    moved = true;
                    max = 3-col;
                    *score_update += board[i][4-col];
                }
            }
        }
    }
    
    else if (input == 'q') {
        printf("Game Over!\n");
        exit(0);
        }

    else {
        char input = getch_unix();
        movement(input, board);
    }

    if (moved == false) {
        char input = getch_unix();
        movement(input, board);
    }
    
    return;
}

void add_num(int board[4][4]) {

    int rand1 = rand();
    int rand2 = rand();
    int rand3 = rand();

    if (rand1%10 == 0) {
        while (rand1 != 0) {
            if (board[rand2%4][rand3%4] != 0) {
                rand2 = rand();
                rand3 = rand();
             } else {
                board[rand2%4][rand3%4] = 4;
                rand1 = 0;
            }
         }
    } else {
        while (rand1 != 0) {
            if (board[rand2%4][rand3%4] != 0) {
                rand2 = rand();
                rand3 = rand();
            } else {
                board[rand2%4][rand3%4] = 2;
                rand1 = 0;
            }
        }
    }

    return;
}


void initialize_board(int board[4][4]) {
    add_num(board);
    add_num(board);

    high_score = 0;

    FILE *file = fopen("High_Score_2048.txt", "r");

    if (file!=NULL) {
        fscanf(file, "%d", &high_score);
        fclose(file);
    } 

}

bool is_game_over (char input, int board[4][4]) {

    if (input == 'q') {
        return true;
    }

    for (int i=0; i<4; i++) {
        for (int j=0; j<4; j++) {

            if (board[i][j] == 0) {
                return false;
            }
            if (i < 3 && board[i][j] == board[i+1][j]) {
                return false;
            }
            if (j < 3 && board[i][j] == board[i][j+1]) {
                return false;
            }
        }
    }
    
    return true;

}

void end_game() {
    printf("Game Over!\nFinal Score: %d\n", score);
    if (score > high_score) {
        high_score = score;

        FILE *file = fopen("High_Score_2048.txt", "w");

        if (file != NULL) {
            printf("New high: %d\n", high_score);
            fprintf(file, "%d\n", high_score);
            fclose(file);
        }
    }

    exit(0);
}