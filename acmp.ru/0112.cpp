// acmp №112 · Армия
// https://acmp.ru/index.asp?main=task&id_task=112
// Сложность: 58%
//
// Примеры:
//   3 3 / 1 2 3 / 2 1 3 / 3 2 1 → 4
//   5 2 / 1 5 2 4 3 / 2 3 1 5 4 → 7

#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, rows;
    cin >> n >> rows;
    long long answer = 0;
    for (int row = 0; row < rows; ++row) {
        vector<int> tree(n + 1);
        for (int i = 0; i < n; ++i) {
            int height;
            cin >> height;
            int shorter = 0;
            for (int j = height; j > 0; j -= j & -j) {
                shorter += tree[j];
            }
            answer += i - shorter;
            for (int j = height; j <= n; j += j & -j) {
                ++tree[j];
            }
        }
    }
    cout << answer << '\n';
}
