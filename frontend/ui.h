#ifndef UI_H
#define UI_H

// board[9]: index 0-8
// 0  1  2
// 3  4  5
// 6  7  8
#define EMPTY 0
#define PLAYER_X 1
#define PLAYER_O 2

int displayMenu(void);         // returns 1, 2, or 3/ 0: nothing clicked yet
void drawBoard(int board[9], int player, int player1Score, int player2Score);

int playerMove(void);          // returns 0-8 (-1 = no click yet or invalid)
void showResult(int result);   // 1: X wins, 2: O wins, 3: tie

char replay(void);              // returns 'y' or 'n' / 0: no answer yet

#endif