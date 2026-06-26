#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

char board[3][3];
char currentPlayer;
int scoreX = 0, scoreO = 0, draws = 0;

void initializeBoard() {
    char num = '1';
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = num++;
    currentPlayer = 'X';
}

void displayBoard() {
    cout << "\n";
    cout << " X Score: " << scoreX
         << " | O/Computer Score: " << scoreO
         << " | Draws: " << draws << "\n\n";

    for (int i = 0; i < 3; i++) {
        cout << " ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        cout << "\n";
        if (i < 2) cout << "---|---|---\n";
    }
    cout << "\n";
}

bool placeMove(int choice) {
    if (choice < 1 || choice > 9) return false;

    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    if (board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = currentPlayer;
        return true;
    }
    return false;
}

bool checkWin() {
    for (int i = 0; i < 3; i++)
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return true;

    for (int i = 0; i < 3; i++)
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return true;

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) return true;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) return true;

    return false;
}

bool checkDraw() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return false;
    return true;
}

void switchPlayer() {
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
}

void computerMove() {
    int move;
    do {
        move = rand() % 9 + 1;
    } while (!placeMove(move));

    cout << "Computer chose position: " << move << "\n";
}

void playGame(int mode) {
    initializeBoard();
    bool gameOver = false;

    while (!gameOver) {
        displayBoard();

        if (mode == 2 && currentPlayer == 'O') {
            computerMove();
        } else {
            int choice;
            cout << "Player " << currentPlayer << ", enter position (1-9): ";
            cin >> choice;

            if (!placeMove(choice)) {
                cout << "Invalid move!\n";
                continue;
            }
        }

        if (checkWin()) {
            displayBoard();
            cout << "Player " << currentPlayer << " wins!\n";

            if (currentPlayer == 'X') scoreX++;
            else scoreO++;

            gameOver = true;
        } else if (checkDraw()) {
            displayBoard();
            cout << "Game Draw!\n";
            draws++;
            gameOver = true;
        } else {
            switchPlayer();
        }
    }
}

int main() {
    srand(time(0));

    int choice;
    char again;

    do {
        cout << "\n===== TIC TAC TOE =====\n";
        cout << "1. Player vs Player\n";
        cout << "2. Player vs Computer\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1 || choice == 2) {
            playGame(choice);

            cout << "Play again? (y/n): ";
            cin >> again;
        } else if (choice == 3) {
            break;
        } else {
            cout << "Invalid choice\n";
            again = 'y';
        }

    } while (again == 'y' || again == 'Y');

    cout << "Thanks for playing!\n";
    return 0;
}