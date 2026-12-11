// acmp №137 · Существование пути
// https://acmp.ru/index.asp?main=task&id_task=137
// Сложность: 65%
//
// Примеры:
//   5 / 0 1 2 0 0 / 1 0 3 0 0 / 2 3 0 0 0 / 0 0 0 0 -1 / 0 0 0 -1 0 → 1 1 1 0 0 / 1 1 1 0 0 / 1 1 1 0 0 / 0 0 0 2 2 / 0 0 0 2 2

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;
    constexpr int infinity = 1'000'000;
    vector<vector<int>> distance(n, vector<int>(n, infinity));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int weight;
            cin >> weight;
            if (i == j) {
                distance[i][j] = min(0, weight);
            } else if (weight != 0) {
                distance[i][j] = weight;
            }
        }
    }

    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (distance[i][k] != infinity && distance[k][j] != infinity) {
                    int via = max(-infinity, distance[i][k] + distance[k][j]);
                    distance[i][j] = min(distance[i][j], via);
                }
            }
        }
    }
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int kind = distance[i][j] == infinity ? 0 : 1;
            for (int k = 0; k < n && kind == 1; ++k) {
                if (distance[i][k] != infinity && distance[k][k] < 0
                        && distance[k][j] != infinity) {
                    kind = 2;
                }
            }
            cout << kind << (j + 1 == n ? '\n' : ' ');
        }
    }
}
