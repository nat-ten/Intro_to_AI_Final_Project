#include <stdio.h>
#include <stdlib.h>

struct board {
    int grid[3][3];
};

enum state {
    EMPTY = 0,
    X = -1,   // human
    O = 1     // AI
};

enum turn {
    PLAYER = -1,
    COM = 1
};

void initBoard(struct board* board);
void gameLoop(struct board* board);
void playerTurn(struct board* board);
void COMTurn(struct board* board);
int setSquare(struct board* board, int pos, int state);
int validMove(struct board* board, int pos, int state);
int minimax(struct board* board, int is_max);
int endGame(struct board* board);
int isDraw(struct board* board);
void printBoard(struct board* board);

int main() {
    struct board* board = malloc(sizeof(struct board));
    int turn = PLAYER;
    initBoard(board);
    gameLoop(board);
}

void initBoard(struct board* board) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board->grid[i][j] = EMPTY;
        }
    }
}

void gameLoop(struct board* board) {
    while (1) {
        playerTurn(board);
        if (endGame(board) == -1) {
            printf("Player wins\n");
            exit(EXIT_SUCCESS);
        }
        if (isDraw(board)) {
            printf("Draw\n");
            exit(EXIT_SUCCESS);
        }
        COMTurn(board);
        if (endGame(board) == 1) {
            printf("COM wins\n");
            exit(EXIT_SUCCESS);
        }
    }
}

void COMTurn(struct board* b) {
    int best_score = -10000;
    int best_row = -1;
    int best_col = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (b->grid[i][j] == EMPTY) { //check all empty squares
                int pos = (i * 3) + j; //get position of square
                setSquare(b, pos, O); //set square to O
                int score = minimax(b, 0);
                setSquare(b, pos, EMPTY); //change square back to empty
                if (score > best_score) { //if score is greater than previous best score
                    best_score = score; //set new best score
                    best_row = i; //set positions of new best move
                    best_col = j;
                }
            }
        }
    }

    int pos = (best_row * 3) + best_col;
    setSquare(b, pos, O); //best move
    printBoard(b);
}

int minimax(struct board* b, int is_max) {
    int result = endGame(b); //check if game ended
    if (result == 1) { //if player wins
        return 10;
    }
    if (result == -1) { //if ai wins
        return -10;
    }

    if (isDraw(b)) {
        return 0;
    }

    if (is_max) { //max
        int best_score = -10000;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (b->grid[i][j] == EMPTY) { //check all empty squares
                    int pos = (i * 3) + j;
                    setSquare(b, pos, O); //set square to O
                    int score = minimax(b, 0);
                    setSquare(b, pos, EMPTY); //set square back to empty

                    if (score > best_score) //check if score is greater than best score
                        best_score = score;
                }
            }
        }
        return best_score;
    }
    else { //min
        int best_score = 10000;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (b->grid[i][j] == EMPTY) {
                    int pos = (i * 3) + j;
                    setSquare(b, pos, X);
                    int score = minimax(b, 1);
                    setSquare(b, pos, EMPTY);
                    if (score < best_score) //check if score is less than best score
                        best_score = score;
                }
            }
        }
        return best_score;
    }
}

void playerTurn(struct board* b) {
    int position;
    while (1) { //loop until valid input
        scanf("%d", &position);
        printf("%d\n", position);
        if (setSquare(b, position - 1, X)) {
            printBoard(b);
            break;
        }
    }
}

int validMove(struct board* b, int pos, int state) {
    if (pos < 0 || pos > 8) {
        return 0;
    }

    int x = pos / 3;
    int y = pos % 3;

    if (state == EMPTY) { //changing a square to empty is never invalid
        return 1;
    }

    if (b->grid[x][y] != EMPTY) {
        return 0;
    }

    return 1;
}

int setSquare(struct board* b, int pos, int state) {
    int valid = validMove(b, pos, state);
    if (!valid) {
        return 0;
    }

    //convert whole number to 2d array index
    int x = pos / 3;
    int y = pos % 3;
    b->grid[x][y] = state;
    return 1;
}

int endGame(struct board* b) {
    //check rows
    for (int i = 0; i < 3; i++) {
        int sum = b->grid[i][0] + b->grid[i][1] + b->grid[i][2];
        if (sum == 3) {
            return 1;
        }
        if (sum == -3) {
            return -1;
        }
    }

    //check columns
    for (int i = 0; i < 3; i++) {
        int sum = b->grid[0][i] + b->grid[1][i] + b->grid[2][i];
        if (sum == 3) {
            return 1;
        }
        if (sum == -3) {
            return -1;
        }
    }

    //check diagonals
    int diag1 = b->grid[0][0] + b->grid[1][1] + b->grid[2][2];
    int diag2 = b->grid[0][2] + b->grid[1][1] + b->grid[2][0];

    if (diag1 == 3 || diag2 == 3) {
        return 1;
    }
    if (diag1 == -3 || diag2 == -3) {
        return -1;
    }
    return 0;
}

int isDraw(struct board* b) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (b->grid[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

void printBoard(struct board* board) {
    printf("\n+---+---+---+\n");
    for (int i = 0; i < 3; i++) {
        printf("| ");
        for (int j = 0; j < 3; j++) {
            if (board->grid[i][j] == EMPTY)
                printf(" ");
            if (board->grid[i][j] == X)
                printf("X");
            if (board->grid[i][j] == O)
                printf("O");
            printf(" | ");
        }
        printf("\n+---+---+---+\n");
    }
}