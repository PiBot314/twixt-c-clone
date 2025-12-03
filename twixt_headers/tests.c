#include <stdio.h>
#include <stdlib.h>

#include "twixt.h"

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