// acmp №129 · Табличка
// https://acmp.ru/index.asp?main=task&id_task=129
// Сложность: 51%
//
// Примеры:
//   2 3 / 0 0 1 / 1 0 0 → 1 1 0 / 0 1 1

#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

int main() {
    int rows, columns;
    cin >> rows >> columns;
    vector<vector<int>> distance(rows, vector<int>(columns, -1));
    queue<pair<int, int>> pending;

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            int value;
            cin >> value;
            if (value == 1) {
                distance[row][column] = 0;
                pending.emplace(row, column);
            }
        }
    }

    const pair<int, int> steps[] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    while (!pending.empty()) {
        auto [row, column] = pending.front();
        pending.pop();
        for (auto [dy, dx] : steps) {
            int y = row + dy;
            int x = column + dx;
            if (y >= 0 && y < rows && x >= 0 && x < columns && distance[y][x] == -1) {
                distance[y][x] = distance[row][column] + 1;
                pending.emplace(y, x);
            }
        }
    }

    for (const auto& row : distance) {
        for (int column = 0; column < columns; ++column) {
            if (column > 0) {
                cout << ' ';
            }
            cout << row[column];
        }
        cout << '\n';
    }
}
