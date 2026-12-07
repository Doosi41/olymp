// acmp №123 · Восстановление скобок
// https://acmp.ru/index.asp?main=task&id_task=123
// Сложность: 54%
//
// Примеры:
//   ????(? → 2

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string pattern;
    cin >> pattern;
    int length = static_cast<int>(pattern.size());

    // Prefix counts can exceed the promised bound on the final answer.
    constexpr long long cap = 2'000'000'001;
    vector<long long> ways(length + 1, 0);
    ways[0] = 1;
    for (char token : pattern) {
        vector<long long> next(length + 1, 0);
        for (int balance = 0; balance <= length; ++balance) {
            if (token != ')' && balance < length) {
                next[balance + 1] += ways[balance];
            }
            if (token != '(' && balance > 0) {
                next[balance - 1] += ways[balance];
            }
        }
        for (long long& count : next) {
            count = min(count, cap);
        }
        ways.swap(next);
    }

    cout << ways[0] << '\n';
}
