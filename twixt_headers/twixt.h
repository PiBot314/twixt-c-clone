#ifndef TWIXT_H
#define TWIXT_H

//library
#include <stdio.h>
#include <stdlib.h>

// colors
#define CYAN "\x1b[36m"
#define RED "\x1b[31m"
#define WHITE_BG "\x1b[47m"
#define RESET "\x1b[0m"

//global variables
extern int board_size;
extern int debugging;

//hole struct
typedef struct Hole
{
    int x, y;
    char color; // 'r' for Red, 'b' for blue, w for white
    char rLink; // \ for diagonally left / for diagonally right (two UP/DOWN)
    char dLink; // \ for diagonally left / for diagonally right (one UP/DOWN)
    int *linkedHoles;
} Hole;

//========FUNCTIONS=========

//In twixt.c (Main)
int playerTurn(Hole ***board, char color);

// In tests.c
int testPegEdgeCases(Hole ***board);
int testLinkEdgeCases(Hole ***board);
int testWinCases(Hole ***rboard, Hole ***bboard);
int testEverything();

// board_fns.c - create, delete, show board.
void createBoard(Hole ***board);
int deleteBoard(Hole ***board);
int displayBoard(Hole ***board);

// boardless.c - functions which are independent of the board like pure math, and flavor
int makeSpace();
void clear_input_buffer();
int winFlavor(char color);
int getKnightMove(int i, int x, int y, int *new_x, int *new_y);
int getImdt(int i, int x, int y, int *new_x, int *new_y, char *slash);

// logic.c gaming
int **createCheckedPlaces();
int hasReachedEdge(Hole ***board, int needX, Hole *elem, int **checked);
int pegAllowed(int x, int y, Hole ***board, char color);
int hasWon(Hole ***board);
int checkLUU(int x, int y, Hole ***board, char color);
int checkLLU(int x, int y, Hole ***board, char color);
int checkLDD(int x, int y, Hole ***board, char color);
int checkLLD(int x, int y, Hole ***board, char color);
int checkRUU(int x, int y, Hole ***board, char color);
int checkRRU(int x, int y, Hole ***board, char color);
int checkRDD(int x, int y, Hole ***board, char color);
int checkRRD(int x, int y, Hole ***board, char color);
int checkPlaceLinkV3(int x, int y, Hole ***board, char color);
int placePeg(Hole ***board, int x, int y, char PlayerColor);

#endif // TWIXT_H