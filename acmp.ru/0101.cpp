// acmp №101 · Магараджа
// https://acmp.ru/index.asp?main=task&id_task=101
// Сложность: 60%
//
// Примеры:
//   3 1 → 9
//   4 2 → 20
//   5 3 → 48

#include <iostream>

using namespace std;

long long count_positions(int size, int row, int remaining, int columns,
                          int diagonal_left, int diagonal_right,
                          int previous_row, int two_rows_back) {
    if (remaining == 0) {
        return 1;
    }
    if (size - row < remaining) {
        return 0;
    }

    int knight_attacks = (previous_row << 2) | (previous_row >> 2)
                       | (two_rows_back << 1) | (two_rows_back >> 1);
    int available = ((1 << size) - 1)
                  & ~(columns | diagonal_left | diagonal_right | knight_attacks);
    long long total = count_positions(size, row + 1, remaining, columns,
                                      diagonal_left << 1, diagonal_right >> 1,
                                      0, previous_row);

    while (available != 0) {
        int position = available & -available;
        available ^= position;
        total += count_positions(size, row + 1, remaining - 1, columns | position,
                                 (diagonal_left | position) << 1,
                                 (diagonal_right | position) >> 1,
                                 position, previous_row);
    }
    return total;
}

int main() {
    int size, pieces;
    cin >> size >> pieces;
    cout << count_positions(size, 0, pieces, 0, 0, 0, 0, 0) << '\n';
}
