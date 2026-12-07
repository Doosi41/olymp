// acmp №96 · Винни-пух
// https://acmp.ru/index.asp?main=task&id_task=96
// Сложность: 41%
//
// Примеры:
//   1 1 / 1 1 → 1
//   3 3 / 2 3 → 4
//   5 5 / 2 3 → 18

#include <iostream>
#include <vector>

using namespace std;

int main() {
    int rows, columns, target_row, target_column;
    cin >> rows >> columns >> target_row >> target_column;

    // The marked border handles turns at the edge in the same way as visited cells.
    vector<vector<bool>> visited(rows + 2, vector<bool>(columns + 2, true));
    for (int row = 1; row <= rows; ++row) {
        for (int column = 1; column <= columns; ++column) {
            visited[row][column] = false;
        }
    }

    const int row_step[] = {0, 1, 0, -1};
    const int column_step[] = {1, 0, -1, 0};
    int row = 1, column = 1, direction = 0, berries = 1;
    while (row != target_row || column != target_column) {
        visited[row][column] = true;
        if (visited[row + row_step[direction]][column + column_step[direction]]) {
            direction = (direction + 1) % 4;
        }

        row += row_step[direction];
        column += column_step[direction];
        ++berries;
    }

    cout << berries << '\n';
}
