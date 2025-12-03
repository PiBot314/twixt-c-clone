#include <stdio.h>
#include <stdlib.h>

#define CYAN "\x1b[36m"
#define RED "\x1b[31m"
#define WHITE_BG "\x1b[47m"
#define RESET "\x1b[0m" // MUST be used to reset the color

int board_size = 12;
int debugging = 0;

typedef struct Hole
{
    int x, y;
    char color; // 'r' for Red, 'b' for blue, w for white
    char rLink; // \ for diagonally left / for diagonally right (two UP/DOWN)
    char dLink; // \ for diagonally left / for diagonally right (one UP/DOWN)
    int *linkedHoles;
} Hole;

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
        printf(RED WHITE_BG "                                        \n" RESET);
        printf(RED WHITE_BG "  RRRR   EEEE  DDDD                     \n" RESET);
        printf(RED WHITE_BG "  R   R  E     D   D   WINS!            \n" RESET);
        printf(RED WHITE_BG "  RRRR   EEE   D   D                    \n" RESET);
        printf(RED WHITE_BG "  R  R   E     D   D                    \n" RESET);
        printf(RED WHITE_BG "  R   R  EEEE  DDDD                     \n" RESET);
        printf(RED WHITE_BG "                                        " RESET "\n");
    }
    else if (color == 'b')
    {
        printf(CYAN WHITE_BG "                                        \n" RESET);
        printf(CYAN WHITE_BG "  BBBB   L     U   U  EEEE              \n" RESET);
        printf(CYAN WHITE_BG "  B   B  L     U   U  E       WINS!     \n" RESET);
        printf(CYAN WHITE_BG "  BBBB   L     U   U  EEE               \n" RESET);
        printf(CYAN WHITE_BG "  B   B  L     U   U  E                 \n" RESET);
        printf(CYAN WHITE_BG "  BBBB   LLLL   UUU   EEEE              \n" RESET);
        printf(CYAN WHITE_BG "                                        \n" RESET);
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

int testPegEdgeCases(Hole ***board)
{
    makeSpace();

    printf("Checking Out of bounds\n");
    placePeg(board, 0, 1, 'b');
    placePeg(board, 1, 0, 'b');
    placePeg(board, 1, 7, 'b');
    placePeg(board, 7, 1, 'b');
    printf("Checking RED Corners\n");
    placePeg(board, 1, 1, 'r');                   // Left Top Corner
    placePeg(board, 1, board_size, 'r');          // Left Bottom Corner
    placePeg(board, board_size, 1, 'r');          // Right Top Corner
    placePeg(board, board_size, board_size, 'r'); // Right Bottom Corner
    printf("Checking BLUE Corners\n");
    placePeg(board, 1, 1, 'b');                   // Left Top Corner
    placePeg(board, 1, board_size, 'b');          // Left Bottom Corner
    placePeg(board, board_size, 1, 'b');          // Right Top Corner
    placePeg(board, board_size, board_size, 'b'); // Right Bottom Corner
    printf("Checking Blue Edges\n");
    placePeg(board, board_size / 2, board_size, 'b'); // Bottom Edge
    placePeg(board, 1, board_size / 2, 'b');          // Left Edge
    placePeg(board, board_size, board_size / 2, 'b'); // Right Edge
    placePeg(board, board_size / 2, 1, 'b');          // Top Edge
    printf("Checking RED Edges\n");
    placePeg(board, board_size / 2 + 1, board_size, 'r'); // Bottom Edge
    placePeg(board, 1, board_size / 2 + 1, 'r');          // Left Edge
    placePeg(board, board_size, board_size / 2 + 1, 'r'); // Right Edge
    placePeg(board, board_size / 2 + 1, 1, 'r');          // Top Edge
    makeSpace();
    displayBoard(board);
    makeSpace();
    printf("Checking Blue Normal Locn\n");
    placePeg(board, 3, 4, 'b');
    printf("Checking Red Normal Locn\n");
    placePeg(board, 4, 3, 'r');
    printf("Checking Blue Overwrite Attempt\n");
    placePeg(board, 4, 3, 'b');
    placePeg(board, 3, 4, 'b');
    placePeg(board, 3, 4, 'r');
    printf("Checking Red Overwrite Attempt\n");
    placePeg(board, 3, 4, 'r');
    placePeg(board, 4, 3, 'r');
    placePeg(board, 4, 3, 'b');
    makeSpace();
    displayBoard(board);
    makeSpace();
    makeSpace();
    return 1;
}

int testLinkEdgeCases(Hole ***board)
{
    makeSpace();
    printf(WHITE_BG "STARTING LINK TEST" RESET "\n");
    makeSpace();

    printf("Testing Middle-Board Link\n");
    placePeg(board, 3, 3, 'b'); // Peg at C3
    placePeg(board, 5, 4, 'b'); // Peg at E4
    displayBoard(board);
    makeSpace();

    printf("Testing Middle-Board Link\n");
    placePeg(board, 2, 5, 'r'); // Peg at B5
    placePeg(board, 4, 6, 'r'); // Peg at D6 //note d6 didn't work because out of bounds
    displayBoard(board);
    makeSpace();

    printf("Testing Near Corner Link\n");
    placePeg(board, 2, 2, 'b'); // Peg at B2
    placePeg(board, 4, 3, 'b'); // Peg at D3
    displayBoard(board);
    makeSpace();

    printf("Testing No-Link\n");
    placePeg(board, 6, 2, 'r'); // Peg at F2
    displayBoard(board);
    makeSpace();

    printf("Testing Link-Blocking\n");
    placePeg(board, 3, 1, 'r'); // Peg at C1
    placePeg(board, 5, 2, 'r'); // Peg at E2
    displayBoard(board);
    displayBoard(board);

    placePeg(board, 4, 1, 'b');
    placePeg(board, 2, 2, 'b'); //
    printf("Two prev links should stay, but no new link after that\n");
    displayBoard(board);
    makeSpace();

    // displayBoard(board);
    makeSpace();
    printf(WHITE_BG "LINK TEST COMPLETE" RESET "\n");
    makeSpace();
    return 1;
}

int testWinCases(Hole ***rboard, Hole*** bboard)
{ //red and blue board
    int winResult;
    makeSpace();
    printf(WHITE_BG "STARTING WINNING TEST" RESET "\n");
    makeSpace();

    printf("TEST 1: RED WIN\n");
    placePeg(rboard, 2, 1, 'r'); // B1 (1,0)
    placePeg(rboard, 4, 2, 'r'); // D2 (3,1)
    placePeg(rboard, 2, 3, 'r'); // B3 (1,2)
    placePeg(rboard, 4, 4, 'r'); // D4 (3,3)
    placePeg(rboard, 2, 5, 'r'); // B5 (1,4)
    placePeg(rboard, 4, 6, 'r'); // D6 (3,5) -> Reaches y=5 (bottom)

    displayBoard(rboard);
    winResult = hasWon(rboard);
    printf("hasWon() result: %d should be 1\n", winResult);
    deleteBoard(rboard);
    makeSpace();
    
    printf("TEST 2: BLUE WIN\n");

    placePeg(bboard, 1, 2, 'b'); // A2 (0,1)
    placePeg(bboard, 2, 4, 'b'); // B4 (1,3)
    placePeg(bboard, 3, 2, 'b'); // C2 (2,1)
    placePeg(bboard, 4, 4, 'b'); // D4 (3,3)
    placePeg(bboard, 5, 2, 'b'); // E2 (4,1)
    placePeg(bboard, 6, 4, 'b'); // F4 (5,3) -> Reaches x=5 (right)

    displayBoard(bboard);
    winResult = hasWon(bboard);
    deleteBoard(bboard);
    printf("hasWon() result: %d | should be -1\n", winResult);
    makeSpace();
    printf(WHITE_BG "--- WINNING TEST COMPLETE ---" RESET "\n");
    makeSpace();
    return 1;
}

int testEverything()
{
    int should_test = 0;
    printf("Test Pegs? (1: Y, 0: N): ");
    scanf("%d", &should_test);
    if (should_test)
    {
        Hole ***test_board_peg = (Hole ***)malloc(sizeof(Hole **) * board_size);
        createBoard(test_board_peg);
        testPegEdgeCases(test_board_peg);
        // printf(WHITE_BG);
        makeSpace();
        // printf(RESET "\n");
        printf(WHITE_BG "\n CHECKED PEG PLACES\n" RESET);
        // printf(WHITE_BG);
        makeSpace();
        // printf(RESET);
        deleteBoard(test_board_peg);
    }
    printf("Test Link? (1: Y, 0: N): ");
    scanf("%d", &should_test);
    if (should_test)
    {
        Hole ***test_board_link = (Hole ***)malloc(sizeof(Hole **) * board_size);
        createBoard(test_board_link);
        testLinkEdgeCases(test_board_link);
        // printf(WHITE_BG);
        makeSpace();
        // printf(RESET "\n");
        printf(WHITE_BG "\n CHECKED LINK PLACES\n" RESET);
        // printf(WHITE_BG);
        makeSpace();
        // printf(RESET);
        deleteBoard(test_board_link);
        // printf(RESET "\n");
    }
    printf("Test Win? : ");
    scanf("%d", &should_test);
    if (should_test)
    {
        Hole ***test_board_winr = (Hole ***)malloc(sizeof(Hole **) * board_size);
        createBoard(test_board_winr);
        Hole ***test_board_winb = (Hole ***)malloc(sizeof(Hole **) * board_size);
        createBoard(test_board_winb);
        testWinCases(test_board_winr,test_board_winb); // actually only tests for board size 6.
        // printf(WHITE_BG);
        makeSpace();
        // printf(RESET "\n");
        printf(WHITE_BG "\n CHECKED WIN\n" RESET);
        // printf(WHITE_BG);
        makeSpace();
        // printf(RESET);
        //deleteBoard(test_board_win);
        printf(RESET "\n");
    }
    printf(WHITE_BG "TESTED EVERYTHING HOPEFULLY. Continue to game." RESET);
    return 1;
}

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