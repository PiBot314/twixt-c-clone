//An old version of dses

#include <stdio.h>
#include <stdlib.h>

#define CYAN    "\x1b[36m"
#define RED     "\x1b[31m"
#define WHITE_BG "\x1b[47m"
#define RESET   "\x1b[0m" // MUST be used to reset the color

int board_size = 12;
int debugging = 0;

typedef struct Hole{
    int x,y;
    char color; //x for Red, w for white, "b" for blank
    char rLink; // \ for left up up, / for right up up
    char dLink; // \ for down right right /up right right
    int* linkedHoles; 
} Hole;

//each element can be r, b, w, r/, r\, r<, r>, b/, 
int makeSpace(){
    for (int i = 0; i<board_size*4+1; i++) printf("- ");
    printf("\n");
    return 1;
}

Hole*** createBoard(Hole*** board){
    if (debugging) printf("HIIIII");
    for (int i=0; i<board_size; i++){
        if (debugging) printf("\ny = %d | ", i);
        *(board+i) = (Hole**) malloc(sizeof(Hole*)*board_size);
        for (int j=0; j<board_size; j++){
            if (debugging) printf("x = %d", j);
            Hole* elem = (Hole*) malloc(sizeof(Hole));
            elem->color = 'w';
            elem->rLink = '-';
            elem->dLink = '-';
            elem->x = j;
            elem->y = i;
            int* linkedHoles = (int*) malloc(sizeof(int)*8);
            for (int i=0; i<8; i++) linkedHoles[i]=0;
            elem->linkedHoles = linkedHoles; 
            *(*(board+i)+j) = elem;
        }
    }

    printf("this executed\n");
    
    return board;
}

int displayBoard(Hole*** board){
    printf("0  | ");
    for (int i=0; i<2*board_size-1; i++){
        if (i%2==1){
            printf("   ");
        }
        else{
            printf(" %c ", 'A'+i/2);
        }
    }
    printf("\n");
    for (int y=0; y<(2*board_size-1); y++){
        if (y%2==1){
            printf("0  | ");
            for(int x=0; x<board_size; x++){
                printf(" %c ", board[y/2][x]->dLink);
                printf("   ");
            }
        }
        else{
            if (y/2+1<10) printf("%d  | ", y/2+1);
            else printf("%d | ", y/2+1);
            for(int x=0; x<board_size; x++){
                if (board[y/2][x]->color=='r') printf(RED WHITE_BG " r " RESET);
                else if (board[y/2][x]->color=='b') printf(CYAN WHITE_BG" b " RESET);
                else printf(" o ");
                //printf(" %c ", board[y/2][x]->color);
                printf(" %c ", board[y/2][x]->rLink);
            }
        }
        
        printf("\n");
    }
    return 0;
}

int pegAllowed(int x, int y, Hole*** board, char color){
    if ((x<=-1)||(y<=-1)||(x>=board_size)||(y>=board_size)){
        printf("Out of Bounds!");
        return 0;
    }
    else if (board[y][x]->color != 'w'){
        printf("There is already a peg there!\n");
        return 0;
    }
    else if (x>board_size-1){
        printf("x input outside of board!\n");
        return 0;
    }
    else if (y>board_size-1){
        printf("y input outside of board!\n");
        return 0;
    }
    else if((color=='r')&&((x==0)||(x==board_size-1))){
        printf("Red cannot go on left and right columns!!!!\n");
        return 0;
    }
    else if((color=='b')&&((y==0)||(y==board_size-1))){
        printf("Blue cannot go on top and bottom row!!!\n");
        return 0;
    }
    
    //else if () x in restricted color zone, y in restricted color zone, do so
    else return 1;
}

int checkPlaceLinkOLD_SEG(int x, int y, Hole*** board, char color){
    if (x>=2){ //checking if L AND LL available
        printf("x>=2\n");
        if (y>=2){ //Checking if UU AND U available (LUU LLU)
            printf("y>=2\n");
            printf("HI");
            if (board[y-1][x-2]->color == color){ //LLU
if (debugging) printf("\n LLU FOUND\n");
                if (board[y-1][x-1]->dLink == '-'){
                    board[y-1][x-1]->dLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
            else if (debugging) printf("NO color match for LLU");
            if (board[y-2][x-1]->color == color){ //LUU
if (debugging) printf("\n LUU FOUND\n");
                if (board[y-1][x-1]->rLink == '-'){
                    board[y-1][x-1]->rLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
            else if (debugging) printf("NO color match for LUU");
        }
        else if(y==1){ //CHECKING IF ONLY (LL)U is available
            if (board[y-1][x-2]->color == color){ //LLU
if (debugging) printf("\n LLU FOUND");
                if (board[y-1][x-1]->dLink == '-'){
                    board[y-1][x-1]->dLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
            else if (debugging) printf("NO color match for LLU (y==1)");
        } //CHECKED UP NOW CHECKING DOWN
        
        if (y<=board_size-3){ //checking if DD and D available
            if (board[y+1][x-2]->color == color){ //LLD
if (debugging) printf("\n LLD FOUND\n");
                if (board[y][x-1]->dLink == '-'){
                    board[y][x-1]->dLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
            else if (debugging) printf("NO color match for LLD");
            if (board[y+2][x-1]->color == color){ //LDD
if (debugging) printf("\n LDD FOUND\n");
                if (board[y+1][x-1]->rLink == '-'){
                    board[y+1][x-1]->rLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }    
            else if (debugging) printf("NO color match for LDD");        
        }
        else if (y==board_size-2){ //checking if D is available
            if (board[y+1][x-2]->color == color){ //LLD
if (debugging) printf("\n LLD FOUND\n");
                if (board[y][x-1]->dLink == '-'){
                    board[y][x-1]->dLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
            else if (debugging) printf("NO color match for LLD (y==bs-2)");
        }
    }
    else if(x==1){ //CHECKING IF ONLY L (LUU AND LDD) is available
        if (y>=2){ //IF LUU available
            if (board[y-2][x-1]->color == color){
if (debugging) printf("\n LUU FOUND\n");
                if (board[y-1][x-1]->rLink == '-'){
                    board[y-1][x-1]->rLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
        }
        if (y<=board_size-3){
            if (board[y+1][x-2]->color == color){ //LLD
if (debugging) printf("\n LLD FOUND\n");
                if (board[y][x-1]->dLink == '-'){
                    board[y][x-1]->dLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
        }

    }

    if (x<=board_size-3){ //CHECKING IF RR and R is available
        if (y>=2){ //Checking if UU AND U available (RUU RRU)
            if (board[y-1][x+2]->color == color){ //RRU
if (debugging) printf("\n RRU FOUND\n");
                if (board[y-1][x+1]->dLink == '-'){
                    board[y-1][x+1]->dLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
            if (board[y-2][x+1]->color == color){ //RUU
if (debugging) printf("\n RUU FOUND\n");
                if (board[y-1][x]->rLink == '-'){
                    board[y-1][x]->rLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
        }
        else if(y==1){ //CHECKING IF ONLY (RR)U is available
            if (board[y-1][x+2]->color == color){ //RRU
if (debugging) printf("\n RRU FOUND");
                if (board[y-1][x+1]->dLink == '-'){
                    board[y-1][x+1]->dLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
        } //CHECKED UP NOW CHECKING DOWN
        if (y<=board_size-3){ //checking if DD and D available
            if (board[y+1][x+2]->color == color){ //RRD
if (debugging) printf("\n RRD FOUND\n");
                if (board[y][x+1]->dLink == '-'){
                    board[y][x+1]->dLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
            if (board[y+2][x+1]->color == color){ //RDD
if (debugging) printf("\n RDD FOUND\n");
                if (board[y+1][x]->rLink == '-'){
                    board[y+1][x]->rLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }            
        }
        else if (y==board_size-2){ //checking if D is available
            if (board[y+1][x+2]->color == color){ //RRD
if (debugging) printf("\n RRD FOUND\n");
                if (board[y][x+1]->dLink == '-'){
                    board[y][x+1]->dLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
            }
        }
    }
    else if (x<=board_size-2){ //CHECKING IF ONLY R is available (RDD/RUU)
        if (board[y+2][x+1]->color == color){ //RDD
if (debugging) printf("\n RDD FOUND\n");
                if (board[y+1][x]->rLink == '-'){
                    board[y+1][x]->rLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
        }
        if (board[y-2][x+1]->color == color){ //RUU
if (debugging) printf("\n RUU FOUND\n");
                if (board[y-1][x]->rLink == '-'){
                    board[y-1][x]->rLink = '\\';
                }
                else{
if (debugging) printf("\nTHERE'S ALREADY A LINK THERE NOOO\n");
                }
    }
    }
    return 1;
}

int checkPlaceLink(int x, int y, Hole*** board, char color){
    //Check L
    if (x>=1){ //checking for 1 L
        if ((y>=2)&&(board[y-2][x-1]->color == color)){ //1 L with 2 U
            if (debugging) printf("LUU w/ color match\n");
            board[y][x]->linkedHoles[0] = 1;
            board[y-1][x-1]->rLink = '\\';
        }
        if ((x>=2)&&(y>=1)&&(board[y-1][x-2]->color == color)){ //2L w/ 1 U
            if (debugging) printf("LLU w/ color match\n");
            board[y][x]->linkedHoles[1] = 1;
            board[y-1][x-1]->dLink = '\\';
        }
        if ((y<=board_size-3)&&(board[y+2][x-1]->color == color)){ //1 L with 2 D
            if (debugging) printf("LDD w/ color match\n");
            board[y][x]->linkedHoles[2] = 1;
            board[y+1][x-1]->rLink = '/';
        }
        if ((x>=2)&&(y<=board_size-2)&&(board[y+1][x-2]->color == color)){ //2L w/ 1 D
            board[y][x]->linkedHoles[3] = 1;
            if (debugging) printf("LLD w/ color match\n");
            board[y][x-1]->dLink = '/';
        }
    }
    if (x<=board_size-2){ //checking for 1 R
        if ((y>=2)&&(board[y-2][x+1]->color == color)){ //1 R with 2 U
            board[y][x]->linkedHoles[4] = 1;
            if (debugging) printf("RUU w/ color match\n");
            board[y-1][x]->rLink = '/';
        }
        if ((x<=board_size-3)&&(y>=1)&&(board[y-1][x+2]->color == color)){ //2R w/ 1 U
            board[y][x]->linkedHoles[5] = 1;
            if (debugging) printf("RRU w/ color match\n");
            board[y-1][x+1]->dLink = '/';
        }
        if ((y<=board_size-3)&&(board[y+2][x+1]->color == color)){ //1 R with 2 D
            board[y][x]->linkedHoles[6] = 1;
            if (debugging) printf("RDD w/ color match\n");
            board[y+1][x]->rLink = '\\';
        }
        if ((x<=board_size-3)&&(y<=board_size-2)&&(board[y+1][x+2]->color == color)){ //2R w/ 1 D
            board[y][x]->linkedHoles[7] = 1;
            if (debugging) printf("RRD w/ color match\n");
            board[y][x+1]->dLink = '\\';
        }
    }
}

int placePeg(Hole*** board, int x, int y, char PlayerColor){ //TO DO... CHECK LINKS
    x = x-1;
    y = y-1;

    if (pegAllowed(x, y, board, PlayerColor)){
        board[y][x]->color = PlayerColor;
if (debugging) printf("peg placed\n");
        checkPlaceLink(x,y, board, PlayerColor);
        // if (LinkPossible){
        //     placeLink
        // }
        return 1;
    }
    else{
        return 0;
    }
}

int testAllEdgeCases(Hole*** board, int checkPegPlacement){
    makeSpace();
    if (checkPegPlacement){
        printf("Checking Out of bounds\n");
        placePeg(board, 0, 1, 'b');
        placePeg(board, 1, 0, 'b');
        placePeg(board, 1, 7, 'b');
        placePeg(board, 7, 1, 'b');
        printf("Checking RED Corners\n");
        placePeg(board, 1,1, 'r'); //Left Top Corner
        placePeg(board, 1,board_size, 'r'); //Left Bottom Corner
        placePeg(board, board_size,1, 'r'); //Right Top Corner
        placePeg(board, board_size,board_size, 'r'); //Right Bottom Corner
        printf("Checking BLUE Corners\n");
        placePeg(board, 1,1, 'b'); //Left Top Corner
        placePeg(board, 1,board_size, 'b'); //Left Bottom Corner
        placePeg(board, board_size,1, 'b'); //Right Top Corner
        placePeg(board, board_size,board_size, 'b'); //Right Bottom Corner
        printf("Checking Blue Edges\n");
        placePeg(board, board_size/2,board_size, 'b'); //Bottom Edge
        placePeg(board, 1,board_size/2, 'b'); //Left Edge
        placePeg(board, board_size,board_size/2, 'b'); //Right Edge
        placePeg(board, board_size/2,1, 'b'); //Top Edge
        printf("Checking RED Edges\n");
        placePeg(board, board_size/2+1,board_size, 'r'); //Bottom Edge
        placePeg(board, 1,board_size/2+1, 'r'); //Left Edge
        placePeg(board, board_size,board_size/2+1, 'r'); //Right Edge
        placePeg(board, board_size/2+1,1, 'r'); //Top Edge
        makeSpace();
        displayBoard(board);
        makeSpace();
        printf("Checking Blue Normal Locn\n");
        placePeg(board, 3,4, 'b');
        printf("Checking Red Normal Locn\n");
        placePeg(board, 4,3, 'r');
        printf("Checking Blue Overwrite Attempt\n");
        placePeg(board, 4,3, 'b');
        placePeg(board, 3,4, 'b');
        placePeg(board, 3,4, 'r');
        printf("Checking Red Overwrite Attempt\n");
        placePeg(board, 3,4, 'r');
        placePeg(board, 4,3, 'r');
        placePeg(board, 4,3, 'b');
        makeSpace();
        displayBoard(board);
        makeSpace();
    }
    makeSpace();
    return 1;
}

int cire(Hole*** board,Hole* elem, int needX){ //checkIfReachesEnd
    //basically check everything and return x if needX = 1 return y if needX = 0if
    
    
}

int main(){
if (debugging) printf("STARTED\n");
if (debugging) printf("Created 1 elem\n");
    Hole*** board = (Hole***) malloc(sizeof(Hole**)*board_size); 
if (debugging) printf("created boar\n");
    board = createBoard(board);
if (debugging) {
    printf("\ncreated board w/ fn\n");
    testAllEdgeCases(board,1);
    printf("\n5,5 peg\n");
    placePeg(board, 5,5,'b');
    printf("\n 2,2 peg\n");    
    placePeg(board,2,2,'r');
    displayBoard(board);
}
    int won=0;
    while (won==0){
        won = playerTurn(board, 'r');
        if (won==-1){
            makeSpace();
            printf(RED WHITE_BG "RED has WON!!!!" RESET);
            break;
            //winFlavor('r');
        }
        else{
            won = playerTurn(board,'b');
            if (won==1){
                makeSpace();
                printf(CYAN WHITE_BG "BLUE has WON!!!" RESET);
                //winFlavor('b');
                break;
            } 
        }
    }
    makeSpace();
    printf(WHITE_BG "Game Has Ended. Goodbye :)" RESET);
    for (int i=0; i<board_size; i++){
        for (int j=0; j<board_size; j++){
            free(board[i][j]->linkedHoles);
            free(board[i][j]);
        }
        free(board[i]);
    }
    free(board);
}