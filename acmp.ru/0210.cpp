// acmp №210 · Степень
// https://acmp.ru/index.asp?main=task&id_task=210
// Сложность: 59%
//
// Примеры:
//   8 → 4
//   13 → 13

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

int main() {
    int number;
    cin >> number;
    vector<pair<int, int>> factors;
    int radical = 1, maximum_exponent = 1;
    for (int prime = 2; 1LL * prime * prime <= number; ++prime) {
        if (number % prime != 0) {
            continue;
        }
        int exponent = 0;
        do {
            number /= prime;
            ++exponent;
        } while (number % prime == 0);
        factors.emplace_back(prime, exponent);
        radical *= prime;
        maximum_exponent = max(maximum_exponent, exponent);
    }
    if (number > 1) {
        factors.emplace_back(number, 1);
        radical *= number;
    }

    // Every candidate is a multiple of the radical. Once it reaches
    // the largest required exponent, one copy of each prime suffices.
    for (int candidate = radical; ; candidate += radical) {
        bool valid = true;
        if (candidate < maximum_exponent) {
            for (auto [prime, required] : factors) {
                int remaining = candidate;
                int exponent = 0;
                while (remaining % prime == 0) {
                    remaining /= prime;
                    ++exponent;
                }
                if (candidate * exponent < required) {
                    valid = false;
                    break;
                }
            }
        }
        if (valid) {
            cout << candidate << '\n';
            break;
        }
    }
}
