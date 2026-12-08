// acmp №200 · Марсианские факториалы
// https://acmp.ru/index.asp?main=task&id_task=200
// Сложность: 60%
//
// Примеры:
//   5 10 → 1
//   100 10 → 24
//   100 6 → 48
//   3 10 → 0

#include <algorithm>
#include <iostream>

using namespace std;

int main() {
    int n, base;
    cin >> n >> base;

    int zeros = n;
    for (int prime = 2; prime <= base; ++prime) {
        int exponent = 0;
        while (base % prime == 0) {
            base /= prime;
            ++exponent;
        }
        if (exponent == 0) {
            continue;
        }

        int in_factorial = 0;
        for (int quotient = n / prime; quotient > 0; quotient /= prime) {
            in_factorial += quotient;
        }
        zeros = min(zeros, in_factorial / exponent);
    }
    cout << zeros << '\n';
}
