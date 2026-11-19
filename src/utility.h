#ifndef UTILITY_H
#define UTILITY_H

char getch_unix();
void print_board(int board[4][4]);
void movement(char input, int board[4][4]);
void add_num(int board[4][4]);
void initialize_board(int board[4][4]);
bool is_game_over(char input, int board[4][4]);
void end_game();

extern int score;
extern int *score_update;

#endif
