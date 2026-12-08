// acmp №191 · Гладкие числа
// https://acmp.ru/index.asp?main=task&id_task=191
// Сложность: 60%
//
// Примеры:
//   1 → 1
//   11 → 12
//   239 → 1135

#include <array>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    long long rank;
    cin >> rank;

    // ways[length][digit] counts suffixes whose digits are all at least digit.
    vector<array<long long, 11>> ways(1);
    ways[0].fill(1);
    int length = 0;
    do {
        ++length;
        ways.emplace_back();
        for (int digit = 9; digit >= 1; --digit) {
            ways[length][digit] = ways[length][digit + 1] + ways[length - 1][digit];
        }
        if (rank <= ways[length][1]) {
            break;
        }
        rank -= ways[length][1];
    } while (true);

    int digit = 1;
    while (length > 0) {
        while (rank > ways[length - 1][digit]) {
            rank -= ways[length - 1][digit];
            ++digit;
        }
        cout << digit;
        --length;
    }
    cout << '\n';
}
