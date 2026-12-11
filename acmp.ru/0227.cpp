// acmp №227 · Сломанный калькулятор
// https://acmp.ru/index.asp?main=task&id_task=227
// Сложность: 52%
//
// Примеры:
//   1 1 → 0
//   -2 -6 → 3
//   1 8 → 6
//   2 5 → -1

#include <iostream>

using namespace std;

int main() {
    long long from, to;
    cin >> from >> to;
    if (from == to) {
        cout << 0 << '\n';
        return 0;
    }
    if (from == 0 || to % from != 0 || to / from < 1) {
        cout << -1 << '\n';
        return 0;
    }

    // A multiplication by k costs k presses. Splitting a composite
    // multiplier into two factors never increases their sum.
    long long ratio = to / from;
    long long presses = 0;
    for (int factor = 2; 1LL * factor * factor <= ratio; ++factor) {
        while (ratio % factor == 0) {
            presses += factor;
            ratio /= factor;
        }
    }
    if (ratio > 1) {
        presses += ratio;
    }
    cout << presses << '\n';
}
