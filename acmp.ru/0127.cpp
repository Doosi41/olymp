// acmp №127 · Путь
// https://acmp.ru/index.asp?main=task&id_task=127
// Сложность: 40%
//
// Примеры:
//   5 / 0 1 0 0 1 / 1 0 1 0 0 / 0 1 0 0 0 / 0 0 0 0 0 / 1 0 0 0 0 / 3 5 → 3

#include <iostream>
#include <queue>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<vector<int>> adjacent(n);
    for (int vertex = 0; vertex < n; ++vertex) {
        for (int neighbor = 0; neighbor < n; ++neighbor) {
            int edge;
            cin >> edge;
            if (edge == 1) {
                adjacent[vertex].push_back(neighbor);
            }
        }
    }

    int start, goal;
    cin >> start >> goal;
    --start;
    --goal;

    vector<int> distance(n, -1);
    queue<int> pending;
    distance[start] = 0;
    pending.push(start);
    while (!pending.empty() && distance[goal] == -1) {
        int vertex = pending.front();
        pending.pop();
        for (int neighbor : adjacent[vertex]) {
            if (distance[neighbor] == -1) {
                distance[neighbor] = distance[vertex] + 1;
                pending.push(neighbor);
            }
        }
    }

    cout << distance[goal] << '\n';
}
