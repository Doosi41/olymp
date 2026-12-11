// acmp №77 · Нолики
// https://acmp.ru/index.asp?main=task&id_task=77
// Сложность: 63%
//
// Примеры:
//   8 1 → 3
//   13 2 → 4
//   1000 5 → 210

#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

int main() {
    int n, zeros;
    cin >> n >> zeros;
    string bits;
    for (int value = n; value > 0; value /= 2) {
        bits += char('0' + value % 2);
    }
    reverse(bits.begin(), bits.end());

    int length = static_cast<int>(bits.size());
    long long choose[31][31]{};
    for (int row = 0; row <= length; ++row) {
        choose[row][0] = 1;
        for (int count = 1; count <= row; ++count) {
            choose[row][count] = choose[row - 1][count - 1] + choose[row - 1][count];
        }
    }
    auto count_suffixes = [&](int slots, int remaining) {
        return 0 <= remaining && remaining <= slots ? choose[slots][remaining] : 0LL;
    };

    long long answer = 0;
    for (int size = 1; size < length; ++size) {
        answer += count_suffixes(size - 1, zeros);
    }
    for (int i = 1; i < length; ++i) {
        if (bits[i] == '1') {
            answer += count_suffixes(length - 1 - i, zeros - 1);
        } else {
            --zeros;
        }
    }
    cout << answer + (zeros == 0 && n > 0) << '\n';
}
