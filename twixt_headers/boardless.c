#include <stdio.h>
#include <stdlib.h>
#include "twixt.h"

int makeSpace()
{
    for (int i = 0; i < board_size * 4 + 1; i++)
        printf("- ");
    printf("\n");
    return 1;
}

void clear_input_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
        // Discard character
    }
}

int winFlavor(char color)
{
    makeSpace();
    if (color == 'r')
    {
        printf(RED WHITE_BG "                                        " RESET "\n");
        printf(RED WHITE_BG "  RRRR   EEEE  DDDD                     " RESET "\n");
        printf(RED WHITE_BG "  R   R  E     D   D   WINS!            " RESET "\n");
        printf(RED WHITE_BG "  RRRR   EEE   D   D                    " RESET "\n");
        printf(RED WHITE_BG "  R  R   E     D   D                    " RESET "\n");
        printf(RED WHITE_BG "  R   R  EEEE  DDDD                     " RESET "\n");
        printf(RED WHITE_BG "                                        " RESET "\n");
    }
    else if (color == 'b')
    {
        printf(CYAN WHITE_BG "                                        " RESET "\n");
        printf(CYAN WHITE_BG "  BBBB   L     U   U  EEEE              " RESET "\n");
        printf(CYAN WHITE_BG "  B   B  L     U   U  E       WINS!     " RESET "\n");
        printf(CYAN WHITE_BG "  BBBB   L     U   U  EEE               " RESET "\n");
        printf(CYAN WHITE_BG "  B   B  L     U   U  E                 " RESET "\n");
        printf(CYAN WHITE_BG "  BBBB   LLLL   UUU   EEEE              " RESET "\n");
        printf(CYAN WHITE_BG "                                        " RESET "\n");
    }
    else
    {
        printf("How'd you manage to give a non-existent player???");
        return 0;
    }
    makeSpace();
    return 1;
}

int getKnightMove(int i, int x, int y, int *new_x, int *new_y)
{ // In order LUU,LLU,LDD,LLD,RRU,RUU,RRD,RDD
    if (i == 0)
    { // -1, -2
        *new_x = x - 1;
        *new_y = y - 2;
    }
    else if (i == 1)
    { // -2, -1
        *new_x = x - 2;
        *new_y = y - 1;
    }
    else if (i == 2)
    { // -1, +2
        *new_x = x - 1;
        *new_y = y + 2;
    }
    else if (i == 3)
    { // -2, +1
        *new_x = x - 2;
        *new_y = y + 1;
    }
    else if (i == 5)
    { // 1, -2
        *new_x = x + 1;
        *new_y = y - 2;
    }
    else if (i == 4)
    { // 2, -1
        *new_x = x + 2;
        *new_y = y - 1;
    }
    else if (i == 7)
    { // +1, 2
        *new_x = x + 1;
        *new_y = y + 2;
    }
    else if (i == 6)
    { // +2, +1
        *new_x = x + 2;
        *new_y = y + 1;
    }
    return 1;
}

int getImdt(int i, int x, int y, int *new_x, int *new_y, char *slash)
{                 // In order LUU,LLU,LDD,LLD,RRU,RUU,RRD,RDD // gives where r/d link will be
    int is_r = 0; // if rlink then 1 if dlink then 1;
    if (i == 0)
    {
        *new_x = x - 1;
        *new_y = y - 1;
        is_r = 1;
        *slash = '\\';
    }
    else if (i == 1)
    {
        *new_x = x - 1;
        *new_y = y - 1;
        is_r = 0;
        *slash = '\\';
    }
    else if (i == 2)
    {
        *new_x = x - 1;
        *new_y = y + 1;
        is_r = 1;
        *slash = '/';
    }
    else if (i == 3)
    {
        *new_x = x - 1;
        *new_y = y;
        is_r = 0;
        *slash = '/';
    }
    else if (i == 5)
    { // 1, -2
        *new_x = x;
        *new_y = y - 1;
        is_r = 1;
        *slash = '/';
    }
    else if (i == 4)
    { // 2, -1
        *new_x = x + 1;
        *new_y = y - 1;
        is_r = 0;
        *slash = '/';
    }
    else if (i == 7)
    {
        *new_x = x;
        *new_y = y + 1;
        is_r = 1;
        *slash = '\\';
    }
    else if (i == 6)
    { // +2, +1
        *new_x = x + 1;
        *new_y = y;
        is_r = 0;
        *slash = '\\';
    }
    return is_r;
}