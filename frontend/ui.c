#include <stdio.h>
#include "raylib.h"
#include "ui.h"

#define CELL 160      // size of one cell
#define BOARD_X 280   // left side of the board
#define BOARD_Y 150   // top of the board

int showError = 0;    // 1: show error message

// returns 1 if the box is clicked
int isClicked(Rectangle box) {

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), box)) {
        return 1;
    }

    return 0;
}

// menu
int displayMenu(void) {

    Rectangle button1 = {340, 250, 360, 60};
    Rectangle button2 = {340, 340, 360, 60};
    Rectangle button3 = {340, 430, 360, 60};

    ClearBackground(RAYWHITE);
    DrawText("TIC TAC TOE", 360, 120, 50, BLACK);

    DrawRectangleRec(button1, DARKGRAY);
    DrawRectangleRec(button2, DARKGRAY);
    DrawRectangleRec(button3, DARKGRAY);

    DrawText("1. Player vs. Player", 360, 265, 28, WHITE);
    DrawText("2. Player vs. Computer", 360, 355, 28, WHITE);
    DrawText("3. Exit", 360, 445, 28, WHITE);

    if (isClicked(button1)) {
        return 1;
    }

    if (isClicked(button2)) {
        return 2;
    }

    if (isClicked(button3)) {
        return 3;
    }

    return 0;
}

// board
void drawBoard(int board[9], int player, int player1Score, int player2Score) {
    char text[20];

    ClearBackground(RAYWHITE);

    if (player == PLAYER_X) {
        DrawText("Player X's turn", 380, 60, 36, RED);
    } else {
        DrawText("Player O's turn", 380, 60, 36, BLUE);
    }

    sprintf(text, "X: %d", player1Score);
    DrawText(text, 60, 300, 40, RED);
    sprintf(text, "O: %d", player2Score);
    DrawText(text, 860, 300, 40, BLUE);

    for (int i = 0; i < 9; i++) {
        int row = i / 3;
        int col = i % 3;

        int x = BOARD_X + col * CELL;
        int y = BOARD_Y + row * CELL;

        DrawRectangleLines(x, y, CELL, CELL, BLACK);

        if (board[i] == PLAYER_X) {
            DrawText("X", x + 55, y + 35, 100, RED);
        } else if (board[i] == PLAYER_O) {
            DrawText("O", x + 50, y + 35, 100, BLUE);
        } else {
            sprintf(text, "%d", i + 1);
            DrawText(text, x + 10, y + 10, 24, GRAY);
        }
    }

    if (showError == 1) {
        DrawText("Invalid position. Click 1 to 9.", 300, 630, 28, RED);
    }
}

// player
int playerMove(void) {
    int position = -1;

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 mouse = GetMousePosition();
        int col = (mouse.x - BOARD_X) / CELL;
        int row = (mouse.y - BOARD_Y) / CELL;

        if (mouse.x >= BOARD_X && mouse.y >= BOARD_Y && col <= 2 && row <= 2) {
            position = row * 3 + col;
            showError = 0;
        } else {
            showError = 1;
        }
    }

    return position;
}

// result
void showResult(int result) {
    DrawRectangle(0, 250, 1040, 230, RAYWHITE);

    if (result == 2) {
        DrawText("Player O wins!", 330, 280, 56, BLUE);
    } else if (result == 1) {
        DrawText("Player X wins!", 330, 280, 56, RED);
    } else if (result == 3) {
        DrawText("It's a tie!", 370, 280, 56, BLACK);
    }
}

// replay
char replay(void) {
    DrawText("Do you want to play again? Type : y or n", 220, 370, 28, BLACK);

    if (IsKeyPressed(KEY_Y)) {
        return 'y';
    }
    if (IsKeyPressed(KEY_N)) {
        return 'n';
    }
    return 0;
}