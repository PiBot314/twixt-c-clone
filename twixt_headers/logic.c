#include <stdio.h>
#include <stdlib.h>

#include "twixt.h"


int checkLUU(int x, int y, Hole ***board, char color){
    if (debugging)
        printf("Checking LUU\n");
    int allowed = 0;
    int coord_allowed = ((x >= 1) && (y >= 2));
    if (coord_allowed)
    {
        int color_match = (board[y - 2][x - 1]->color == color);
        if (color_match)
        {
            if (debugging)
                printf("color and coord allowed (LUU)");
            int lP1 = (board[y - 1][x - 1]->rLink == ' '); // linkPresent1
            int lP2 = (board[y - 1][x]->dLink == ' ');     // linkPresent2
            int lP3 = (board[y - 1][x - 1]->dLink != '/');
            int lP4 = (board[y - 2][x - 1]->dLink == ' ');
            int lP5 = (board[y - 2][x]->dLink != '/');
            int lP6 = (board[y - 2][x - 1]->rLink != '/');
            int lP7 = (board[y][x - 1]->rLink != '/');
            allowed = lP1 * lP2 * lP3 * lP4 * lP5 * lP6 * lP7;
        }
    }
    return allowed;
}

int checkLLU(int x, int y, Hole ***board, char color)
{
    if (debugging)
        printf("Checking LLU\n");
    int allowed = 0;
    int coord_allowed = ((x >= 2) && (y >= 1));
    if (coord_allowed)
    {
        int color_match = (board[y - 1][x - 2]->color == color);
        if (color_match)
        {
            int lP1 = (board[y - 1][x - 1]->dLink == ' '); // linkPresent1
            int lP2 = (board[y - 1][x]->dLink != '/');     // linkPresent2
            int lP3 = (board[y - 1][x - 1]->rLink != '/');
            int lP4 = (board[y - 1][x - 2]->dLink != '/');
            int lP5 = (board[y][x - 2]->rLink != '/');
            int lP6 = (board[y - 1][x - 2]->rLink == ' ');
            int lP7 = (board[y][x - 1]->rLink == ' ');
            allowed = lP1 * lP2 * lP3 * lP4 * lP5 * lP6 * lP7;
        }
    }
    return allowed;
}

int checkLDD(int x, int y, Hole ***board, char color)
{
    if (debugging)
        printf("Checking LDD\n");
    int allowed = 0;
    int coord_allowed = ((x >= 1) && (y <= board_size - 1 - 2));
    if (coord_allowed)
    {
        int color_match = (board[y + 2][x - 1]->color == color);
        if (color_match)
        {
            if (debugging)
                printf("color and coord allowed (LDD)");
            int lP1 = (board[y + 1][x - 1]->rLink == ' '); // linkPresent1
            int lP2 = (board[y + 1][x]->dLink != '\\');    // linkPresent2
            int lP3 = (board[y + 1][x - 1]->dLink == ' ');
            int lP4 = (board[y + 2][x - 1]->rLink != '\\');
            int lP5 = (board[y][x - 1]->dLink != '\\');
            int lP6 = (board[y][x - 1]->rLink != '\\');
            int lP7 = (board[y][x]->dLink == ' ');
            allowed = lP1 * lP2 * lP3 * lP4 * lP5 * lP6 * lP7;
        }
    }
    return allowed;
}

int checkLLD(int x, int y, Hole ***board, char color)
{
    if (debugging)
        printf("Checking LLD\n");
    int allowed = 0;
    int coord_allowed = ((x >= 2) && (y <= board_size - 1 - 1));
    if (coord_allowed)
    {
        int color_match = (board[y + 1][x - 2]->color == color);
        if (color_match)
        {
            if (debugging)
                printf("color and coord allowed (LDD)");
            int lP1 = (board[y][x - 1]->dLink == ' '); // linkPresent1
            int lP2 = (board[y][x]->dLink != '\\');    // linkPresent2
            int lP3 = (board[y][x - 1]->rLink == ' ');
            int lP4 = (board[y + 1][x - 1]->rLink != '\\');
            int lP5 = (board[y][x - 2]->dLink != '\\');
            int lP6 = (board[y][x - 2]->rLink != '\\');
            int lP7 = (board[y + 1][x - 2]->rLink == ' ');
            allowed = lP1 * lP2 * lP3 * lP4 * lP5 * lP6 * lP7;
        }
    }
    return allowed;
}

int checkRUU(int x, int y, Hole ***board, char color)
{
    if (debugging)
        printf("Checking RUU\n");
    int allowed = 0;
    int coord_allowed = ((x <= board_size - 2) && (y >= 2));
    if (coord_allowed)
    {
        int color_match = (board[y - 2][x + 1]->color == color);
        if (color_match)
        {
            if (debugging)
                printf("color and coord allowed (RUU)");

            int lP1 = (board[y - 1][x]->rLink == ' ');
            int lP2 = (board[y - 1][x]->dLink == ' ');
            int lP3 = (board[y - 1][x + 1]->dLink != '\\');
            int lP4 = (board[y - 2][x + 1]->dLink == ' ');
            int lP5 = (board[y - 2][x]->dLink != '\\');
            int lP6 = (board[y - 2][x]->rLink != '\\');
            int lP7 = (board[y][x]->rLink != '\\');
            allowed = lP1 * lP2 * lP3 * lP4 * lP5 * lP6 * lP7;
        }
    }
    return allowed;
}

int checkRRU(int x, int y, Hole ***board, char color)
{
    if (debugging)
        printf("Checking RRU\n");
    int allowed = 0;
    int coord_allowed = ((x <= board_size - 3) && (y >= 1));
    if (coord_allowed)
    {
        int color_match = (board[y - 1][x + 2]->color == color);
        if (color_match)
        {
            if (debugging)
                printf("color and coord allowed (RRU)");

            int lP1 = (board[y][x + 1]->rLink != '\\');
            int lP2 = (board[y][x]->rLink == ' ');
            int lP3 = (board[y - 1][x + 2]->dLink != '\\');
            int lP4 = (board[y - 1][x]->rLink != '\\');
            int lP5 = (board[y - 1][x]->dLink != '\\');
            int lP6 = (board[y - 1][x + 1]->rLink == ' ');
            int lP7 = (board[y - 1][x + 1]->rLink == ' ');
            allowed = lP1 * lP2 * lP3 * lP4 * lP5 * lP6 * lP7;
        }
    }
    return allowed;
}

int checkRDD(int x, int y, Hole ***board, char color)
{
    if (debugging)
        printf("Checking RDD\n");
    int allowed = 0;
    int coord_allowed = ((x <= board_size - 2) && (y <= board_size - 3));
    if (coord_allowed)
    {
        int color_match = (board[y + 2][x + 1]->color == color);
        if (color_match)
        {
            if (debugging)
                printf("color and coord allowed (RDD)");

            int lP1 = (board[y][x]->rLink != '/');
            int lP2 = (board[y][x]->dLink == ' ');
            int lP3 = (board[y + 1][x]->rLink == ' ');
            int lP4 = (board[y + 1][x]->dLink != '/');
            int lP5 = (board[y + 2][x]->rLink != '/');
            int lP6 = (board[y][x + 1]->dLink != '/');
            int lP7 = (board[y + 1][x + 1]->dLink == ' ');
            allowed = lP1 * lP2 * lP3 * lP4 * lP5 * lP6 * lP7;
        }
    }
    return allowed;
}

int checkRRD(int x, int y, Hole ***board, char color)
{
    if (debugging)
        printf("Checking RRD\n");
    int allowed = 0;
    int coord_allowed = ((x <= board_size - 3) && (y <= board_size - 2));
    if (coord_allowed)
    {
        int color_match = (board[y + 1][x + 2]->color == color);
        if (color_match)
        {
            int lP1 = (board[y][x]->rLink == ' ');
            int lP2 = (board[y][x]->dLink != '/');
            int lP3 = (board[y][x + 1]->rLink != '/');
            int lP4 = (board[y][x + 1]->dLink == ' ');
            int lP5 = (board[y][x + 2]->dLink != '/');
            int lP6 = (board[y + 1][x]->rLink != '/');
            int lP7 = (board[y + 1][x + 1]->rLink == ' ');
            allowed = lP1 * lP2 * lP3 * lP4 * lP5 * lP6 * lP7;
        }
    }
    return allowed;
}

int pegAllowed(int x, int y, Hole ***board, char color)
{ // Red is t->d, and Blue is l->r
    if ((x <= -1))
    {
        printf("Somewhow you've managed to give a negative letter!?!?\n");
        return 0;
    }
    else if (y <= -1)
    {
        printf("There are no negative y values!\n");
        return 0;
    }
    else if (x > board_size - 1)
    {
        printf("x input outside of board! (too big)\n");
        return 0;
    }
    else if (y > board_size - 1)
    {
        printf("y input outside of board! (too big)\n");
        return 0;
    }
    else if ((color == 'r') && ((x == 0) || (x == board_size - 1)))
    {
        printf("Red cannot go on left and right columns!!!!\n");
        return 0;
    }
    else if ((color == 'b') && ((y == 0) || (y == board_size - 1)))
    {
        printf("Blue cannot go on top and bottom row!!!\n");
        return 0;
    }
    else if (board[y][x]->color != 'w')
    {
        printf("There is already a peg there!\n");
        return 0;
    }
    else
    {
        return 1;
    }
}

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

int hasWon(Hole ***board)
{ // checkIfReachesEnd
    // basically check everything and return x if needX = 1 return y if needX = 0if
    int **checkedPlaces = createCheckedPlaces();
    int i;
    int win = 0;
    for (i = 0; i < board_size; i++)
    {
        if (board[0][i]->color =='r'){
            if (debugging)
                printf("Checking position %d %d (need X = 0 i.e red)", i, 0);
            
            if (hasReachedEdge(board, 0, board[0][i], checkedPlaces))
            {
                win = 1;
                for (int j = 0; j < board_size; j++)
                {
                    free(checkedPlaces[j]);
                }
                free(checkedPlaces);
                return win;
            }
        }
    }
    printf("\n");
    if (win == 0)
    {
        for (i = 0; i < board_size; i++)
        {
            free(checkedPlaces[i]);
        }
        free(checkedPlaces);
        checkedPlaces = createCheckedPlaces();
        for (i = 0; i < board_size; i++)
        {
            if (board[i][0]->color == 'b'){
                if (debugging)
                    printf(" | Checking position %d %d (needX = 1 i.e blue)\n", 0, i);

                if (hasReachedEdge(board, 1, board[i][0], checkedPlaces))
                {
                    win = -1;
                    for (int j = 0; j < board_size; j++)
                    {
                        free(checkedPlaces[j]);
                    }
                    free(checkedPlaces);
                    return -1;
                }
            }

        }
    }
    for (i = 0; i < board_size; i++)
    {
        free(checkedPlaces[i]);
    }
    free(checkedPlaces);
    return win;
}

int checkPlaceLinkV3(int x, int y, Hole ***board, char color)
{
    if (debugging)
        printf("Checking for links\n");
    int x2, y2, x3, y3, is_r; // x2,y2 : knight's move, k : what knight's move, x3, y3 link pos, is_r : r/d link

    char slash = ' ';
    int links_possible[8] = {checkLUU(x, y, board, color), checkLLU(x, y, board, color), checkLDD(x, y, board, color),
                             checkLLD(x, y, board, color), checkRRU(x, y, board, color), checkRUU(x, y, board, color),
                             checkRRD(x, y, board, color), checkRDD(x, y, board, color)};
    if (debugging)
        printf("Links possible array created\n");
    for (int k = 0; k < 8; k++)
    {
        if (links_possible[k])
        {
            if (debugging)
                printf(WHITE_BG "%d : YLP |" RESET, k); // Yes Link Possible
            board[y][x]->linkedHoles[k] = 1;
            getKnightMove(k, x, y, &x2, &y2);
            board[y2][x2]->linkedHoles[7 - k] = 1;
            is_r = getImdt(k, x, y, &x3, &y3, &slash);
            if (is_r)
            {
                board[y3][x3]->rLink = slash;
            }
            else
                board[y3][x3]->dLink = slash;
        }
        else if (debugging)
            printf(WHITE_BG "%d : NLP |" RESET, k); // No Link Possible
    }
    printf("\n");
    return 1;
}

int **createCheckedPlaces()
{
    int **checkedPlaces = (int **)malloc(sizeof(int *) * board_size);
    for (int i = 0; i < board_size; i++)
    {
        *(checkedPlaces + i) = (int *)malloc(board_size * sizeof(int));
    }
    for (int i = 0; i < board_size; i++)
    {
        for (int j = 0; j < board_size; j++)
        {
            checkedPlaces[i][j] = 0;
        }
    }
    return checkedPlaces;
}