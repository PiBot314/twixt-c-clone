#include <stdio.h>
#include <stdlib.h>

#include "twixt.h"

void createBoard(Hole ***board)
{
    if (debugging)
        printf("HIIIII");
    for (int i = 0; i < board_size; i++)
    {
        if (debugging)
            printf("\ny = %d | ", i);
        board[i] = (Hole **) malloc(sizeof(Hole *) * board_size);
        for (int j = 0; j < board_size; j++)
        {
            if (debugging)
                printf("x = %d, ", j);
            Hole *elem = (Hole *)malloc(sizeof(Hole));
            elem->color = 'w';
            elem->rLink = ' ';
            elem->dLink = ' ';
            elem->x = j;
            elem->y = i;
            int *linkedHoles = (int *)malloc(sizeof(int) * 8);
            for (int l = 0; l < 8; l++)
                linkedHoles[l] = 0;
            elem->linkedHoles = linkedHoles;
            board[i][j] = elem;
        }
    }

    if (debugging)
        printf("this executed\n");

}
int deleteBoard(Hole ***board)
{
    for (int i = 0; i < board_size; i++)
    {
        for (int j = 0; j < board_size; j++)
        {
            free(board[i][j]->linkedHoles);
            free(board[i][j]);
        }
        free(board[i]);
    }
    free(board);
    return 1;
}

int displayBoard(Hole ***board)
{
    printf("   | ");
    for (int i = 0; i < 2 * board_size - 1; i++)
    {
        if (i % 2 == 1)
        {
            printf("   ");
        }
        else
        {
            printf(" %c ", 'A' + i / 2);
        }
    }
    printf("\n");
    for (int y = 0; y < (2 * board_size - 1); y++)
    {
        if (y % 2 == 1)
        {
            printf("   | ");
            for (int x = 0; x < board_size; x++)
            {
                printf(" %c ", board[y / 2][x]->dLink);
                printf("   ");
            }
        }
        else
        {
            if (y / 2 + 1 < 10)
                printf("%d  | ", y / 2 + 1);
            else
                printf("%d | ", y / 2 + 1);
            for (int x = 0; x < board_size; x++)
            {
                if (board[y / 2][x]->color == 'r')
                    printf(RED WHITE_BG " r " RESET);
                else if (board[y / 2][x]->color == 'b')
                    printf(CYAN WHITE_BG " b " RESET);
                else
                    printf(" o ");
                // printf(" %c ", board[y/2][x]->color);
                printf(" %c ", board[y / 2][x]->rLink);
            }
        }

        printf("\n");
    }
    return 0;
}

int deleteBoard(Hole ***board)
{
    for (int i = 0; i < board_size; i++)
    {
        for (int j = 0; j < board_size; j++)
        {
            free(board[i][j]->linkedHoles);
            free(board[i][j]);
        }
        free(board[i]);
    }
    free(board);
    return 1;
}
