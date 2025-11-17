//this file stands as a monument for all the failed attempts I made for checkPlace. It's not exhaustive :'(

debugging = 0;
board_size = 0;

typedef struct Hole
{
    int x, y;
    char color; // x for Red, w for white, "b" for blank
    char rLink; // \ for diagonally left / for diagonally right (two UP/DOWN)
    char dLink; // \ for diagonally left / for diagonally right (one UP/DOWN)
    int *linkedHoles;
} Hole;

int checkPlaceLinkV1(int x, int y, Hole ***board, char color)
{ // check place link did not work. Kept getting seg faults. remade fn.
    if (x >= 2)
    { // checking if L AND LL available
        printf("x>=2\n");
        if (y >= 2)
        { // Checking if UU AND U available (LUU LLU)
            printf("y>=2\n");
            printf("HI");
            if (board[y - 1][x - 2]->color == color)
            { // LLU
                if (debugging)
                    printf("\n LLU FOUND\n");
                if (board[y - 1][x - 1]->dLink == ' ')
                {
                    board[y - 1][x - 1]->dLink = '\\';
                }
                else
                {
                    if (debugging)
                        printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
            else if (debugging)
                printf("NO color match for LLU");
            if (board[y - 2][x - 1]->color == color)
            { // LUU
                if (debugging)
                    printf("\n LUU FOUND\n");
                if (board[y - 1][x - 1]->rLink == ' ')
                {
                    board[y - 1][x - 1]->rLink = '\\';
                }
                else
                {
                    if (debugging)
                        printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
            else if (debugging)
                printf("NO color match for LUU");
        }
        else if (y == 1)
        { // CHECKING IF ONLY (LL)U is available
            if (board[y - 1][x - 2]->color == color)
            { // LLU
                if (debugging)
                    printf("\n LLU FOUND");
                if (board[y - 1][x - 1]->dLink == ' ')
                {
                    board[y - 1][x - 1]->dLink = '\\';
                }
                else
                {
                    if (debugging)
                        printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
            else if (debugging)
                printf("NO color match for LLU (y==1)");
        } // CHECKED UP NOW CHECKING DOWN

        if (y <= board_size - 3)
        { // checking if DD and D available
            if (board[y + 1][x - 2]->color == color)
            { // LLD
                if (debugging)
                    printf("\n LLD FOUND\n");
                if (board[y][x - 1]->dLink == ' ')
                {
                    board[y][x - 1]->dLink = '\\';
                }
                else
                {
                    if (debugging)
                        printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
            else if (debugging)
                printf("NO color match for LLD");
            if (board[y + 2][x - 1]->color == color)
            { // LDD
                if (debugging)
                    printf("\n LDD FOUND\n");
                if (board[y + 1][x - 1]->rLink == ' ')
                {
                    board[y + 1][x - 1]->rLink = '\\';
                }
                else
                {
                    if (debugging)
                        printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
            else if (debugging)
                printf("NO color match for LDD");
        }
        else if (y == board_size - 2)
        { // checking if D is available
            if (board[y + 1][x - 2]->color == color)
            { // LLD
                if (debugging)
                    printf("\n LLD FOUND\n");
                if (board[y][x - 1]->dLink == ' ')
                {
                    board[y][x - 1]->dLink = '\\';
                }
                else
                {
                    if (debugging)
                        printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
            else if (debugging)
                printf("NO color match for LLD (y==bs-2)");
        }
    }
    else if (x == 1)
    { // CHECKING IF ONLY L (LUU AND LDD) is available
        if (y >= 2)
        { // IF LUU available
            if (board[y - 2][x - 1]->color == color)
            {
                if (debugging)
                    printf("\n LUU FOUND\n");
                if (board[y - 1][x - 1]->rLink == ' ')
                {
                    board[y - 1][x - 1]->rLink = '\\';
                }
                else
                {
                    if (debugging)
                        printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
        }
        if (y <= board_size - 3)
        {
            if (board[y + 1][x - 2]->color == color)
            { // LLD
                if (debugging)
                    printf("\n LLD FOUND\n");
                if (board[y][x - 1]->dLink == ' ')
                {
                    board[y][x - 1]->dLink = '\\';
                }
                else
                {
                    if (debugging)
                        printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
        }
    }

    if (x <= board_size - 3)
    { // CHECKING IF RR and R is available
        if (y >= 2)
        { // Checking if UU AND U available (RUU RRU)
            if (board[y - 1][x + 2]->color == color)
            { // RRU
                if (debugging)
                    printf("\n RRU FOUND\n");
                if (board[y - 1][x + 1]->dLink == ' ')
                {
                    board[y - 1][x + 1]->dLink = '\\';
                }
                else
                {
                    if (debugging)
                        printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
            if (board[y - 2][x + 1]->color == color)
            { // RUU
                if (debugging)
                    printf("\n RUU FOUND\n");
                if (board[y - 1][x]->rLink == ' ')
                {
                    board[y - 1][x]->rLink = '\\';
                }
                else
                {
                    if (debugging)
                        printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
        }
        else if (y == 1)
        { // CHECKING IF ONLY (RR)U is available
            if (board[y - 1][x + 2]->color == color)
            { // RRU
                if (debugging)
                    printf("\n RRU FOUND");
                if (board[y - 1][x + 1]->dLink == ' ')
                {
                    board[y - 1][x + 1]->dLink = '\\';
                }
                else
                {
                    if (debugging)
                        printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
        } // CHECKED UP NOW CHECKING DOWN
        if (y <= board_size - 3)
        { // checking if DD and D available
            if (board[y + 1][x + 2]->color == color)
            { // RRD
                if (debugging)
                    printf("\n RRD FOUND\n");
                if (board[y][x + 1]->dLink == ' ')
                {
                    board[y][x + 1]->dLink = '\\';
                }
                else
                {
                    if (debugging)
                        printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
            if (board[y + 2][x + 1]->color == color)
            { // RDD
                if (debugging)
                    printf("\n RDD FOUND\n");
                if (board[y + 1][x]->rLink == ' ')
                {
                    board[y + 1][x]->rLink = '\\';
                }
                else
                {
                    if (debugging)
                        printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
        }
        else if (y == board_size - 2)
        { // checking if D is available
            if (board[y + 1][x + 2]->color == color)
            { // RRD
                if (debugging)
                    printf("\n RRD FOUND\n");
                if (board[y][x + 1]->dLink == ' ')
                {
                    board[y][x + 1]->dLink = '\\';
                }
                else
                {
                    if (debugging)
                        printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
        }
    }
    else if (x <= board_size - 2)
    { // CHECKING IF ONLY R is available (RDD/RUU)
        if (board[y + 2][x + 1]->color == color)
        { // RDD
            if (debugging)
                printf("\n RDD FOUND\n");
            if (board[y + 1][x]->rLink == ' ')
            {
                board[y + 1][x]->rLink = '\\';
            }
            else
            {
                if (debugging)
                    printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
            }
        }
        if (board[y - 2][x + 1]->color == color)
        { // RUU
            if (debugging)
                printf("\n RUU FOUND\n");
            if (board[y - 1][x]->rLink == ' ')
            {
                board[y - 1][x]->rLink = '\\';
            }
            else
            {
                if (debugging)
                    printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
            }
        }
    }
    return 1;
}


int checkPlaceLinkV2(int x, int y, Hole ***board, char color)
{
    // Check L

    if (x >= 1)
    { // checking for 1 L
        if ((y >= 2) && (board[y - 2][x - 1]->color == color))
        { // 1 L with 2 U
            if (debugging)
                printf("LUU w/ color match\n");
            if ((board[y - 1][x - 1]->rLink == ' ') && (board[y - 1][x]->dLink == ' ') && board[y - 2][x]->dLink == ' ')
            {
                board[y][x]->linkedHoles[0] = 1;
                board[y - 2][x - 1]->linkedHoles[6] = 1;
                board[y - 1][x - 1]->rLink = '\\';
            }
        }
        if ((x >= 2) && (y >= 1) && (board[y - 1][x - 2]->color == color))
        { // 2L w/ 1 U
            if (debugging)
                printf("LLU w/ color match\n");

            if (board[y - 1][x - 1]->dLink == ' ')
            {
                board[y][x]->linkedHoles[1] = 1;
                board[y - 1][x - 2]->linkedHoles[7] = 1;
                board[y - 1][x - 1]->dLink = '\\';
            }
        }
        if ((y <= board_size - 3) && (board[y + 2][x - 1]->color == color))
        { // 1 L with 2 D
            if (debugging)
                printf("LDD w/ color match\n");

            if (board[y + 1][x - 1]->rLink == ' ')
            {
                board[y][x]->linkedHoles[2] = 1;
                board[y + 1][x - 1]->rLink = '/';
                board[y + 2][x - 1]->linkedHoles[4] = 1;
            }
        }
        if ((x >= 2) && (y <= board_size - 2) && (board[y + 1][x - 2]->color == color))
        { // 2L w/ 1 D

            if (debugging)
                printf("LLD w/ color match\n");
            if (board[y][x - 1]->dLink == ' ')
            {
                board[y][x]->linkedHoles[3] = 1;
                board[y][x - 1]->dLink = '/';
                board[y + 1][x - 2]->linkedHoles[5] = 1;
            }
        }
    }
    if (x <= board_size - 2)
    { // checking for 1 R
        if ((y >= 2) && (board[y - 2][x + 1]->color == color))
        { // 1 R with 2 U
            if (debugging)
                printf("RUU w/ color match\n");
            if (board[y - 1][x]->rLink == ' ')
            {
                board[y][x]->linkedHoles[4] = 1;
                board[y - 1][x]->rLink = '/';
                board[y - 2][x + 1]->linkedHoles[2] = 1;
            }
        }
        if ((x <= board_size - 3) && (y >= 1) && (board[y - 1][x + 2]->color == color))
        { // 2R w/ 1 U

            if (debugging)
                printf("RRU w/ color match\n");
            if (board[y - 1][x + 1]->dLink == ' ')
            {
                board[y][x]->linkedHoles[5] = 1;
                board[y - 1][x + 1]->dLink = '/';
                board[y - 1][x + 2]->linkedHoles[3] = 1;
            }
        }
        if ((y <= board_size - 3) && (board[y + 2][x + 1]->color == color))
        { // 1 R with 2 D
            if (debugging)
                printf("RDD w/ color match\n");
            if ((board[y + 1][x]->rLink == ' ') && (board[y - 1][x]->dLink == ' ') && ((board[y - 2][x]->dLink == ' ') || (board[y - 2][x]->dLink == '\\')))
            {
                board[y][x]->linkedHoles[6] = 1;
                board[y + 1][x]->rLink = '\\';
                board[y + 2][x + 1]->linkedHoles[0] = 1;
            }
        }
        if ((x <= board_size - 3) && (y <= board_size - 2) && (board[y + 1][x + 2]->color == color))
        { // 2R w/ 1 D

            if (debugging)
                printf("RRD w/ color match\n");
            if (board[y][x + 1]->dLink == ' ')
            {
                board[y][x]->linkedHoles[7] = 1;
                board[y][x + 1]->dLink = '\\';
                board[y + 1][x + 2]->linkedHoles[1] = 1;
            }
        }
    }
    return 1;
}