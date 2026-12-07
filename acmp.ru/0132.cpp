// acmp №132 · Алгоритм Дейкстры
// https://acmp.ru/index.asp?main=task&id_task=132
// Сложность: 47%
//
// Примеры:
//   3 2 1 / 0 1 1 / 4 0 1 / 2 1 0 → 3

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, start, goal;
    cin >> n >> start >> goal;
    --start;
    --goal;

    vector<vector<int>> weights(n, vector<int>(n));
    for (auto& row : weights) {
        for (int& weight : row) {
            cin >> weight;
        }
    }

    constexpr int infinity = 1'000'000;
    vector<int> distance(n, infinity);
    vector<bool> settled(n, false);
    distance[start] = 0;
    for (int step = 0; step < n; ++step) {
        int nearest = -1;
        for (int vertex = 0; vertex < n; ++vertex) {
            if (!settled[vertex] && (nearest == -1 || distance[vertex] < distance[nearest])) {
                nearest = vertex;
            }
        }

        if (distance[nearest] == infinity || nearest == goal) {
            break;
        }

        settled[nearest] = true;
        for (int neighbor = 0; neighbor < n; ++neighbor) {
            int weight = weights[nearest][neighbor];
            if (weight >= 0) {
                distance[neighbor] = min(distance[neighbor], distance[nearest] + weight);
            }
        }
    }

    cout << (distance[goal] == infinity ? -1 : distance[goal]) << '\n';
}
