// acmp №215 · Водостоки
// https://acmp.ru/index.asp?main=task&id_task=215
// Сложность: 55%
//
// Примеры:
//   4 5 / 1 2 3 1 10 / 1 4 3 10 10 / 1 5 5 5 5 / 6 6 6 6 6 → 2

#include <iostream>
#include <utility>
#include <vector>

using namespace std;

int main() {
    int rows, columns;
    cin >> rows >> columns;
    vector<vector<int>> height(rows, vector<int>(columns));
    for (auto& row : height) {
        for (int& cell : row) {
            cin >> cell;
        }
    }

    const pair<int, int> directions[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    vector<vector<bool>> seen(rows, vector<bool>(columns));
    int drains = 0;
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (seen[row][column]) {
                continue;
            }

            int level = height[row][column];
            bool has_outlet = false;
            vector<pair<int, int>> pending{{row, column}};
            seen[row][column] = true;
            while (!pending.empty()) {
                auto [y, x] = pending.back();
                pending.pop_back();
                for (auto [dy, dx] : directions) {
                    int ny = y + dy, nx = x + dx;
                    if (ny < 0 || ny >= rows || nx < 0 || nx >= columns) {
                        continue;
                    }
                    int neighbor = height[ny][nx];
                    has_outlet = has_outlet || neighbor < level;
                    if (neighbor == level && !seen[ny][nx]) {
                        seen[ny][nx] = true;
                        pending.emplace_back(ny, nx);
                    }
                }
            }
            if (!has_outlet) {
                ++drains;
            }
        }
    }
    cout << drains << '\n';
}
