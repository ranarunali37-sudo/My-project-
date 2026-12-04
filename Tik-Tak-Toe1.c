#include <stdio.h>
#include <stdlib.h>

// Initialize the board with numbers 1 to 9
void initializeBoard(char board[3][3]) 
{
    char num = '1';
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = num++;
}

// Display the board
void displayBoard(char board[3][3]) 
{
    printf("\n");
    for (int i = 0; i < 3; i++) {
        printf(" %c | %c | %c ", board[i][0], board[i][1], board[i][2]);
        if (i < 2) printf("\n---|---|---\n");
    }
    printf("\n\n");
}

// Check if the current player has won
int checkWin(char board[3][3], char player) 
{
    for (int i = 0; i < 3; i++)
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) || 
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return 1;

    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) || 
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return 1;

    return 0;
}

// Check if a cell is already taken
int isTaken(char board[3][3], int choice) 
{
    char symbol = '0' + choice;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == symbol)
                return 0;
    return 1;
}

// Place player's symbol on the board
void placeMove(char board[3][3], int choice, char player) 
{
    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;
    board[row][col] = player;
}

// Check if board is full
int isFull(char board[3][3]) 
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] >= '1' && board[i][j] <= '9')
                return 0;
    return 1;
}

int main() 
{
    char board[3][3];
    int choice;
    char currentPlayer = 'X';

    initializeBoard(board);

    while (1) {
        displayBoard(board);
        printf("Player %c, choose a number (1-9): ", currentPlayer);
        scanf("%d", &choice);

        if (choice < 1 || choice > 9 || isTaken(board, choice)) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        placeMove(board, choice, currentPlayer);

        if (checkWin(board, currentPlayer)) {
            displayBoard(board);
            printf("Player %c wins!\n", currentPlayer);
            break;
        }

        if (isFull(board)) {
            displayBoard(board);
            printf("It's a draw!\n");
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
    return 0;
}