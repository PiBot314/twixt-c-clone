#include <stdio.h>
#include <stdlib.h>

#include "twixt.h"

int debugging = 0;
int board_size = 12;

int playerTurn(Hole ***board, char color)
{
    makeSpace();
    printf("It is %s's turn!\n", (color == 'r') ? RED "RED's" RESET : CYAN "BLUE's" RESET);
    printf("Current Board\n");
    makeSpace();
    displayBoard(board);
    makeSpace();

    char letter;
    int y;
    int placed = 0;
    while (placed != 1)
    {
        printf("Enter Coordinate to place your peg (eg: B3): ");
        if (scanf(" %c%d", &letter, &y) == 2)
        {
            placed = placePeg(board, letter - 'A' + 1, y, color);
        }
        else
        {
            clear_input_buffer();
            printf("Please enter only 2 characters without spaces(letter and number)\n");
        }
    }
    printf("\nPeg Placed Successfully\n");
    makeSpace();
    printf("Current Board\n");
    displayBoard(board);
    makeSpace();
    return hasWon(board);
}

int main()
{
    if (debugging)
        printf("STARTED\n");
    if (debugging)
        printf("Created 1 elem\n");
    Hole ***board = (Hole ***)malloc(sizeof(Hole **) * board_size);
    if (debugging)
        printf("created board\n");

    createBoard(board);
    if (debugging)
        testEverything();
    int won = 0;
    while (won == 0)
    {
        won = playerTurn(board, 'r');
        if (won == 1)
        {
            makeSpace();
            winFlavor('r');
            // printf(RED WHITE_BG "RED has WON!!!!" RESET);
            break;
        }
        else
        {
            won = playerTurn(board, 'b');
            if (won == -1)
            {
                makeSpace();
                // printf(CYAN WHITE_BG "BLUE has WON!!!" RESET);
                winFlavor('b');
                break;
            }
        }
    }
    makeSpace();
    printf(WHITE_BG "Game Has Ended. Goodbye :)" RESET);
    deleteBoard(board);
}