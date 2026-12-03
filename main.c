#include "raylib.h"
#include "ui.h"

#include <stdlib.h>
#include <time.h>

/* Assembly exports these names without a leading underscore. */
extern void start_game(void) __asm("start_game");
extern int play_turn(int index) __asm("play_turn");
extern int board[9] __asm("board");
extern int current_player __asm("current_player");
extern int showError;

enum {
    SCREEN_MENU,
    SCREEN_PLAY,
    SCREEN_RESULT
};

static void view_board(int view[9]) {
    for (int i = 0; i < 9; i++) {
        if (board[i] == 1) {
            view[i] = PLAYER_X;
        } else if (board[i] == -1) {
            view[i] = PLAYER_O;
        } else {
            view[i] = EMPTY;
        }
    }
}

static int computer_move(void) {
    int open[9];
    int count = 0;

    for (int i = 0; i < 9; i++) {
        if (board[i] == 0) {
            open[count++] = i;
        }
    }

    if (count == 0) {
        return -1;
    }

    return open[rand() % count];
}

static void finish_if_over(int turn, int *screen, int *result, int *x_score, int *o_score) {
    if (turn <= 0) {
        if (turn < 0) {
            showError = 1;
        }
        return;
    }

    if (turn == 1) {
        (*x_score)++;
    } else if (turn == 2) {
        (*o_score)++;
    }

    *result = turn;
    *screen = SCREEN_RESULT;
}

int main(void) {
    int screen = SCREEN_MENU;
    int mode = 0;
    int result = 0;
    int x_score = 0;
    int o_score = 0;
    int cpu_wait = 0;
    int view[9] = {0};
    int running = 1;

    srand((unsigned)time(NULL));
    InitWindow(1040, 680, "Tic Tac Toe");
    SetTargetFPS(60);

    while (running && !WindowShouldClose()) {
        BeginDrawing();

        if (screen == SCREEN_MENU) {
            int choice = displayMenu();

            if (choice == 1 || choice == 2) {
                mode = choice;
                x_score = 0;
                o_score = 0;
                cpu_wait = 0;
                showError = 0;
                start_game();
                screen = SCREEN_PLAY;
            } else if (choice == 3) {
                running = 0;
            }
        } else if (screen == SCREEN_PLAY) {
            int mark = (current_player == 1) ? PLAYER_X : PLAYER_O;

            view_board(view);
            drawBoard(view, mark, x_score, o_score);

            if (mode == 2 && current_player == 2) {
                cpu_wait++;
                if (cpu_wait >= 25) {
                    int cell = computer_move();
                    cpu_wait = 0;
                    if (cell >= 0) {
                        finish_if_over(play_turn(cell), &screen, &result, &x_score, &o_score);
                    }
                }
            } else {
                int pos = playerMove();
                cpu_wait = 0;
                if (pos >= 0) {
                    finish_if_over(play_turn(pos), &screen, &result, &x_score, &o_score);
                }
            }
        } else {
            int mark = (current_player == 1) ? PLAYER_X : PLAYER_O;
            char again;

            view_board(view);
            drawBoard(view, mark, x_score, o_score);
            showResult(result);
            again = replay();

            if (again == 'y') {
                cpu_wait = 0;
                showError = 0;
                start_game();
                screen = SCREEN_PLAY;
            } else if (again == 'n') {
                screen = SCREEN_MENU;
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
