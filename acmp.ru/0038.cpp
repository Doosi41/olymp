// acmp №38 · Игра - 2
// https://acmp.ru/index.asp?main=task&id_task=38
// Сложность: 45%
//
// Примеры:
//   4 / 3 2 5 4 → 1
//   6 / 5 5 5 5 5 5 → 0
//   9 / 2 1 3 2 9 1 2 3 1 → 2
//   10 / 2 5 3 12 4 6 13 7 1 3 → 1

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> values(n);
    for (int& value : values) {
        cin >> value;
    }

    // advantage[left][right] is the current player's best score difference.
    vector<vector<int>> advantage(n, vector<int>(n));
    for (int left = n - 1; left >= 0; --left) {
        advantage[left][left] = values[left];
        for (int right = left + 1; right < n; ++right) {
            advantage[left][right] = max(values[left] - advantage[left + 1][right],
                                         values[right] - advantage[left][right - 1]);
        }
    }

    int result = advantage[0][n - 1];
    if (result == 0) {
        cout << 0 << '\n';
    } else {
        cout << (result > 0 ? 1 : 2) << '\n';
    }
}
