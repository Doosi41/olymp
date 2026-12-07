// acmp №130 · Два коня
// https://acmp.ru/index.asp?main=task&id_task=130
// Сложность: 55%
//
// Примеры:
//   a1 a3 → 1

#include <array>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int square_id(const string& position) {
    return (position[1] - '1') * 8 + (position[0] - 'a');
}

int main() {
    string red, green;
    cin >> red >> green;
    int red_start = square_id(red);
    int green_start = square_id(green);

    const pair<int, int> steps[] = {
        {1, 2}, {1, -2}, {-1, 2}, {-1, -2},
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1}
    };
    array<vector<int>, 64> moves;
    for (int square = 0; square < 64; ++square) {
        for (auto [dx, dy] : steps) {
            int x = square % 8 + dx;
            int y = square / 8 + dy;
            if (x >= 0 && x < 8 && y >= 0 && y < 8) {
                moves[square].push_back(y * 8 + x);
            }
        }
    }

    array<array<int, 64>, 64> distance;
    for (auto& row : distance) {
        row.fill(-1);
    }
    queue<pair<int, int>> pending;
    distance[red_start][green_start] = 0;
    pending.emplace(red_start, green_start);

    while (!pending.empty()) {
        auto [first, second] = pending.front();
        pending.pop();
        if (first == second) {
            cout << distance[first][second] << '\n';
            return 0;
        }

        for (int next_first : moves[first]) {
            for (int next_second : moves[second]) {
                if (distance[next_first][next_second] == -1) {
                    distance[next_first][next_second] = distance[first][second] + 1;
                    pending.emplace(next_first, next_second);
                }
            }
        }
    }

    cout << -1 << '\n';
}
