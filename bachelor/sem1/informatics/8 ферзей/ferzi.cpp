#include <clocale>
#include <cstdlib>
#include <iostream>
using namespace std;

const int boardSize = 8;
int queens[boardSize];  // queens[row] хранит столбец ферзя в этой строке

bool canPlace(int row, int col) {
    for (int previous = 0; previous < row; ++previous) {
        int distance = abs(col - queens[previous]);
        // На одной диагонали расстояния по вертикали и горизонтали равны.
        if (distance == 0 || distance == row - previous) {
            return false;
        }
    }
    return true;
}

bool placeQueens(int row) {
    if (row == boardSize) {
        return true;
    }

    for (int col = 0; col < boardSize; ++col) {
        if (canPlace(row, col)) {
            queens[row] = col;
            if (placeQueens(row + 1)) {
                return true;
            }
        }
    }
    return false;
}

void printBoard(int placed) {
    for (int row = 0; row < boardSize; ++row) {
        for (int col = 0; col < boardSize; ++col) {
            if (row < placed && queens[row] == col) {
                cout << "1 ";
            } else {
                cout << "# ";
            }
        }
        cout << '\n';
    }
    cout << '\n';
}

int main() {
    setlocale(LC_ALL, "");
    if (!placeQueens(0)) {
        return 0;
    }

    cout << "Пошаговое построение решения:\n\n";
    for (int row = 0; row < boardSize; ++row) {
        cout << "Шаг " << row + 1 << ": ферзь в строке " << row
             << ", столбец " << queens[row] << '\n';
        printBoard(row + 1);
    }

    cout << "Итоговое решение:\n";
    printBoard(boardSize);
    return 0;
}
