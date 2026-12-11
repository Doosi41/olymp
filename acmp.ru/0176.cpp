// acmp №176 · Скобочки
// https://acmp.ru/index.asp?main=task&id_task=176
// Сложность: 69%
//
// Примеры:
//   3 2 → 3
//   37 23 → 203685956218528

#include <array>
#include <iostream>
#include <vector>

using namespace std;

using Count = __uint128_t;

void print_count(Count value) {
    if (value >= 10) {
        print_count(value / 10);
    }
    cout << static_cast<int>(value % 10);
}

int main() {
    int pairs, depth;
    cin >> pairs >> depth;
    // Track whether the prefix has reached the requested maximum depth.
    vector<array<Count, 2>> ways(depth + 1);
    ways[0][0] = 1;
    for (int i = 0; i < 2 * pairs; ++i) {
        vector<array<Count, 2>> next(depth + 1);
        for (int balance = 0; balance <= depth; ++balance) {
            for (int reached = 0; reached <= 1; ++reached) {
                if (balance < depth) {
                    next[balance + 1][reached || balance + 1 == depth] += ways[balance][reached];
                }
                if (balance > 0) {
                    next[balance - 1][reached] += ways[balance][reached];
                }
            }
        }
        ways.swap(next);
    }
    print_count(ways[0][1]);
    cout << '\n';
}
