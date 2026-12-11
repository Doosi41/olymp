// acmp №280 · Количество делителей - 2
// https://acmp.ru/index.asp?main=task&id_task=280
// Сложность: 51%
//
// Примеры:
//   12 → 2
//   239 → 1

#include <iostream>

using namespace std;

int main() {
    long long number;
    cin >> number;
    long long divisors = 1;
    for (int factor = 2; factor <= 1000 && number > 1; ++factor) {
        if (number % factor != 0) {
            continue;
        }
        int exponent = 0;
        do {
            number /= factor;
            ++exponent;
        } while (number % factor == 0);

        // The divisor must contain between 1 and exponent copies of this prime.
        divisors *= exponent;
    }
    cout << divisors << '\n';
}
