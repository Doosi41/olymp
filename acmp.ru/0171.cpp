// acmp №171 · Количество делителей
// https://acmp.ru/index.asp?main=task&id_task=171
// Сложность: 50%
//
// Примеры:
//   12 → 6
//   239 → 2

#include <iostream>

using namespace std;

int main() {
    long long number;
    cin >> number;
    long long divisors = 1;
    for (int factor = 2; factor <= 1000 && number > 1; ++factor) {
        int exponent = 0;
        while (number % factor == 0) {
            number /= factor;
            ++exponent;
        }
        divisors *= exponent + 1;
    }
    cout << divisors << '\n';
}
