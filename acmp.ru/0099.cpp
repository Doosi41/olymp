// acmp №99 · Лабиринт
// https://acmp.ru/index.asp?main=task&id_task=99
// Сложность: 55%
//
// Примеры:
//   3 3 3 / 1.. / oo. / ... / ooo / ..o / .oo / ooo / o.. / o.2 → 60

#include <array>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

int main() {
    int height, rows, columns;
    cin >> height >> rows >> columns;
    int cells_per_level = rows * columns;
    vector<string> maze(height * rows);
    int start = 0, goal = 0;

    for (int row = 0; row < height * rows; ++row) {
        cin >> maze[row];
        for (int column = 0; column < columns; ++column) {
            if (maze[row][column] == '1') {
                start = row * columns + column;
            }
            if (maze[row][column] == '2') {
                goal = row * columns + column;
            }
        }
    }

    const array<array<int, 3>, 5> moves{{
        {0, 0, 1}, {0, 0, -1}, {0, 1, 0}, {0, -1, 0}, {1, 0, 0}
    }};
    vector<int> distance(height * cells_per_level, -1);
    queue<int> pending;
    distance[start] = 0;
    pending.push(start);

    while (!pending.empty() && distance[goal] == -1) {
        int cell = pending.front();
        pending.pop();
        int level = cell / cells_per_level;
        int row = cell / columns % rows;
        int column = cell % columns;

        for (auto [dz, dy, dx] : moves) {
            int next_level = level + dz;
            int next_row = row + dy;
            int next_column = column + dx;
            if (next_level >= height || next_row < 0 || next_row >= rows
                    || next_column < 0 || next_column >= columns) {
                continue;
            }

            int flat_row = next_level * rows + next_row;
            int next_cell = flat_row * columns + next_column;
            char tile = maze[flat_row][next_column];
            if ((tile == '.' || tile == '1' || tile == '2') && distance[next_cell] == -1) {
                distance[next_cell] = distance[cell] + 1;
                pending.push(next_cell);
            }
        }
    }

    cout << 5 * distance[goal] << '\n';
}
