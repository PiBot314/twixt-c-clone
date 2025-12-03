#include <stdio.h>
#include <stdlib.h>

#include "twixt.h"

int placePeg(Hole ***board, int x, int y, char PlayerColor)
{
    x = x - 1;
    y = y - 1;
    if (debugging)
        printf("Trying to place peg\n");
    if (pegAllowed(x, y, board, PlayerColor))
    {
        board[y][x]->color = PlayerColor;
        if (debugging)
        {
            printf("peg placed\n");
        }
        checkPlaceLinkV3(x, y, board, PlayerColor);
        // if (LinkPossible){
        //     placeLink
        // }
        return 1;
    }
    else
    {
        return 0;
    }
}

int hasWon(Hole ***board)
{ // checkIfReachesEnd
    // basically check everything and return x if needX = 1 return y if needX = 0if
    int **checkedPlaces = createCheckedPlaces();

    int win = 0;
    for (int i = 0; i < board_size; i++)
    {
        if (board[0][i]->color =='r'){
            if (debugging)
                printf("Checking position %d %d (need X = 0 i.e red)", i, 0);
            
            if (hasReachedEdge(board, 0, board[0][i], checkedPlaces))
            {
                win = 1;
                for (int i = 0; i < board_size; i++)
                {
                    free(checkedPlaces[i]);
                }
                free(checkedPlaces);
                return win;
            }
        }
    }
    printf("\n");
    if (win == 0)
    {
        for (int i = 0; i < board_size; i++)
        {
            free(checkedPlaces[i]);
        }
        free(checkedPlaces);
        checkedPlaces = createCheckedPlaces();
        for (int i = 0; i < board_size; i++)
        {
            if (board[i][0]->color == 'b'){
                if (debugging)
                    printf(" | Checking position %d %d (needX = 1 i.e blue)\n", 0, i);

                if (hasReachedEdge(board, 1, board[i][0], checkedPlaces))
                {
                    win = -1;
                    for (int i = 0; i < board_size; i++)
                    {
                        free(checkedPlaces[i]);
                    }
                    free(checkedPlaces);
                    return -1;
                }
            }

        }
    }
    for (int i = 0; i < board_size; i++)
    {
        free(checkedPlaces[i]);
    }
    free(checkedPlaces);
    return win;
}

int hasReachedEdge(Hole ***board, int needX, Hole *elem, int **checked)
{
    if ((needX == 0) && (elem->color == 'r') && (elem->y == board_size - 1))
    {
        checked[elem->y][elem->x] = 1;
        return 1;
    }
    if ((needX == 1) && (elem->color == 'b') && (elem->x == board_size - 1))
    {
        checked[elem->y][elem->x] = 1;
        return 1;
    }
    if (checked[elem->y][elem->x] != 1)
    {
        checked[elem->y][elem->x] = 1;
        for (int i = 0; i < 8; i++)
        {
            if (board[elem->y][elem->x]->linkedHoles[i] == 1)
            {
                int nx, ny;
                getKnightMove(i, elem->x, elem->y, &nx, &ny);
                if ((nx >= 0) && (nx < board_size) && (ny >= 0) && (ny < board_size) && (!checked[ny][nx]) && (board[ny][nx]->color == elem->color))
                {
                    if (debugging)
                    {
                        printf(WHITE_BG "Linked fwd 1" RESET "\n");
                    }
                    if (hasReachedEdge(board, needX, board[ny][nx], checked))
                    {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}