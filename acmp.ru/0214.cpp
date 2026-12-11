// acmp №214 · Великая сеча
// https://acmp.ru/index.asp?main=task&id_task=214
// Сложность: 58%
//
// Примеры:
//   2 2 → 2
//   1 2 → 1

#include <iostream>

using namespace std;

int main() {
    int two_heads, three_heads;
    cin >> two_heads >> three_heads;
    // Each dragon is a Nim heap and only odd multiplicities survive XOR.
    int nim_sum = (two_heads % 2 ? 2 : 0) ^ (three_heads % 2 ? 3 : 0);
    cout << (nim_sum != 0 ? 1 : 2) << '\n';
}
