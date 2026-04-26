#include <iostream>
using namespace std;

// '_' = empty, 'X' = human, 'O' = computer
char board[3][3];

// Fill the board with empty cells
void initBoard() {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            board[r][c] = '_';
}

// Print the board to the screen
void printBoard() {
    cout << "\n  1 2 3\n";
    for (int r = 0; r < 3; r++) {
        cout << r + 1 << " ";
        for (int c = 0; c < 3; c++)
            cout << board[r][c] << " ";
        cout << "\n";
    }
    cout << "\n";
}

// Check if there are any empty cells left
bool movesLeft() {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (board[r][c] == '_')
                return true;
    return false;
}

// Check who won, X -> human won, O -> computer won, _ -> no winner yet.
char checkWinner() {
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != '_')
            return board[i][0];
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != '_')
            return board[0][i];
    }
    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != '_')
        return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != '_')
        return board[0][2];

    return '_'; // No winner
}

// The Minimax algorithm.
//
// isComputerTurn = true  means the computer is playing (wants to maximize score)
// isComputerTurn = false means the human is playing   (wants to minimize score)
//
// The computer ('O') winning gives score +10
// The human ('X') winning gives score -10
// A draw gives score 0
//
// The algorithm tries every possible move, scores it recursively,
// and returns the best score it finds.
int minimax(bool isComputerTurn) {
    char winner = checkWinner();

    // If someone won or the board is full, return the score
    if (winner == 'O') return +10;
    if (winner == 'X') return -10;
    if (!movesLeft())  return 0;

    if (isComputerTurn) {
        // Computer wants the highest score possible
        int best = -100;
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                if (board[r][c] == '_') {
                    board[r][c] = 'O';              // Try this move
                    int score = minimax(false);
                    best = max(best, score);
                    board[r][c] = '_';              // Undo the move
                }
            }
        }
        return best;
    }
    else {
        // Human wants the lowest score possible
        int best = +100;
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                if (board[r][c] == '_') {
                    board[r][c] = 'X';              // Try this move
                    int score = minimax(true);
                    best = min(best, score);
                    board[r][c] = '_';              // Undo the move
                }
            }
        }
        return best;
    }
}

// Find and play the best move for the computer
void computerMove() {
    int bestScore = -100;
    int bestRow = -1, bestCol = -1;

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[r][c] == '_') {
                board[r][c] = 'O';
                int score = minimax(false);
                board[r][c] = '_';

                if (score > bestScore) {
                    bestScore = score;
                    bestRow = r;
                    bestCol = c;
                }
            }
        }
    }

    board[bestRow][bestCol] = 'O';
    cout << "Computer played at row " << bestRow + 1 << ", col " << bestCol + 1 << "\n";
}

// Ask the human for a move and validate the input
void humanMove() {
    int row, col;
    while (true) {
        cout << "Your move - enter row and col (1-3): ";
        cin >> row >> col;
        row--; col--;  // Convert to 0-indexed

        if (row < 0 || row > 2 || col < 0 || col > 2)
            cout << "Invalid input! Enter numbers between 1 and 3\n";
        else if (board[row][col] != '_')
            cout << "That cell is already taken\n";
        else {
            board[row][col] = 'X';
            break;
        }
    }
}

int main() {
    initBoard();

    cout << "=== Tic Tac Toe ===\n";
    cout << "You are X, Computer is O\n";
    printBoard();

    while (true) {
        // Human's turn
        humanMove();
        printBoard();
        if (checkWinner() == 'X') {
            cout << "You win\n"; 
            break; 
        }
        if (!movesLeft()) { 
            cout << "It's a draw\n"; 
            break; 
        }

        // Computer's turn
        computerMove();
        printBoard();
        if (checkWinner() == 'O') { 
            cout << "Computer wins\n"; 
            break; 
        }
        if (!movesLeft()) { 
            cout << "It's a draw\n"; 
            break; 
        }
    }

    return 0;
}