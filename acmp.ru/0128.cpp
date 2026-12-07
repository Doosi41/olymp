// acmp №128 · Один конь
// https://acmp.ru/index.asp?main=task&id_task=128
// Сложность: 41%
//
// Примеры:
//   5 / 1 1 / 3 1 → 2

#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

int main() {
    int n, start_x, start_y, goal_x, goal_y;
    cin >> n >> start_x >> start_y >> goal_x >> goal_y;

    const pair<int, int> moves[] = {
        {1, 2}, {1, -2}, {-1, 2}, {-1, -2},
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1}
    };

    vector<vector<int>> distance(n + 1, vector<int>(n + 1, -1));
    queue<pair<int, int>> pending;
    distance[start_x][start_y] = 0;
    pending.emplace(start_x, start_y);
    while (!pending.empty() && distance[goal_x][goal_y] == -1) {
        auto [x, y] = pending.front();
        pending.pop();
        for (auto [dx, dy] : moves) {
            int next_x = x + dx;
            int next_y = y + dy;
            if (1 <= next_x && next_x <= n && 1 <= next_y && next_y <= n
                    && distance[next_x][next_y] == -1) {
                distance[next_x][next_y] = distance[x][y] + 1;
                pending.emplace(next_x, next_y);
            }
        }
    }

    cout << distance[goal_x][goal_y] << '\n';
}
