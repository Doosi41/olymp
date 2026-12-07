// acmp №141 · Дерево
// https://acmp.ru/index.asp?main=task&id_task=141
// Сложность: 42%
//
// Примеры:
//   3 / 0 1 0 / 1 0 1 / 0 1 0 → YES

#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<vector<int>> adjacent(n);
    int edges = 0;
    for (int vertex = 0; vertex < n; ++vertex) {
        for (int neighbor = 0; neighbor < n; ++neighbor) {
            int edge;
            cin >> edge;
            if (edge == 1) {
                adjacent[vertex].push_back(neighbor);
                edges += vertex < neighbor;
            }
        }
    }

    if (edges != n - 1) {
        cout << "NO\n";
        return 0;
    }

    // With n - 1 edges, checking connectivity is enough.
    vector<bool> visited(n, false);
    vector<int> pending{0};
    visited[0] = true;
    int reached = 0;
    while (!pending.empty()) {
        int vertex = pending.back();
        pending.pop_back();
        ++reached;
        for (int neighbor : adjacent[vertex]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                pending.push_back(neighbor);
            }
        }
    }

    cout << (reached == n ? "YES" : "NO") << '\n';
}
