#include <iostream>
#include <vector>
#include <limits>
#include <cctype>

using namespace std;

void printBoard(const vector<char>& board) {
    cout << "\n";
    for (int row = 0; row < 3; ++row) {
        int i = row * 3;
        cout << " " << board[i] << " | " << board[i + 1] << " | " << board[i + 2] << " \n";
        if (row < 2) {
            cout << "---+---+---\n";
        }
    }
    cout << "\n";
}

bool checkWin(const vector<char>& board, char player) {
    const int winLines[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // Rows
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // Columns
        {0, 4, 8}, {2, 4, 6}            // Diagonals
    };

    for (const auto& line : winLines) {
        if (board[line[0]] == player &&
            board[line[1]] == player &&
            board[line[2]] == player) {
            return true;
        }
    }
    return false;
}

bool isBoardFull(const vector<char>& board) {
    for (char cell : board) {
        if (cell != 'X' && cell != 'O') {
            return false;
        }
    }
    return true;
}

int getValidMove(const vector<char>& board, char currentPlayer) {
    int choice = 0;
    while (true) {
        cout << "Player " << currentPlayer << ", enter a square (1-9): ";
        if (cin >> choice && choice >= 1 && choice <= 9) {
            char cell = board[choice - 1];
            if (cell != 'X' && cell != 'O') {
                return choice - 1;
            }
            cout << "That square is already taken. Try again.\n";
        } else {
            cout << "Invalid input. Please enter a number from 1 to 9.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

int main() {
    char playAgain = 'y';

    cout << "=== Tic-Tac-Toe ===\n";

    while (tolower(static_cast<unsigned char>(playAgain)) == 'y') {
        vector<char> board = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
        char currentPlayer = 'X';
        bool gameOver = false;

        while (!gameOver) {
            printBoard(board);
            int index = getValidMove(board, currentPlayer);
            board[index] = currentPlayer;

            if (checkWin(board, currentPlayer)) {
                printBoard(board);
                cout << "Player " << currentPlayer << " wins!\n";
                gameOver = true;
            } else if (isBoardFull(board)) {
                printBoard(board);
                cout << "It's a draw!\n";
                gameOver = true;
            } else {
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        cout << "Play again? (y/n): ";
        cin >> playAgain;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Thanks for playing!\n";
    return 0;
}
