#include <iostream>
using namespace std;

int sudoku[9][9] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},

    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},

    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
};

// Check if we can put num at row, col
bool isSafe(int row, int col, int num) {

    // Check row
    for (int i = 0; i < 9; i++) {
        if (sudoku[row][i] == num)
            return false;
    }

    // Check column
    for (int i = 0; i < 9; i++) {
        if (sudoku[i][col] == num)
            return false;
    }

    // Find the starting position of 3x3 box
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    // Check 3x3 box
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (sudoku[startRow + i][startCol + j] == num)
                return false;
        }
    }

    return true;
}

// Solve Sudoku using backtracking
bool solveSudoku() {

    // Find an empty cell
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {

            if (sudoku[row][col] == 0) {

                // Try numbers 1 to 9
                for (int num = 1; num <= 9; num++) {

                    if (isSafe(row, col, num)) {

                        // Put number
                        sudoku[row][col] = num;

                        // Try to solve the remaining Sudoku
                        if (solveSudoku())
                            return true;

                        // If it doesn't work, remove the number
                        sudoku[row][col] = 0;
                    }
                }

                // No number worked
                return false;
            }
        }
    }

    // No empty cells means Sudoku is solved
    return true;
}

// Display Sudoku
void printSudoku() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            cout << sudoku[i][j] << " ";
        }
        cout << endl;
    }
}

int main() {

    cout << "Original Sudoku:\n";
    printSudoku();

    if (solveSudoku()) {
        cout << "\nSolved Sudoku:\n";
        printSudoku();
    }
    else {
        cout << "No solution exists.";
    }

    return 0;
}