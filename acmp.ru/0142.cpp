// acmp №142 · Минимальный каркас
// https://acmp.ru/index.asp?main=task&id_task=142
// Сложность: 53%
//
// Примеры:
//   3 3 / 1 2 1 / 2 3 2 / 3 1 3 → 3

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;

struct Edge {
    int from;
    int to;
    int weight;
};

int find_root(vector<int>& parent, int vertex) {
    if (vertex != parent[vertex]) {
        parent[vertex] = find_root(parent, parent[vertex]);
    }
    return parent[vertex];
}

int main() {
    int vertices, edge_count;
    cin >> vertices >> edge_count;
    vector<Edge> edges(edge_count);
    for (Edge& edge : edges) {
        cin >> edge.from >> edge.to >> edge.weight;
    }

    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.weight < b.weight;
    });

    vector<int> parent(vertices + 1);
    iota(parent.begin(), parent.end(), 0);
    int weight = 0;
    for (const Edge& edge : edges) {
        int from = find_root(parent, edge.from);
        int to = find_root(parent, edge.to);
        if (from != to) {
            parent[from] = to;
            weight += edge.weight;
        }
    }

    cout << weight << '\n';
}
