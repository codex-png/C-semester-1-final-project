#include <stdio.h>

char board[3][3];

void initializeBoard();
void displayBoard();
int makeMove(char player, int r, int c);
char checkWinner();
int isFull();
void computerMove();

int main() {
    char winner = ' ';
    int row, col;

    initializeBoard();

    printf("TIC TAC TOE (Player X vs Computer O)\n");
    displayBoard();

    while (winner == ' ' && !isFull()) {

        printf("Player X, enter your move (row col): ");
        scanf("%d %d", &row, &col);

        if (!makeMove('X', row - 1, col - 1)) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        displayBoard();
        winner = checkWinner();
        if (winner != ' ' || isFull())
            break;

        printf("Computer (O) is making a move...\n");
        computerMove();
        displayBoard();

        winner = checkWinner();
    }

    if (winner == 'X')
        printf("Player X wins!\n");
    else if (winner == 'O')
        printf("Computer (O) wins!\n");
    else
        printf("It's a draw!\n");

    return 0;
}

void initializeBoard() {
    int i, j;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            board[i][j] = ' ';
}

void displayBoard() {
    int i;
    printf("\n");
    for (i = 0; i < 3; i++) {
        printf(" %c | %c | %c ", board[i][0], board[i][1], board[i][2]);
        if (i != 2)
            printf("\n---|---|---\n");
    }
    printf("\n\n");
}

int makeMove(char player, int r, int c) {
    if (r >= 0 && r < 3 && c >= 0 && c < 3 && board[r][c] == ' ') {
        board[r][c] = player;
        return 1;
    }
    return 0;
}

char checkWinner() {
    int i;

    for (i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ')
            return board[i][0];

        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ')
            return board[0][i];
    }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ')
        return board[0][0];

    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ')
        return board[0][2];

    return ' ';
}

int isFull() {
    int i, j;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            if (board[i][j] == ' ')
                return 0;
    return 1;
}

void computerMove() {
    int i, j;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            if (board[i][j] == ' ') {
                board[i][j] = 'O';
                if (checkWinner() == 'O')
                    return;
                board[i][j] = ' ';
            }

    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            if (board[i][j] == ' ') {
                board[i][j] = 'X';
                if (checkWinner() == 'X') {
                    board[i][j] = 'O';
                    return;
                }
                board[i][j] = ' ';
            }

    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            if (board[i][j] == ' ') {
                board[i][j] = 'O';
                return;
            }
}
