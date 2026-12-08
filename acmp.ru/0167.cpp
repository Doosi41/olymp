// acmp №167 · Количество треугольников
// https://acmp.ru/index.asp?main=task&id_task=167
// Сложность: 51%
//
// Примеры:
//   1 → 1
//   2 → 5
//   4 → 27

#include <iostream>

using namespace std;

long long placements(long long rows) {
    return rows * (rows + 1) / 2;
}

int main() {
    int n;
    cin >> n;
    long long total = 0;
    for (int side = 1; side <= n; ++side) {
        total += placements(n - side + 1);
        // A downward triangle occupies at least twice its side in grid levels.
        if (2 * side <= n) {
            total += placements(n - 2 * side + 1);
        }
    }
    cout << total << '\n';
}
